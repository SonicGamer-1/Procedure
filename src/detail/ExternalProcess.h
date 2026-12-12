#pragma once

#include <limits>
#include <string>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;
#endif

namespace procedure
{
namespace detail
{
#if defined(_WIN32)
inline bool toWide(const std::string &value, std::wstring &result)
{
    if (value.size() > static_cast<std::size_t>((std::numeric_limits<int>::max)()))
    {
        return false;
    }

    const int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(), -1, nullptr, 0);
    if (size == 0)
    {
        return false;
    }

    result.resize(static_cast<std::size_t>(size));
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(), -1,
                            &result[0], size) != size)
    {
        return false;
    }
    result.pop_back();
    return true;
}

inline std::wstring quoteWindowsArgument(const std::wstring &argument)
{
    std::wstring result = L"\"";
    std::size_t backslashes = 0;
    for (wchar_t character : argument)
    {
        if (character == L'\\')
        {
            ++backslashes;
        }
        else if (character == L'"')
        {
            result.append(backslashes * 2 + 1, L'\\');
            result += L'"';
            backslashes = 0;
        }
        else
        {
            result.append(backslashes, L'\\');
            result += character;
            backslashes = 0;
        }
    }

    result.append(backslashes * 2, L'\\');
    result += L'"';
    return result;
}
#endif

inline bool runExternalProcess(const std::vector<std::string> &arguments)
{
    if (arguments.empty())
    {
        return false;
    }

#if defined(_WIN32)
    std::wstring commandLine;
    for (const std::string &argument : arguments)
    {
        std::wstring wideArgument;
        if (!toWide(argument, wideArgument))
        {
            return false;
        }
        if (!commandLine.empty())
        {
            commandLine += L' ';
        }
        commandLine += quoteWindowsArgument(wideArgument);
    }

    std::vector<wchar_t> mutableCommandLine(commandLine.begin(), commandLine.end());
    mutableCommandLine.push_back(L'\0');
    STARTUPINFOW startupInfo{};
    startupInfo.cb = sizeof(startupInfo);
    PROCESS_INFORMATION processInfo{};

    if (!CreateProcessW(nullptr, mutableCommandLine.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, nullptr, &startupInfo, &processInfo))
    {
        return false;
    }

    const DWORD waitResult = WaitForSingleObject(processInfo.hProcess, INFINITE);
    DWORD exitCode = 1;
    const bool gotExitCode = waitResult == WAIT_OBJECT_0 &&
                             GetExitCodeProcess(processInfo.hProcess, &exitCode);
    CloseHandle(processInfo.hThread);
    CloseHandle(processInfo.hProcess);
    return gotExitCode && exitCode == 0;
#else
    std::vector<char *> argv;
    argv.reserve(arguments.size() + 1);
    for (const std::string &argument : arguments)
    {
        argv.push_back(const_cast<char *>(argument.c_str()));
    }
    argv.push_back(nullptr);

    pid_t process = 0;
    const int spawnResult = posix_spawnp(&process, argv[0], nullptr, nullptr, argv.data(), environ);
    if (spawnResult != 0)
    {
        return false;
    }

    int status = 0;
    pid_t waitResult;
    do
    {
        waitResult = waitpid(process, &status, 0);
    } while (waitResult == -1 && errno == EINTR);

    return waitResult == process && WIFEXITED(status) && WEXITSTATUS(status) == 0;
#endif
}
}
}
