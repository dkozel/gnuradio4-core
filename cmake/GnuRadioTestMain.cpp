#include <boost/ut.hpp>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

int main(int argc, const char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // the tests print UTF-8, which the console shows in its own code page otherwise
#endif
    return boost::ut::cfg<boost::ut::override>.run({.argc = argc, .argv = argv});
}
