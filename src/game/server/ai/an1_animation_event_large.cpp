// Server AI handle anim event and stop gesture.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Weapon;
struct NPC;
struct AnimEvent
{
    union
    {
        int id;
        struct { unsigned short index, event; };
    };
    byte pad[0x18 - 4];
    unsigned type;
    NPC* source;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Inventory
{
    byte pad[0x44];
    unsigned activeWeapon;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        void* (*GetEnemy)(NPC*);
        void* pad2[331 - 128];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x11f0 - 8];
    int layerCount;
    byte pad2[0x13b5 - 0x11f4];
    bool activeLayer[16];

    __forceinline bool IsValidLayer(int layer) const
    {
        return layer >= 0 && layer < layerCount && activeLayer[layer];
    }
};
extern "C" bool HandleNPCEvent_140E9CF40(NPC*, AnimEvent*);
extern "C" void BaseAnimEvent_140CDF0E0(NPC*, AnimEvent*, int);
extern "C" void WeaponEvent_14101F6A0(Weapon*, AnimEvent*, NPC*);
extern "C" int FindLayer_140CCEBD0(NPC*, int);
extern "C" void SetLayerCycle_140B43DC0(NPC*, int, float);
extern "C" void SetLayerWeight_140B43E30(NPC*, int, float);
extern "C" void RemoveLayer_140CCED40(NPC*, int, float, float);
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(handle);
    Entry& entry = g_Entities_14241F1A8[index];
    unsigned serial = handle >> 16;
    if (entry.serial != serial)
        return nullptr;
    return entry.entity;
}
}

// @decomp va=0x140e9ccc0 symbol=HandleAnimEvent_140E9CCC0 status=cleaned name=HandleAnimEvent subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void HandleAnimEvent_140E9CCC0(NPC* npc, AnimEvent* event, int layer)
{
    int id = event->type & 0x400 ? event->event : event->id;
    if ((event->type & 0x401) == 0x401 && HandleNPCEvent_140E9CF40(npc, event))
        return;

    if (event->source == npc && (event->type & 0x408) != 0x408 && (id < 3000 || id >= 4000))
        BaseAnimEvent_140CDF0E0(npc, event, layer);
    else
    {
        Weapon* weapon = Resolve(npc->methods->GetInventory(npc)->activeWeapon);
        if (weapon)
            WeaponEvent_14101F6A0(weapon, event, npc);
    }
}

// @decomp va=0x140e9cb20 symbol=StopGesture_140E9CB20 status=cleaned name=StopGesture subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void StopGesture_140E9CB20(NPC* npc, void*, int activity, float blend)
{
    int layer = FindLayer_140CCEBD0(npc, activity);
    if (layer >= 0)
    {
        if (npc->IsValidLayer(layer))
            SetLayerCycle_140B43DC0(npc, layer, 0.0f);
        if (npc->IsValidLayer(layer))
            SetLayerWeight_140B43E30(npc, layer, 0.0f);
        RemoveLayer_140CCED40(npc, layer, blend, 0.0f);
    }
}
