#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>

namespace JsonTypeNames
{

struct Vec3 { float x, y, z; };
struct Mat3x4 { float m[3][4]; };
struct Mat4x4 { float m[4][4]; };
struct Mat4x4V { __m128 r[4]; };

struct FogPlane
{
    float p[4]; // 0x141989d84..
};

extern "C" float g_vec_141989d84[3];
extern "C" float g_mat_141ab6b30[8];
extern "C" float g_out_141989ff0[8];
extern "C" u8 g_rcxBase_141989be0[0x130000];
extern "C" u32 g_maxIdx_141cfab80;
extern "C" int g_idxA_14198a158;
extern "C" int g_idxB_14198a164;
extern "C" __m128 g_stackA_14198a170[16][4];
extern "C" __m128 g_stackB_14198ad70[16][4];
extern "C" __m128 g_curA_14198b970[4];
extern "C" __m128 g_curB_14198ba30[4];
extern "C" __m128 g_diffA_14198a070[3];
extern "C" __m128 g_diffB_14198a0a0[3];
extern "C" float g_offA_141989d84[3];
extern "C" float g_offB_141989dd4[3];
extern "C" u32 g_dirtyFlags_141989d64;

}
using namespace JsonTypeNames;

// Maps a JSON type bitmask (with bit 12 indicating array-of-type) to its human-readable description string.
// @decomp va=0x1404449e0 symbol=Json_GetTypeName status=cleaned name=Json_GetTypeName subsys=rendering
extern "C" DECOMP_NOINLINE const char* Json_GetTypeName(u32 mask)
{
    unsigned long idx;
    u32 scalar = mask & ~(1u << 12);
    u32 pos = _BitScanReverse(&idx, scalar) ? static_cast<u32>(idx) : ~0u;
    const char* singleNames[9] = {
        "a null",
        "a string",
        "a value",
        "an object",
        "a bool",
        "an integer",
        "a signed integer",
        "an unsigned integer",
        "a double"
    };
    const char* arrayNames[9] = {
        "an array of nulls",
        "an array of strings",
        "an array of values",
        "an array of objects",
        "an array of bools",
        "an array of integers",
        "an array of signed integers",
        "an array of unsigned integers",
        "an array of doubles"
    };
    const char** table = ((mask >> 12) & 1) ? arrayNames : singleNames;
    return table[static_cast<s64>(pos)];
}

