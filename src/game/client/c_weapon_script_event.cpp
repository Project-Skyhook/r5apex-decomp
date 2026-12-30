#include "game/shared/weapon_script_event.h"

using namespace WeaponScriptEvent;

namespace { struct Weapon; }
extern "C" u32 g_Handle_14171FB20;
extern "C" u32 g_Id_141723F7C;
extern "C" ScriptManager* g_ScriptVM_14D415020;
extern "C" void* g_pGameEventMgr_14D4D9700;
extern "C" void* GetScriptInstance_1407D9330(Weapon*);

namespace
{
struct Weapon
{
    u8 pad[0x13fc];
    u32 count;
    u8 gap[0x1750 - 0x1400];
    void* event;

    static u32 Handle() { return g_Handle_14171FB20; }
    static void Select(u32 handle)
    {
        auto* vm = g_ScriptVM_14D415020;
        auto** table = vm->vtbl;
        int32_t slot = HashThreeWords_140C40FC0(handle, g_Id_141723F7C, 0);
        reinterpret_cast<void (*)(void*, int32_t)>(table[0])(vm, slot);
    }

    static void* EventManager() { return g_pGameEventMgr_14D4D9700; }
    void* GetInstance() { return GetScriptInstance_1407D9330(this); }
};
}

// @decomp va=0x140a4bf40 size=198 symbol=FireWeaponScriptEvent_140A4BF40 status=cleaned name=sub_140a4bf40 subsys=weapons_and_combat
extern "C" void FireWeaponScriptEvent_140A4BF40(Weapon* self)
{
    Fire(self);
}
