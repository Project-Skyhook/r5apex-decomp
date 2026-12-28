// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace ClientSlotFactory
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

using namespace ClientSlotFactory;

extern "C" const void* Table_14142ADA8[];

// @decomp va=0x1407478b0 symbol=ClientFactory_1407478B0 status=cleaned name=sub_1407478b0 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_1407478B0()
{
    Item* item = Allocate(0x18);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_14142ADA8;
        item->index = -1;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_141426B40[];

// @decomp va=0x1407a1900 symbol=ClientFactory_1407A1900 status=cleaned name=sub_1407a1900 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_1407A1900()
{
    Item* item = Allocate(0x18);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_141426B40;
        item->index = -1;
        return item;
    }
    return nullptr;
}
