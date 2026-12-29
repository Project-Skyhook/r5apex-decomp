// Server inventory item enable and disable helpers.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct NetworkState
{
    virtual void Changed(void* field);
};

struct Item
{
    u8 pad[0x1258];
    NetworkState state;
    u8 reserved[0x3b];
    bool active;
};

struct Entry
{
    Item* item;
    u32 serial;
    u8 reserved[36];
};

extern "C" Entry g_Entities_14241F1A8[];

struct Inventory
{
    u8 pad[8];
    u32 primary[9];
    u32 secondary[6];
};

struct Owner
{
    struct Methods
    {
        void* pad[331];
        Inventory* (*GetInventory)(Owner*);
    }* methods;
};

template<int Count, bool Active>
static FORCEINLINE void Update(u32 (&handles)[Count])
{
    for (s64 i = 0; i < Count; ++i)
    {
        if (unsigned(i) >= Count)
            continue;
        u32 handle = handles[int(i)];
        if (handle == ~0u)
            continue;
        u64 offset;
        _addcarry_u64(0, u16(handle) * 6ull, 0, &offset);
        Entry& entry = *reinterpret_cast<Entry*>(reinterpret_cast<u64*>(g_Entities_14241F1A8) + offset);
        if (entry.serial != handle >> 16)
            continue;
        Item* item = entry.item;
        if (item && item->active != Active)
        {
            u64 pointer;
            _addcarry_u64(0, reinterpret_cast<u64>(item), 0, &pointer);
            item->state.Changed(&reinterpret_cast<Item*>(pointer)->active);
            item->active = Active;
        }
    }
}
}

// @decomp va=0x140ce00b0 symbol=Inventory_DisableItems_140CE00B0 status=cleaned name=Inventory_DisableItems subsys=server_and_world
extern "C" DECOMP_NOINLINE void Inventory_DisableItems_140CE00B0(Owner* self)
{
    Inventory* items = self->methods->GetInventory(self);
    Update<9, false>(items->primary);
    Update<6, false>(items->secondary);
}

// @decomp va=0x140ce01b0 symbol=Inventory_EnableItems_140CE01B0 status=cleaned name=Inventory_EnableItems subsys=server_and_world
extern "C" DECOMP_NOINLINE void Inventory_EnableItems_140CE01B0(Owner* self)
{
    Inventory* items = self->methods->GetInventory(self);
    Update<9, true>(items->primary);
    Update<6, true>(items->secondary);
}
