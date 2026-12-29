// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace ClearInventory
{
struct Entity
{
    void** methods;
    byte head[0x58 - 8];
    short networkIndex;
    byte body[0x1688 - 0x5a];
    void** inventoryMethods;
    unsigned held[9];
    unsigned stowed[6];
    byte inventoryGap[12];
    byte slots[2];
    byte gap[0x17fc - 0x16da];
    int inventoryMode;
};
struct Slot { Entity* entity; unsigned serial; byte pad[36]; };
struct NetworkBits { byte pad[0x40]; short dirty[]; };
struct Network { byte pad[0x78]; NetworkBits* bits; };
extern "C" Slot slots_14241F1A8[];
extern "C" Network* network_14D4EC368;
extern "C" void ClearWeaponOwner_140E37010(void*);
extern "C" void ClearSlot_140CDFA00(Entity*, int);
extern "C" void ClearInventoryState_140CD5600(Entity*);
extern "C" void FinishInventoryClear_140CF7B80(Entity*);

static FORCEINLINE void ClearWeapon(Entity* entity, unsigned current, long long index, bool held)
{
    if (current != ~0u)
    {
        const Slot& slot = slots_14241F1A8[static_cast<unsigned short>(current)];
        unsigned slotSerial = slot.serial;
        unsigned serial = current >> 16;
        if (slotSerial == serial)
        {
            Entity* weapon = slot.entity;
            if (weapon)
            {
                unsigned checkedSerial;
                _addcarry_u32(0, 0, serial, &checkedSerial);
                if (slotSerial == checkedSerial)
                {
                    u64 checkedWeapon;
                    _addcarry_u64(0, 0, reinterpret_cast<u64>(weapon), &checkedWeapon);
                    if (checkedWeapon)
                        ClearWeaponOwner_140E37010(reinterpret_cast<byte*>(checkedWeapon) + 0x40);
                }
                auto& handle = (held ? entity->held : entity->stowed)[index];
                if (handle != ~0u)
                {
                    reinterpret_cast<void (*)(void*, unsigned*)>(entity->inventoryMethods[0])(&entity->inventoryMethods, &handle);
                    handle = ~0u;
                }
            }
        }
    }
}
}
using namespace ClearInventory;

// @decomp va=0x140cd5400 symbol=ClearInventory_140CD5400 status=cleaned name=ClearInventory::vfunc_134 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearInventory_140CD5400(Entity* entity)
{
    size_t i = 0;
    unsigned char empty = 0xff;
    volatile unsigned char expected = empty;
    for (; i < 2; ++i)
    {
        reinterpret_cast<void (*)(Entity*, int, int)>(entity->methods[0xa40 / 8])(entity, static_cast<int>(i), 0);
        auto& slot = entity->slots[static_cast<int>(i)];
        if (slot != empty)
        {
            short index = entity->networkIndex;
            if (index != -1)
            {
                _InterlockedOr16(&network_14D4EC368->bits->dirty[index], 0x200);
                empty = expected;
            }
            slot = 0xff;
        }
    }
    for (long long i = 0; i < 9; ++i)
        ClearWeapon(entity, entity->held[static_cast<int>(i)], static_cast<int>(i), true);
    for (long long i = 0; i < 6; ++i)
        ClearWeapon(entity, entity->stowed[static_cast<int>(i)], static_cast<int>(i), false);
    reinterpret_cast<void (*)(Entity*, int)>(entity->methods[0x98 / 8])(entity, 0);
    if (entity->inventoryMode == 2)
        reinterpret_cast<void (*)(Entity*)>(entity->methods[0xbe0 / 8])(entity);
    else if (entity->inventoryMode == 3)
        reinterpret_cast<void (*)(Entity*)>(entity->methods[0xbe8 / 8])(entity);
    for (long long i = 0; i < 2; ++i)
        ClearSlot_140CDFA00(entity, static_cast<int>(i));
    ClearInventoryState_140CD5600(entity);
    FinishInventoryClear_140CF7B80(entity);
}
