#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <string>
#include <system_error>

namespace procedure
{
namespace detail
{
class TemporaryDirectory
{
public:
    TemporaryDirectory() = default;
    TemporaryDirectory(const TemporaryDirectory &) = delete;
    TemporaryDirectory &operator=(const TemporaryDirectory &) = delete;

    ~TemporaryDirectory()
    {
        if (!retained_ && !path_.empty())
        {
            std::error_code error;
            std::filesystem::remove_all(path_, error);
        }
    }

    bool create()
    {
        std::error_code error;
        const std::filesystem::path base = std::filesystem::temp_directory_path(error);
        if (error)
        {
            return false;
        }

        static std::atomic<std::uint64_t> nextId{0};
        for (int attempt = 0; attempt < 128; ++attempt)
        {
            const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
            const std::string name = "procedure-" + std::to_string(timestamp) + "-" +
                                     std::to_string(nextId.fetch_add(1));
            const std::filesystem::path candidate = base / name;
            if (std::filesystem::create_directory(candidate, error))
            {
                path_ = candidate;
                return true;
            }

            if (error && error != std::errc::file_exists)
            {
                return false;
            }
            error.clear();
        }

        return false;
    }

    const std::filesystem::path &path() const noexcept { return path_; }
    void retain() noexcept { retained_ = true; }

private:
    std::filesystem::path path_;
    bool retained_ = false;
};
}
}
