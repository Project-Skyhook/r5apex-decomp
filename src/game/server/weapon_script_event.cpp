#include "game/shared/weapon_script_event.h"

using namespace WeaponScriptEvent;

namespace { struct Weapon; }
extern "C" u32 g_Handle_141725118;
extern "C" u32 g_Id_14172CA1C;
extern "C" ScriptManager g_ScriptVM_14241D000;
extern "C" void* g_pGameEventMgr_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(Weapon*);

namespace
{
struct Weapon
{
    u8 pad[0x12ec];
    u32 count;
    u8 gap[0x16c0 - 0x12f0];
    void* event;

    static u32 Handle() { return g_Handle_141725118; }
    static void Select(u32 handle)
    {
        int32_t slot = HashThreeWords_140C40FC0(handle, g_Id_14172CA1C, 0);
        reinterpret_cast<void (*)(void*, int32_t)>(g_ScriptVM_14241D000.vtbl[0])(&g_ScriptVM_14241D000, slot);
    }

    static void* EventManager() { return g_pGameEventMgr_14D4EA680; }
    void* GetInstance() { return GetScriptInstance_140B5EB70(this); }
};
}

// @decomp va=0x14100e810 size=173 symbol=FireWeaponScriptEvent_14100E810 status=cleaned name=sub_14100e810 subsys=weapons_and_combat
extern "C" void FireWeaponScriptEvent_14100E810(Weapon* self)
{
    Fire(self);
}
