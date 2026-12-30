// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct ServerEntInfo { void* entity; u32 serial; byte reserved[36]; };
struct ScriptVM { void** vtbl; };
struct ServerEntity
{
    byte pad[0x6106];
    bool m_b6106;
    byte gap[0x6340 - 0x6107];
    u32 m_h6340;
};

extern "C"
{
    extern ServerEntInfo g_ServerEntList_14241F1A8[];
    extern ScriptVM g_ScriptVM_14241D000;
    void Sub_14103ECD0(void*, void*, void*);
    void Sub_14103F000(void*, void*, void*);
    void Sub_14103EAB0(void*, void*);
}

static FORCEINLINE ServerEntity* ServerLookupEntity(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    auto& info = g_ServerEntList_14241F1A8[u16(h)];
    if (info.serial == (h >> 16))
        return static_cast<ServerEntity*>(info.entity);
    return nullptr;
}
}

// @decomp va=0x140f98530 size=221 symbol=WeaponScriptDispatch_140F98530 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponScriptDispatch_140F98530(void* self, ServerEntity* ent, void* a2, void* a3)
{
    if (ent)
    {
        int32_t save = reinterpret_cast<int32_t (*)(void*)>(g_ScriptVM_14241D000.vtbl[1])(&g_ScriptVM_14241D000);
        if (!ent->m_b6106)
        {
            ServerEntity* owner = ServerLookupEntity(ent->m_h6340);
            Sub_14103ECD0(owner, ent, a2);
        }
        Sub_14103F000(ent, ent, a3);
        reinterpret_cast<void (*)(void*, int32_t)>(g_ScriptVM_14241D000.vtbl[0])(&g_ScriptVM_14241D000, save);
        reinterpret_cast<void (*)(void*, int32_t, int32_t)>(g_ScriptVM_14241D000.vtbl[3])(&g_ScriptVM_14241D000, 0, 1);
    }
    else
    {
        Sub_14103EAB0(self, a3);
    }
}
