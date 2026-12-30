#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    u8 pad[0x12ec];
    u32 m_u12ec;
    u8 gap[0x16c0 - 0x12f0];
    void* m_p16c0;
};
struct ScriptManager
{
    void** vtbl;
};
}
extern "C" u32 g_Handle_141725118;
extern "C" u32 g_Id_14172CA1C;
extern "C" ScriptManager g_ScriptVM_14241D000;
extern "C" void* g_pGameEventMgr_14D4EA680;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" void* GetScriptInstance_140B5EB70(Weapon*);
extern "C" void ScriptCall_141055BF0(void*, void*, void*, int, void*, void*);

// @decomp va=0x14100e810 size=173 symbol=FireWeaponScriptEvent_14100E810 status=cleaned name=sub_14100e810 subsys=weapons_and_combat
extern "C" void FireWeaponScriptEvent_14100E810(Weapon* self)
{
    if (!self->m_p16c0)
        return;

    struct ScriptVal
    {
        union {
            uint64_t value;
            uint32_t count;
        };
        uint32_t pad;
        uint32_t type;
    };

    ScriptVal tmp;
    u32 count = self->m_u12ec;
    u32 handle = g_Handle_141725118;
    _ReadWriteBarrier();
    // Keep the optional callback slots clear across the script instance lookup.
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    void* empty = reinterpret_cast<void*>(zero);
    tmp.type = 0x50000;
    tmp.count = count;

    if (handle != 0xFFFFFFFFu)
    {
        int32_t slot = HashThreeWords_140C40FC0(handle, g_Id_14172CA1C, 0);
        reinterpret_cast<void (*)(void*, int32_t)>(g_ScriptVM_14241D000.vtbl[0])(&g_ScriptVM_14241D000, slot);
    }

    ScriptVal args[2];
    void* instance = GetScriptInstance_140B5EB70(self);
    args[0].type = 0x230000;
    args[0].value = reinterpret_cast<uint64_t>(instance);
    args[1] = tmp;
    ScriptCall_141055BF0(g_pGameEventMgr_14D4EA680, self->m_p16c0, args, 2, empty, empty);
}
