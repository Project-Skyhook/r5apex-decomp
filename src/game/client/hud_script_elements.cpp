#include "tier0/platform.h"

namespace HudScriptElements
{
struct EntHandleEntry
{
    void* m_pEnt;     // +0x00
    s32   m_nSerial;  // +0x08
    u8    pad0C[0x14];
};

struct EntHandle
{
    u32 m_nVal;
    FORCEINLINE void* Resolve(EntHandleEntry* list) const
    {
        if (m_nVal == 0xFFFFFFFFu)
            return nullptr;
        EntHandleEntry& e = list[m_nVal & 0xFFFF];
        if (e.m_nSerial != (s32)(m_nVal >> 16))
            return nullptr;
        return e.m_pEnt;
    }
};

struct HudOwner
{
    u8    pad00[0xFA20];
    void* m_pVM; // +0xFA20
};

struct HudElem
{
    u8        pad00[0x2E0];
    HudOwner* m_pOwner; // +0x2E0
};

struct LocalEnt
{
    u8  pad00[0x38];
    s32 m_nIdx; // +0x38
};

extern "C"
{
    int ScriptCall_141055BF0(void* vm, void* func, void* args, int count, void* output, void* receiver);
    void HudOwner_Notify_14098F250(HudOwner* owner);

    extern EntHandle      g_hHudEntity_14172E9CC;
    extern EntHandle      g_hLocalEntity_141732B04;
    extern EntHandleEntry g_EntityList_141F33F58[];
    extern u8             g_EntFlags_1681A0A80[];
    extern void*          g_pScriptFunc_141721D68;
}

} // namespace HudScriptElements

using namespace HudScriptElements;

// @decomp va=0x14097a290 size=223 symbol=CHudScriptElements_vfunc135_14097A290 status=cleaned name=CHudScriptElements::vfunc_135 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudScriptElements_vfunc135_14097A290(HudElem* self)
{
    void* entA = g_hHudEntity_14172E9CC.Resolve(g_EntityList_141F33F58);
    if (!entA)
        return;
    LocalEnt* entB = reinterpret_cast<LocalEnt*>(g_hLocalEntity_141732B04.Resolve(g_EntityList_141F33F58));
    if (!entB)
        return;
    if (!g_EntFlags_1681A0A80[entB->m_nIdx - 1])
        return;
    if (!g_hHudEntity_14172E9CC.Resolve(g_EntityList_141F33F58))
        return;
    if (!g_pScriptFunc_141721D68)
        return;
    ScriptCall_141055BF0(self->m_pOwner->m_pVM, g_pScriptFunc_141721D68, nullptr, 0, nullptr, nullptr);
    HudOwner* owner = self->m_pOwner;
    if (owner)
        HudOwner_Notify_14098F250(owner);
}
