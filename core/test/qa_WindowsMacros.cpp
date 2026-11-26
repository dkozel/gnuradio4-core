// The macros windows.h defines, ahead of every public header: the Windows SDK's own under Windows, in full and without
// WIN32_LEAN_AND_MEAN, so that rpcndr.h's small and objbase.h's interface come with it. Elsewhere the ones a header
// could collide with are defined as the SDK defines them, so that any compiler catches a collision. min and max are
// left out: the vir target gives every consumer NOMINMAX under MSVC.
#ifdef _WIN32
#include <windows.h>
#else
#define near
#define far
#define small     char
#define hyper     long
#define interface struct
#define IN
#define OUT
#define OPTIONAL
#define CONST       const
#define ERROR       0
#define DELETE      (0x00010000L)
#define IGNORE      0
#define INFINITE    0xFFFFFFFF
#define TRUE        1
#define FALSE       0
#define ABSOLUTE    1
#define RELATIVE    2
#define TRANSPARENT 1
#define OPAQUE      2
#define Yield()
#endif

#include "qa_WindowsMacros_headers.hpp"

#include <boost/ut.hpp>

// ERROR names lifecycle::State::ERROR and work::Status::ERROR, so the headers that use it undefine it; any other macro
// of the includer's is still there after them
#if defined(near) && defined(far) && defined(small) && defined(interface)
inline constexpr bool kIncluderMacrosKept = true;
#else
inline constexpr bool kIncluderMacrosKept = false;
#endif

const boost::ut::suite<"windows.h macros"> windowsMacrosTests = [] {
    using namespace boost::ut;

    "the public headers compile after the macros windows.h defines"_test = [] { expect(kIncluderMacrosKept) << "a public header undefined a macro of its includer's"; };
};
