#include "tier0/platform.h"

namespace
{
struct CGlobalVarsBase
{
    u8 pad[0x78];
    u8* m_pEdicts;
};
}

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pClientSlice_1423CA5E8;
extern "C" s32 g_nMaxClients_16951B2AC;
extern "C" void ClearHintData_140D00790(u8* self);
extern "C" void UpdateClientEffect_140C1F380(u8* obj);

// @decomp va=0x140d5bdd0 size=180 symbol=Server_UpdateClientSlice_140D5BDD0 status=cleaned name=sub_140d5bdd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_UpdateClientSlice_140D5BDD0(s64 slice)
{
    s32 step = *reinterpret_cast<s32*>(g_pClientSlice_1423CA5E8 + 0x6c);
    s32 start = static_cast<s32>(slice) * step;
    s32 end = g_nMaxClients_16951B2AC + 1;
    if (step > 0 && start + step < end)
        end = start + step;
    u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
    for (s32 i = start; i < end; ++i)
    {
        if ((edicts[static_cast<s64>(static_cast<s16>(i)) * 2 + 0x40] & 1) == 0)
            continue;
        u8* ent = (static_cast<s16>(i) == -1)
            ? nullptr
            : *reinterpret_cast<u8**>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(static_cast<s16>(i)) * 8 + 0x3c040);
        ClearHintData_140D00790(ent);
        u8* obj = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x260))(ent);
        if (obj)
            UpdateClientEffect_140C1F380(obj);
    }
}
