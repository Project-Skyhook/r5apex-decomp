// VPhysics slot object factory constructors
#include "tier0/platform.h"

namespace PhysicsSlotFactory
{
struct Item
{
    const void* table;
    void* next;
    s32 index;
};

struct Allocator;
struct Methods
{
    void* reserved;
    Item* (*allocate)(Allocator*, u64);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Item* Allocate(u64 bytes)
{
    auto* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator->methods->allocate(allocator, bytes);
}
}

using namespace PhysicsSlotFactory;

extern "C" const void* Table_1413D3C48[];

// @decomp va=0x1405b4320 symbol=PhysicsSlot_Create_1405B4320 status=cleaned name=PhysicsSlot_Create subsys=physics
extern "C" DECOMP_NOINLINE Item* PhysicsSlot_Create_1405B4320()
{
    Item* item = Allocate(0x20);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_1413D3C48;
        item->index = -1;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413E75D0[];

// @decomp va=0x1405b44e0 symbol=PhysicsSlot_Create_1405B44E0 status=cleaned name=PhysicsSlot_Create_2 subsys=physics
extern "C" DECOMP_NOINLINE Item* PhysicsSlot_Create_1405B44E0()
{
    Item* item = Allocate(0x20);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_1413E75D0;
        item->index = -1;
        return item;
    }
    return nullptr;
}
