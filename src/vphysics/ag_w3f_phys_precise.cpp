// @decomp-flags /fp:precise
// Physics helper compiled with precise floating-point semantics.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" {
    extern u8 g_VarPoolBase_w3f_pp[];
}

// @decomp va=0x140587930 size=72 status=cleaned symbol=VarPool_CompareDefault_w3f
extern "C" DECOMP_NOINLINE s32 VarPool_CompareDefault_w3f(s32 idx) {
    s64 i = idx;
    u8 type = *reinterpret_cast<u8*>(g_VarPoolBase_w3f_pp + 0xe74 + i);
    return (static_cast<signed char>(type) > 5 &&
        *reinterpret_cast<double*>(g_VarPoolBase_w3f_pp + i * 8) ==
        *reinterpret_cast<double*>(g_VarPoolBase_w3f_pp + 0xff8 + static_cast<s64>(type) * 8))
        || (static_cast<signed char>(type) < 5 &&
        *reinterpret_cast<u32*>(g_VarPoolBase_w3f_pp + i * 8) ==
        *reinterpret_cast<u32*>(g_VarPoolBase_w3f_pp + 0xff8 + static_cast<s64>(type) * 8));
}
