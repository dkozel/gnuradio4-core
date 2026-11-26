#include <gnuradio-4.0/thread/MemoryMonitor.hpp>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
// clang-format off
#include <windows.h>
#include <psapi.h>
// clang-format on
#elif defined(__linux__)
#include <filesystem>
#include <fstream>
#include <unistd.h>
#elif defined(__APPLE__)
#include <mach/mach.h>
#endif

namespace gr::memory {

Stat getUsage() {
#if defined(_WIN32)
    PROCESS_MEMORY_COUNTERS pmc;
    if (!GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return {.residentSize = 0UZ};
    }
    return {.residentSize = pmc.WorkingSetSize};

#elif defined(__EMSCRIPTEN__)
    return {.residentSize = 0UZ};

#elif defined(__linux__)
    if (!std::filesystem::exists("/proc/self/statm")) {
        return {.residentSize = 0UZ};
    }
    std::ifstream stat("/proc/self/statm");
    if (!stat.is_open()) {
        return {.residentSize = 0UZ};
    }
    std::string ignore;
    std::size_t rss;
    stat >> ignore >> rss;
    rss = rss * static_cast<std::size_t>(sysconf(_SC_PAGESIZE));

    return {.residentSize = rss};

#elif defined(__APPLE__)
    struct mach_task_basic_info info;
    mach_msg_type_number_t      infoCount = MACH_TASK_BASIC_INFO_COUNT;
    if (task_info(mach_task_self(), MACH_TASK_BASIC_INFO, reinterpret_cast<task_info_t>(&info), &infoCount) != KERN_SUCCESS) {
        return {.residentSize = 0UZ};
    }
    return {.residentSize = info.resident_size};

#else
    return {.residentSize = 0UZ};
#endif
}

} // namespace gr::memory
