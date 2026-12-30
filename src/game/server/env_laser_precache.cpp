#include "tier0/platform.h"
#include <intrin.h>

namespace EnvLaser
{
struct CBaseEntity
{
    u8 pad[0x68];
    const char* m_pszModel;
    u8 gap[0xbd0 - 0x70];
    const char* m_pszSpriteBD0;
};
extern "C"
{
    extern void* g_pMapObj_14D4EC360;
    s32 PrecacheModel_140CFDCC0(const char* name);
    void SetModelIndex_140B61940(CBaseEntity* ent, s32 idx);
    void Warning_1408DDB70(const char* fmt, ...);
}
using FnIntPtr = s32 (*)(void*, void*);
using FnPtrInt = void* (*)(void*, s32);

// @decomp va=0x140d437d0 size=147 symbol=CEnvLaser_vfunc_24_140D437D0 status=cleaned name=CEnvLaser::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvLaser_vfunc_24_140D437D0(CBaseEntity* self)
{
    const char* mdl = self->m_pszModel;
    CBaseEntity* laser = reinterpret_cast<CBaseEntity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))));
    if (mdl)
    {
        s32 idx = PrecacheModel_140CFDCC0(mdl);
        void* p = reinterpret_cast<FnPtrInt>((*reinterpret_cast<void***>(g_pMapObj_14D4EC360))[0x08 / 8])(g_pMapObj_14D4EC360, idx);
        if (reinterpret_cast<FnIntPtr>((*reinterpret_cast<void***>(g_pMapObj_14D4EC360))[0x60 / 8])(g_pMapObj_14D4EC360, p) == 2)
            SetModelIndex_140B61940(laser, idx);
        else
            Warning_1408DDB70("EnvLaser \"texture\" '%s' must be a sprite.  Sprites use a .vmt extension.\n", mdl);
    }
    if (laser->m_pszSpriteBD0)
        PrecacheModel_140CFDCC0(laser->m_pszSpriteBD0);
}
}
