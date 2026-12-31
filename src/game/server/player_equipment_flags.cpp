#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
using namespace ServerHandles;

struct Weapon
{
    byte pad[0x1234];
    int state;
    byte gap1238[0x764];
    bool active;
    byte gap199D[0xdb3];
    int slotType;
};
static_assert(offsetof(Weapon, slotType) == 0x2750, "Weapon slot offset");

struct Loadout
{
    u8 pad[0x2c];
    static constexpr int SlotCount = 6;
    u32 equipped[SlotCount];
    u32 active;

    static FORCEINLINE bool IsValidSlot(int slot)
    {
        return static_cast<u32>(slot) < SlotCount;
    }

    static FORCEINLINE Weapon* ResolveActive(u32 handle)
    {
        unsigned copiedHandle = IndexOps::ThroughSimd(handle);
        if (handle == ~0u)
            return nullptr;
        const Entry& slot = g_EntInfoList_14241F1A8[IndexOps::ThroughSimd<u32>(u16(copiedHandle))];
        return slot.serial == (handle >> 16) ? reinterpret_cast<Weapon*>(slot.entity) : nullptr;
    }

    static FORCEINLINE Weapon* Resolve(u32 handle)
    {
        if (handle == ~0u)
            return nullptr;
        const Entry& slot = g_EntInfoList_14241F1A8[u16(handle)];
        return slot.serial == (handle >> 16) ? reinterpret_cast<Weapon*>(slot.entity) : nullptr;
    }
};

static_assert(offsetof(Loadout, active) == 0x44, "Active weapon handle offset");
extern "C" const u32 g_EquipmentFlags_14131FF10[];
}

// @decomp va=0x140fa5d20 size=194 symbol=GetEquipmentFlags_140FA5D20 status=cleaned subsys=weapons_and_combat
extern "C" u32 GetEquipmentFlags_140FA5D20(const byte* player)
{
    constexpr size_t loadoutOffset = 0x1688;
    auto* loadout = reinterpret_cast<const Loadout*>(player + loadoutOffset);
    u32 result = 0x40000;
    Weapon* active = Loadout::ResolveActive(*reinterpret_cast<const u32*>(player + loadoutOffset + offsetof(Loadout, active)));
    if (active && active->active && active->state != 2 && active->state != 4 && active->state != 11)
        result |= 1;

    for (size_t i = 0; i < Loadout::SlotCount; ++i)
    {
        if (!Loadout::IsValidSlot(int(i)))
            continue;
        Weapon* weaponInput = Loadout::Resolve(loadout->equipped[int(i)]);
        Weapon* weapon = PointerOps::ThroughCarry(weaponInput);
        if (weapon && (weapon->slotType == 4 || weapon->slotType == 5))
            result |= g_EquipmentFlags_14131FF10[WideOps::ThroughSimd(i)];
    }
    return result;
}
