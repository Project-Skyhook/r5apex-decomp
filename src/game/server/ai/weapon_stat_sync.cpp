// Source Engine server AI: sync active weapon stat and clear task flags.
#include "tier0/platform.h"
#include <intrin.h>

namespace AIWeaponState
{
struct Weapon
{
    byte pad[0x58];
    short index;
    byte pad1[0x1224 - 0x5a];
    int syncedValue;
    byte pad2[0x1ac8 - 0x1228];
    int rawValue;
};
struct Entry { Weapon* weapon; unsigned serial; byte pad[36]; };
struct Inventory { byte pad[0x44]; unsigned active; };
struct NPC
{
    void** methods;
    byte pad[0x5a34 - 0x08];
    u32 padBits : 3;
    u32 flag3 : 1;
    u32 flag4 : 1;
    u32 restBits : 27;
    byte pad2[0x5d28 - 0x5a38];
    byte taskState[8];
};
struct Changes { byte pad[0x40]; short words[65536]; };
struct Globals { byte pad[0x78]; Changes* changes; };

extern "C"
{
    extern Entry entries_14241F1A8[];
    extern Globals* globals_14D4EC368;
    void ResetTask_140CB7110(byte* taskState, int arg1, bool flag);
}
} // namespace AIWeaponState

using namespace AIWeaponState;

// @decomp va=0x140e9cc00 size=179 status=cleaned symbol=AI_SyncWeaponStat_140E9CC00 name=sub_140e9cc00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SyncWeaponStat_140E9CC00(NPC* self)
{
    using GetInventory = Inventory* (*)(NPC*);
    auto inventory = reinterpret_cast<GetInventory>(self->methods[331])(self);
    unsigned value = inventory->active;
    if (value == ~0u)
        return;
    auto& entry = entries_14241F1A8[static_cast<u16>(value)];
    if (entry.serial != value >> 16)
        return;
    auto weapon = entry.weapon;
    if (!weapon)
        return;

    int clamped = weapon->rawValue > 0 ? weapon->rawValue : 0;
    if (weapon->syncedValue != clamped)
    {
        if (weapon->index != -1)
            _InterlockedOr16(&globals_14D4EC368->changes->words[weapon->index], 0x200);
        weapon->syncedValue = clamped;
    }
    self->flag3 = 0;
    volatile u8* taskState = self->taskState;
    _ReadWriteBarrier();
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(self), &address);
    self = reinterpret_cast<NPC*>(address);
    self->flag4 = 0;
    ResetTask_140CB7110(const_cast<byte*>(taskState), 0, true);
}
