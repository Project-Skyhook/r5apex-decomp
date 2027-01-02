#include "tier0/platform.h"

namespace {
struct Entity;
struct Entry {
    Entity* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry g_entList_141F33F58[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_entList_141F33F58[u16(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct Equipment {
    byte pad[8];
    u32 primary[9];
    u32 secondary[6];
    FORCEINLINE Entity* Get(int slot) const
    {
        if (unsigned(slot) >= 6) return nullptr;
        return Resolve(secondary[slot]);
    }
};
struct Player {
    struct Methods {
        void* pad[0x848 / 8];
        Equipment* (*GetEquipment)(Player*);
    }* methods;
    byte pad[0x1700 - 8];
    u8 primary[0x16];
    u8 secondary[3];
    u8 modes[3];
};
static FORCEINLINE u8 FindSlot(Player* self, Entity* entity)
{
    s64 i;
    if (entity)
    {
        Equipment* slots = self->methods->GetEquipment(self);
        for (i = 0; i < 6; ++i)
        {
            Entity* entry = slots->Get(int(i));
            if (entity == entry)
                return u8(i);
        }
    }
    return 0xff;
}
}

// @decomp va=0x1407cf820 symbol=SetClientSecondarySlot_1407CF820 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void SetClientSecondarySlot_1407CF820(Player* self, u32 index, Entity* entity, u8 mode)
{
    u8 i = FindSlot(self, entity);
    self->modes[index] = mode;
    self->secondary[index] = i;
}
