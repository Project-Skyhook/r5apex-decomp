#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

extern "C" void sub_140B5CEC0(void* self, float nextThink, s32 context);
extern "C" void sub_140BE1970(void* player, Vector* outEyePos, u8 flag);
extern "C" void sub_140D00790(void* self);

extern "C" u8 g_Global_14D4EC368[];

struct CWorldState_Msg
{
    u8 _pad00[0x3C048];
    u8* m_pLocalPlayer;
};

struct CGlobalVars_Msg
{
    u8 _pad00[0x10];
    float curtime;
    u8 _pad14[0x20];
    s32 maxClients;
    u8 _pad38[0x40];
    CWorldState_Msg* m_pWorld;
};

struct CMessageEntity_View
{
    u8 _pad00[0x230];
    u32 m_iEFlags;       // 0x230
    u8 _pad234[0x21C];
    Vector m_vecAbsOrigin; // 0x450
    u8 _pad45C[0x6B4];
    s32 m_nRadius;       // 0xB10
    u8 _padB14[0x0C];
    u8 m_bInRange;       // 0xB20
};

// @decomp va=0x140d69cf0 symbol=CMessageEntity_Think status=cleaned name=CMessageEntity::vfunc_44 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CMessageEntity_Think(CMessageEntity_View* self)
{
    CGlobalVars_Msg* gpGlobals = *reinterpret_cast<CGlobalVars_Msg**>(g_Global_14D4EC368);
    sub_140B5CEC0(self, gpGlobals->curtime + 0.1f, 0);

    gpGlobals = *reinterpret_cast<CGlobalVars_Msg**>(g_Global_14D4EC368);
    if (gpGlobals->maxClients < 1)
        return;

    u8* player = gpGlobals->m_pWorld->m_pLocalPlayer;
    if (!player)
        return;

    if (*reinterpret_cast<const s32*>(player + 0x6300) == 2 || (*reinterpret_cast<const u32*>(player + 0x234) & 0x8000u) != 0)
        return;

    Vector eyePos;
    sub_140BE1970(player, &eyePos, 1);

    if (static_cast<u8>(self->m_iEFlags >> 11) & 1)
        sub_140D00790(self);

    float dx = eyePos.x - self->m_vecAbsOrigin.x;
    float dy = eyePos.y - self->m_vecAbsOrigin.y;
    float dz = eyePos.z - self->m_vecAbsOrigin.z;
    float sum = (dy * dy + dx * dx) + dz * dz;
    float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
    self->m_bInRange = !(dist > static_cast<float>(self->m_nRadius));
}
