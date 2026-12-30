// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" Slot g_EntityList_141F33F58[];

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Slot& slot = g_EntityList_141F33F58[handle & 0xffff];
    return slot.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? slot.entity : nullptr;
}

struct Networkable
{
    struct Methods
    {
        void* slots[2];
        void (*Release)(Networkable*);
    }* methods;
};
struct Entity
{
    byte reserved[24];
    Networkable network;
};
struct Weapon
{
    byte pad[0x1354];
    int effect;
    byte pad2[0x1448-0x1358];
    bool predicted;
    byte pad3[0x1708-0x1449];
    void* callback;
    byte pad4[0x2a80-0x1710];
    Entity* proxy;
    byte pad5[0x63f0-0x2a88];
    Entity* model;
    void* reserved;
    unsigned handle;
};
struct Context
{
    struct Methods
    {
        void (*Select)(Context*, int);
    }* methods;
};
struct Argument
{
    void* value;
    int reserved;
    int type;
};
extern "C" bool g_Predicting_1423312E8;
extern "C" int g_Slot_14171FB20;
extern "C" int g_Context_141723EA4;
extern "C" Context* g_Manager_14D415020;
extern "C" void* g_VM_14D4D9700;
extern "C" bool g_Release_14D41277E;
extern "C" void StopSmartAmmo_1409F7180(Weapon*, bool);
extern "C" void ClearWeaponSlots_1409F5690(Weapon*);
extern "C" void ClientNotify_140A3CC30(Weapon*);
extern "C" void OnDetach_140A39B20(Weapon*, Entity*);
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" void* T13_7D9330(Weapon*);
extern "C" void ScriptCall_141055BF0(void*, void*, Argument*, int, void*, void*);
extern "C" void StopEffect_140A59870(Weapon*);
extern "C" void Remove_1405FA430(Networkable*);
extern "C" void Release_1406207F0(Entity*);
extern "C" void BaseCleanup_140621D70(Weapon*);
}

// @decomp va=0x140a3bb60 size=359 symbol=Weapon_Cleanup_140A3BB60 status=cleaned name=C_WeaponX::vfunc_122 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_Cleanup_140A3BB60(Weapon* weapon)
{
    StopSmartAmmo_1409F7180(weapon, true);
    if (g_Predicting_1423312E8 && weapon->predicted)
        ClearWeaponSlots_1409F5690(weapon);
    ClientNotify_140A3CC30(weapon);
    OnDetach_140A39B20(weapon, nullptr);

    if (weapon->callback)
    {
        if (g_Slot_14171FB20 != -1)
        {
            Context* manager = g_Manager_14D415020;
            manager->methods->Select(manager, HashThreeWords_140C40FC0(g_Slot_14171FB20, g_Context_141723EA4, 0));
        }
        Argument arg;
        void* handle = T13_7D9330(weapon);
        arg.type = 0x230000;
        arg.value = handle;
        ScriptCall_141055BF0(g_VM_14D4D9700, weapon->callback, &arg, 1, nullptr, nullptr);
    }
    if (weapon->effect != -1)
        StopEffect_140A59870(weapon);
    if (weapon->proxy)
        Remove_1405FA430(&weapon->proxy->network);
    bool release = g_Release_14D41277E;
    weapon->proxy = nullptr;
    if (release && weapon->model)
    {
        Networkable& net = weapon->model->network;
        net.methods->Release(&net);
    }
    weapon->model = nullptr;
    if (Entity* entity = Resolve(weapon->handle))
    {
        Release_1406207F0(entity);
        weapon->handle = ~0u;
    }
    BaseCleanup_140621D70(weapon);
}
