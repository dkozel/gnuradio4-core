#include <gnuradio-4.0/thread/thread_affinity.hpp>

#include <bit>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace gr::thread_pool::thread::detail {
namespace {

std::string toUtf8(const wchar_t* wide) {
    if (wide == nullptr || wide[0] == wchar_t{}) {
        return {};
    }
    const int required = WideCharToMultiByte(CP_UTF8, 0, wide, -1, nullptr, 0, nullptr, nullptr);
    if (required <= 1) { // 'required' counts the terminating NUL
        return {};
    }
    std::string narrow(static_cast<std::size_t>(required - 1), char{});
    WideCharToMultiByte(CP_UTF8, 0, wide, -1, narrow.data(), required, nullptr, nullptr);
    return narrow;
}

std::wstring toWide(std::string_view narrow) {
    if (narrow.empty()) {
        return {};
    }
    const int required = MultiByteToWideChar(CP_UTF8, 0, narrow.data(), static_cast<int>(narrow.size()), nullptr, 0);
    if (required <= 0) {
        return {};
    }
    std::wstring wide(static_cast<std::size_t>(required), wchar_t{});
    MultiByteToWideChar(CP_UTF8, 0, narrow.data(), static_cast<int>(narrow.size()), wide.data(), required);
    return wide;
}

} // namespace

void* currentThreadHandle() noexcept { return GetCurrentThread(); }

std::optional<std::string> threadDescription(void* handle) {
    PWSTR description = nullptr;
    if (FAILED(GetThreadDescription(static_cast<HANDLE>(handle), &description))) {
        return std::nullopt;
    }
    std::string name = toUtf8(description);
    LocalFree(description);
    return name;
}

bool setThreadDescription(void* handle, std::string_view description) { return SUCCEEDED(SetThreadDescription(static_cast<HANDLE>(handle), toWide(description).c_str())); }

std::string processImageName(int pid) {
    std::wstring buffer(MAX_PATH, wchar_t{});
    DWORD        length = 0UL;
    if (pid == getPid()) {
        length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
    } else if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, static_cast<DWORD>(pid)); process != nullptr) {
        DWORD size = static_cast<DWORD>(buffer.size());
        if (QueryFullProcessImageNameW(process, 0UL, buffer.data(), &size)) {
            length = size;
        }
        CloseHandle(process);
    }
    if (length == 0UL) {
        return "unknown_process";
    }
    buffer.resize(length);
    return std::filesystem::path(buffer).stem().string(); // match /proc/<pid>/comm, which holds the bare executable name
}

std::size_t allowedCpuCount() {
    const std::size_t hardware    = std::max(1U, std::thread::hardware_concurrency());
    DWORD_PTR         processMask = 0;
    DWORD_PTR         systemMask  = 0;
    // both masks cover one processor group; on a machine with more groups they do not describe the whole process
    if (!GetProcessAffinityMask(GetCurrentProcess(), &processMask, &systemMask) || static_cast<std::size_t>(std::popcount(systemMask)) != hardware) {
        return hardware;
    }
    return std::max(1UZ, static_cast<std::size_t>(std::popcount(processMask)));
}

} // namespace gr::thread_pool::thread::detail
