#pragma once

// Common types & annotations for r5apex.exe byte-for-byte matching decompilation.
// Target: x86-64 Windows PE, MSVC 14.13 (VS 2017 15.6, build 26131)

#include <cstddef>
#include <cstdint>

using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s8  = std::int8_t;
using s16 = std::int16_t;
using s32 = std::int32_t;
using s64 = std::int64_t;
using f32 = float;
using f64 = double;

#if defined(_MSC_VER)
#define DECOMP_NOINLINE __declspec(noinline)
#define DECOMP_FORCEINLINE __forceinline
#else
#define DECOMP_NOINLINE __attribute__((noinline))
#define DECOMP_FORCEINLINE inline
#endif

// Directive format parsed by tools/verify_match.py:
//
//   // @decomp va=0x140xxxxxx symbol=MyFuncName status=matched
//   extern "C" DECOMP_NOINLINE int MyFuncName(...) { ... }
//
// Fields:
//   va      : Target virtual address in r5apex.exe (required, hex 0x140xxxxxx)
//   symbol  : Exported / COFF symbol name in the compiled .obj (required; use extern "C" for simple names)
//   status  : "matched" (raw matching C++) or "cleaned" (readable matching C++, default: "matched")
//   name    : Optional display name override for the function catalog
//   subsys  : Optional subsystem id override (e.g. engine_core, rendering, network)
//   flags   : Optional extra compiler flags for this unit (use // @decomp-flags ...)
