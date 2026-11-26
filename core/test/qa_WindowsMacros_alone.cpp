#include "qa_WindowsMacros_headers.hpp"

#include <boost/ut.hpp>

// Every public header, with nothing before it. windows.h sets _WINDOWS_ and the macros a program cannot take back, and
// a header that defines WIN32_LEAN_AND_MEAN decides for the program which parts of windows.h it gets.
#ifdef _WINDOWS_
inline constexpr bool kWindowsHeaderIncluded = true;
#else
inline constexpr bool kWindowsHeaderIncluded = false;
#endif

#ifdef WIN32_LEAN_AND_MEAN
inline constexpr bool kLeanAndMeanDefined = true;
#else
inline constexpr bool kLeanAndMeanDefined = false;
#endif

const boost::ut::suite<"public headers alone"> publicHeadersAloneTests = [] {
    using namespace boost::ut;

    "the public headers include no windows.h"_test = [] { expect(!kWindowsHeaderIncluded); };

    "the public headers define no WIN32_LEAN_AND_MEAN"_test = [] { expect(!kLeanAndMeanDefined); };
};
