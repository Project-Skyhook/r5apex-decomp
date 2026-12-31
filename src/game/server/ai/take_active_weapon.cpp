#include "game/server/entity_handle_lookup.h"
#include <cstring>

namespace
{
struct NPC;
struct Weapon { byte reserved[0x40]; byte detached; };
struct Variant
{
    union
    {
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;
    Variant() : integer(0), handle(~0u), type(0) {}
    Variant(const Variant& rhs)
    {
        std::memcpy(this, &rhs, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Inventory { byte prefix[0x44]; unsigned activeWeapons[3]; };
struct NPCMethods
{
    void* prefix[0x9f8 / 8];
    void (*RemoveWeapon)(NPC*, Inventory*, Weapon*);
    void* pad[(0xa58 - 0xa00) / 8];
    Inventory* (*GetInventory)(NPC*);
};
struct NPC { NPCMethods* methods; byte prefix[0x6328 - 8]; Output onTake; };
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void DetachWeapon_140E37010(byte*);

static FORCEINLINE Weapon* ResolveWeapon(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    if (entry.serial == (handle >> 16))
        return reinterpret_cast<Weapon*>(entry.entity);
    return nullptr;
}
}

// @decomp va=0x140ec0ab0 symbol=TakeActiveWeapon_140EC0AB0 status=cleaned name=TakeActiveWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void TakeActiveWeapon_140EC0AB0(NPC* npc, int index)
{
    if (static_cast<unsigned>(index) >= 3)
    {
        Warning_1408DDB70("TakeActiveWeapon: specified active slot is invalid %d", index);
        return;
    }
    auto* inventory = npc->methods->GetInventory(npc);
    auto* weapon = ResolveWeapon(inventory->activeWeapons[index]);
    auto* updated = npc->methods->GetInventory(npc);
    if (weapon)
    {
        npc->methods->RemoveWeapon(npc, updated, weapon);
        DetachWeapon_140E37010(&weapon->detached);
    }
    Variant value;
    Fire_140D0D140(&npc->onTake, value, npc, npc, 0.0f);
}
