// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace RenderMathUtils
{

struct Matrix3x4 { float m[3][4]; };
struct Quaternion { float x, y, z, w; };

struct RandomState
{
    u8 header[0x18];
    float vals[0x37][4];
    u8 tail[0x10];
};
struct RandomEntry
{
    u8 pad0[0x88];
    float vals[0x37][4];
    u8 pad1[0x10];
    void* pA;
    void* pB;
};
struct RandomTable
{
    u8 data[0x380];
};
extern "C" RandomTable g_RandomStates_167209b30[32];

struct MurmurEntry
{
    u64 key;
    u64 pad0;
    u64 pad1;
    u64 pad2;
};

extern "C" u32* g_pHashMap_167d57b78;
extern "C" int* g_pHashSlots_167d57b80;
extern "C" u32 g_nHashMask_167d57b98;
extern "C" MurmurEntry g_HashEntries_167240b40[];

struct IceKeyObj
{
    void* vtbl_or_size;
    u32* keysched;
};

static FORCEINLINE void Sort3(u64* a, u64* b, u64* c)
{
    if (*b < *a)
    {
        u64 t = *b; *b = *a; *a = t;
    }
    if (*c < *b)
    {
        u64 t = *c; *c = *b; *b = t;
        if (*c < *a)
        {
            u64 t2 = *a; *a = *c; *c = t2;
        }
    }
}

}
using namespace RenderMathUtils;

// Linearly remaps val from [A, B] to [C, D], clamping the normalized factor to [0, 1].
// @decomp va=0x140427190 symbol=RemapValClamped status=cleaned name=RemapValClamped subsys=rendering
extern "C" DECOMP_NOINLINE float RemapValClamped(float val, float A, float B, float C, float D)
{
    if (A == B)
        return (val - B) >= 0.0f ? D : C;
    float cVal = (val - A) / (B - A);
    cVal = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(cVal), _mm_setzero_ps()), _mm_set_ss(1.0f)));
    return C + (D - C) * cVal;
}

namespace RenderTexHandles
{
struct TextureHandles { u16 a; u16 b; };
struct TextureObj
{
    u8 pad0[0x14];
    u32 flags;
    u8 pad1[0x30];
    TextureHandles* handles;
};

struct HandleWrapper { u8 pad0[0x38]; u16 index; u8 pad1[0xA]; int state; };
struct HandleList
{
    u8 pad0[0x58];
    u8** items;
    u16 count;
};
}
using namespace RenderTexHandles;

