#ifndef GNURADIO_MEMORYMONITOR_HPP
#define GNURADIO_MEMORYMONITOR_HPP

#include <cstddef>
#include <string>

namespace gr {
namespace memory {

/*
For Linux `/proc/pid/statm` is used. It provides information about memory usage, measured in pages.
The following information is available:
size       (1) total program size (same as VmSize in /proc/pid/status)
resident   (2) resident set size
shared     (3) number of resident shared pages
text       (4) text (code)
lib        (5) library (unused since Linux 2.6; always 0)
data       (6) data + stack
dt         (7) dirty pages (unused since Linux 2.6; always 0)

For the moment only resident memory is provided. But it can be extended further with the information available from `proc/self/statm` or `/proc/self/stat`.
*/
struct Stat {
    std::size_t residentSize; // Resident Set Size: number of bytes the process has in real memory
};

// MemoryMonitor.cpp asks the platform, which keeps windows.h, psapi.h and mach.h out of this header
[[nodiscard]] Stat getUsage();

inline std::string getPlatformName() {
#if defined(_WIN32) || defined(_WIN64)
    return "Windows";
#elif defined(__linux__)
    return "Linux";
#elif defined(__APPLE__)
    return "macOS";
#else
    return "";
#endif
}

} // namespace memory

} // namespace gr

#endif // GNURADIO_MEMORYMONITOR_HPP
