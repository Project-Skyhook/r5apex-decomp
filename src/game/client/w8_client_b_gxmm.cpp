#include "tier0/platform.h"
#include <immintrin.h>
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client zero-call floating-point and geometry helpers
// ---------------------------------------------------------------------------

struct GX_Globals { u8 pad[0x10]; int tickcount; };
extern GX_Globals* g_pGXGlobals;
extern u32 g_nGXOff_86E;
extern u32 g_nGXCount_83F;
extern u32 g_nGXLast_83F;
extern u32 g_nGXTick_83F;
struct GX_Rec83F { u8 pad[0x42ef8]; float a; float b; };
extern u8 g_GXArr_83F[];
extern u32 g_nGXOff_864;
extern u32 g_nGXOff_81A_A, g_nGXOff_81A_B, g_nGXOff_81A_C;
extern u8  g_bGXDisable_930;

extern "C" void GX_8700B0(u8* self, int idx);



struct GX_Vec3 { float x, y, z; };

// @decomp va=0x14083fd20 symbol=C_ParticleSystemQuery_vfunc51 status=cleaned name=C_ParticleSystemQuery::vfunc_51 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_ParticleSystemQuery_vfunc51(u8* self, u32 idx, float* out)
{
    (void)self;
    if (idx >= g_nGXCount_83F)
        return false;
    g_nGXLast_83F = g_nGXTick_83F;
    u8* p = g_GXArr_83F + (u64)idx * 0x4c;
    float v = *(float*)(p + 0x42ef8) * *(float*)(p + 0x42efc);
    if (v < 0.0f)
        v = 0.0f;
    else if (v > 1.0f)
        v = 1.0f;
    *out = v;
    return true;
}

// @decomp va=0x140864750 symbol=GX_864750 status=cleaned name=sub_140864750 subsys=client_entities
extern "C" DECOMP_NOINLINE void GX_864750(u8* self, float val)
{
    if (val < 0.0f)
        *(float*)(self + 0x2a6c) = 0.0f;
    else
    {
        float maxVal = *(float*)(*(u8**)(self + 0x2240) + g_nGXOff_864);
        if (val > maxVal)
            *(float*)(self + 0x2a6c) = maxVal;
        else
            *(float*)(self + 0x2a6c) = val;
    }
}


// @decomp va=0x1408cc1a0 symbol=GX_8CC1A0 status=cleaned name=sub_1408cc1a0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GX_8CC1A0(float val, float lo, float hi)
{
    while (lo > hi)
    {
        float tmp = lo;
        lo = hi;
        hi = tmp;
    }
    if (val < lo)
        return lo;
    if (val > hi)
        return hi;
    return val;
}







// @decomp va=0x140934e70 symbol=GX_934E70 status=cleaned name=sub_140934e70 subsys=client_entities
__declspec(align(16)) struct GX_Rect { int x, y, w, h; };
static __forceinline bool GX_PtInRect(int px, int py, GX_Rect r)
{
    return px >= r.x && px < r.x + r.w && py >= r.y && py < r.y + r.h;
}
extern "C" DECOMP_NOINLINE bool GX_934E70(const GX_Rect* a, const GX_Rect* b)
{
    if (GX_PtInRect(a->x, a->y, *b) ||
        GX_PtInRect(a->x + a->w - 1, a->y, *b) ||
        GX_PtInRect(b->x, b->y, *a) ||
        GX_PtInRect(b->x + b->w - 1, b->y, *a))
        return true;
    return false;
}
