#include <procedure.h>
#include <procedure/MatrixPrinter.h>

#include <chrono>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    using procedure::Matrix;
    using procedure::RGB;

    void require(bool condition, const char *message)
    {
        if (!condition)
        {
            throw std::runtime_error(message);
        }
    }

    template <typename Exception, typename Function>
    void requireThrows(Function function, const char *message)
    {
        try
        {
            function();
        }
        catch (const Exception &)
        {
            return;
        }
        throw std::runtime_error(message);
    }

    struct TemporaryTestDirectory
    {
        std::filesystem::path path;

        TemporaryTestDirectory()
        {
            const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
            path = std::filesystem::temp_directory_path() /
                   ("Procedure Tests & Images-" + std::to_string(stamp));
            std::filesystem::create_directory(path);
        }

        ~TemporaryTestDirectory()
        {
            std::error_code error;
            std::filesystem::remove_all(path, error);
        }
    };

    void writeFile(const std::filesystem::path &path, const std::vector<unsigned char> &bytes)
    {
        std::ofstream file(path, std::ios::binary);
        require(static_cast<bool>(file), "could not create test file");
        file.write(reinterpret_cast<const char *>(bytes.data()),
                   static_cast<std::streamsize>(bytes.size()));
        require(file.good(), "could not write test file");
    }

    std::vector<unsigned char> ppmBytes(const std::string &header,
                                        std::initializer_list<unsigned char> pixels)
    {
        std::vector<unsigned char> result(header.begin(), header.end());
        result.insert(result.end(), pixels.begin(), pixels.end());
        return result;
    }

    void testMatrixAndRGB()
    {
        Matrix<int> matrix(2, 3, 7);
        require(matrix.width() == 3 && matrix.height() == 2 && matrix.stride() == 3,
                "matrix dimensions or stride are incorrect");
        require(matrix.data.size() == 6 && matrix.dataPtr()[0] == 7,
                "matrix storage is not contiguous");
        matrix(1, 2) = 42;
        require(matrix.dataPtr()[5] == 42, "matrix indexing does not match contiguous layout");

        const Matrix<int> &constMatrix = matrix;
        require(constMatrix.dataPtr()[5] == 42, "const raw data access failed");
        Matrix<int> empty(0, 5);
        require(empty.data.empty() && empty.height() == 0 && empty.width() == 5,
                "zero-height matrix construction failed");

        requireThrows<std::length_error>(
            [] { Matrix<int> overflow((std::numeric_limits<std::size_t>::max)(), 2); },
            "matrix dimension overflow was not rejected");

        RGB color{250, 1, 100};
        color.addClamped(100, -100, 0);
        require(color.r == 255 && color.g == 0 && color.b == 100,
                "RGB channel clamping failed");
        color.addClamped((std::numeric_limits<int>::max)(),
                         (std::numeric_limits<int>::min)(), 0, 20, 220);
        require(color.r == 220 && color.g == 20,
                "RGB clamping failed for extreme deltas");
        requireThrows<std::invalid_argument>(
            [&] { color.addClamped(0, 0, 0, 200, 100); },
            "invalid RGB clamp bounds were not rejected");
        requireThrows<std::invalid_argument>(
            [&] { color.addClamped(0, 0, 0, -1, 255); },
            "out-of-range RGB clamp bounds were not rejected");
    }

    void testGenerationAndSmoothing()
    {
        Matrix<RGB> first(8, 8, RGB{128, 128, 128});
        Matrix<RGB> second(8, 8, RGB{128, 128, 128});
        int firstSeed = 12345;
        int secondSeed = firstSeed;
        procedure::modifyMatrix(first, firstSeed);
        procedure::modifyMatrix(second, secondSeed);
        require(first.data.size() == second.data.size(), "generated matrices differ in size");
        for (std::size_t i = 0; i < first.data.size(); ++i)
        {
            require(first.data[i].r == second.data[i].r &&
                        first.data[i].g == second.data[i].g &&
                        first.data[i].b == second.data[i].b,
                    "generation is not reproducible for a fixed seed");
        }
        require(firstSeed == secondSeed && firstSeed != 12345,
                "generator seed progression is not deterministic");

        Matrix<RGB> pair(1, 2);
        pair(0, 0) = RGB{0, 50, 100};
        pair(0, 1) = RGB{100, 150, 200};
        procedure::smoothMatrix(pair, 0.5f, 2, 1);
        require(pair(0, 0).r == 50 && pair(0, 1).r == 50,
                "smoothing did not preserve inverse-distance behavior at boundaries");

        Matrix<RGB> single(1, 1, RGB{30, 60, 90});
        const RGB original = single(0, 0);
        procedure::smoothMatrix(single, 1.0f, (std::numeric_limits<int>::max)(), 3);
        require(single(0, 0).r == original.r && single(0, 0).g == original.g &&
                    single(0, 0).b == original.b,
                "smoothing changed a matrix with no neighbors");
        requireThrows<std::invalid_argument>(
            [&] { procedure::smoothMatrix(single, std::nanf(""), 1, 1); },
            "non-finite smoothing factor was not rejected");
    }

    void testPPM(const std::filesystem::path &directory)
    {
        const auto scaledFile = directory / "scaled.ppm";
        writeFile(scaledFile, ppmBytes("P6\r\n# scale test\r\n1 1\r\n15\r\n", {0, 7, 15}));
        Matrix<RGB> imported(0, 0);
        require(procedure::importPPM(imported, scaledFile.string()),
                "valid CRLF PPM was not imported");
        require(imported.width() == 1 && imported.height() == 1 &&
                    imported(0, 0).r == 0 && imported(0, 0).g == 119 &&
                    imported(0, 0).b == 255,
                "PPM channel values were not scaled from the declared maximum");

        const auto highBitDepthFile = directory / "high-bit-depth.ppm";
        writeFile(highBitDepthFile,
                  ppmBytes("P6\n1 1\n1023\n", {0, 0, 2, 0, 3, 255}));
        require(procedure::importPPM(imported, highBitDepthFile.string()) &&
                    imported(0, 0).r == 0 && imported(0, 0).g == 128 &&
                    imported(0, 0).b == 255,
                "16-bit PPM samples were not decoded and scaled correctly");

        Matrix<RGB> exported(2, 2);
        exported(0, 0) = RGB{1, 2, 3};
        exported(0, 1) = RGB{40, 50, 60};
        exported(1, 0) = RGB{100, 110, 120};
        exported(1, 1) = RGB{250, 251, 252};
        const auto roundTripFile = directory / "roundtrip.ppm";
        require(procedure::exportPPM(exported, roundTripFile.string()),
                "PPM export failed");
        Matrix<RGB> roundTrip(0, 0);
        require(procedure::importPPM(roundTrip, roundTripFile.string()),
                "exported PPM was not imported");
        for (std::size_t i = 0; i < exported.data.size(); ++i)
        {
            require(exported.data[i].r == roundTrip.data[i].r &&
                        exported.data[i].g == roundTrip.data[i].g &&
                        exported.data[i].b == roundTrip.data[i].b,
                    "PPM export/import changed pixel data");
        }

        const RGB retained = roundTrip(0, 0);
        const auto truncated = directory / "truncated.ppm";
        writeFile(truncated, ppmBytes("P6\n1 1\n255\n", {1, 2}));
        require(!procedure::importPPM(roundTrip, truncated.string()),
                "truncated PPM was accepted");
        require(roundTrip(0, 0).r == retained.r && roundTrip(0, 0).g == retained.g &&
                    roundTrip(0, 0).b == retained.b,
                "failed PPM import modified the destination matrix");

        const auto invalidValue = directory / "invalid-value.ppm";
        writeFile(invalidValue, ppmBytes("P6\n1 1\n15\n", {16, 0, 0}));
        require(!procedure::importPPM(roundTrip, invalidValue.string()),
                "PPM channel above maxval was accepted");

        const auto overflow = directory / "overflow.ppm";
        writeFile(overflow, ppmBytes(
            "P6\n" + std::to_string((std::numeric_limits<std::size_t>::max)()) +
                " 2\n255\n",
            {}));
        require(!procedure::importPPM(roundTrip, overflow.string()),
                "overflowing PPM dimensions were accepted");

        const auto malformed = directory / "malformed.ppm";
        writeFile(malformed, ppmBytes("P6\n1 nope\n255\n", {}));
        require(!procedure::importPPM(roundTrip, malformed.string()),
                "malformed PPM header was accepted");
    }

    void testPNG(const std::filesystem::path &directory)
    {
        const auto pngFile = directory / "image with & spaces.png";
        Matrix<RGB> source(2, 2);
        source(0, 0) = RGB{12, 34, 56};
        source(0, 1) = RGB{78, 90, 123};
        source(1, 0) = RGB{145, 167, 189};
        source(1, 1) = RGB{210, 230, 250};

        require(procedure::exportPNG(source, pngFile.string()),
                "PNG export failed despite ffmpeg being available");
        Matrix<RGB> imported(0, 0);
        require(procedure::importPNG(imported, pngFile.string()),
                "PNG import failed despite ffmpeg being available");
        require(imported.width() == source.width() &&
                    imported.height() == source.height(),
                "PNG conversion changed image dimensions");
        for (std::size_t i = 0; i < source.data.size(); ++i)
        {
            require(source.data[i].r == imported.data[i].r &&
                        source.data[i].g == imported.data[i].g &&
                        source.data[i].b == imported.data[i].b,
                    "PNG conversion changed pixel data");
        }

        const auto invalidPng = directory / "invalid.png";
        writeFile(invalidPng, {0, 1, 2, 3});
        require(!procedure::importPNG(imported, invalidPng.string()),
                "invalid PNG data was accepted");
    }
}

int main()
{
    try
    {
        TemporaryTestDirectory directory;
        testMatrixAndRGB();
        testGenerationAndSmoothing();
        testPPM(directory.path);
#if defined(PROCEDURE_TEST_FFMPEG)
        testPNG(directory.path);
#endif
        std::cout << "All Procedure tests passed.\n";
        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << "Procedure test failure: " << error.what() << '\n';
        return 1;
    }
}
