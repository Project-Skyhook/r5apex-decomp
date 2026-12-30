// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Mat3x4
{
    float m[3][4];
};
struct PointPushObj
{
    void** vtbl;
    uint8_t pad_0008[0x228];
    uint32_t m_flags230; // 0x230
    uint8_t pad_0234[0x21c];
    Vector m_origin450;    // 0x450
    uint8_t pad_045c[0x6bc];
    float m_radiusB18;   // 0xb18
};

struct ConVarInt
{
    uint8_t pad_0000[0x6c];
    int32_t m_nValue; // 0x6c
};

extern "C" ConVarInt* cvar_14234A6C8;
extern "C" Vector g_Vec1334_167215070;
extern "C" void* g_DebugOverlay_14D4ECC50;
extern "C" void EntCalcAbsOrigin_140D00790(PointPushObj*);
extern "C" void AngleMatrix_14042CFC0(const Vector*, Mat3x4*);
extern "C" void Overlay_DrawBasisTriad_140B78A20(const Vector*, const Vector*, float, int, int, int, int, u8, float);
}

// @decomp va=0x140f82180 size=346 symbol=PointPush_DrawDebugOverlay_140F82180 status=cleaned name=CPortal_PointPush::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PointPush_DrawDebugOverlay_140F82180(PointPushObj* self)
{
    struct alignas(16) Bounds
    {
        Vector maxs;
        Vector mins;
    } bounds;
    bounds.maxs.z = bounds.maxs.y = bounds.maxs.x = 2.0f;
    _WriteBarrier();
    bounds.mins.z = bounds.mins.y = bounds.mins.x = -2.0f;

    if (u8(self->m_flags230 >> 11) & 1)
        EntCalcAbsOrigin_140D00790(self);
    alignas(16) Mat3x4 mat;
    AngleMatrix_14042CFC0(&g_Vec1334_167215070, &mat);
    mat.m[0][3] = self->m_origin450.x;
    mat.m[1][3] = self->m_origin450.y;
    mat.m[2][3] = self->m_origin450.z;
    if (g_DebugOverlay_14D4ECC50)
    {
        reinterpret_cast<void(*)(void*, const Mat3x4*, const Vector*, const Vector*, int32_t, int32_t, int32_t, int32_t, bool, float)>(
            (*reinterpret_cast<void***>(g_DebugOverlay_14D4ECC50))[0x08 / 8])(
            g_DebugOverlay_14D4ECC50, &mat, &bounds.mins, &bounds.maxs, 0, 255, 0, 16, cvar_14234A6C8->m_nValue == 0, 0.05f);
    }
    if (u8(self->m_flags230 >> 11) & 1)
        EntCalcAbsOrigin_140D00790(self);
    Overlay_DrawBasisTriad_140B78A20(&self->m_origin450, &g_Vec1334_167215070, self->m_radiusB18, 0, 255, 0, 0, 0, 0.05f);
}
