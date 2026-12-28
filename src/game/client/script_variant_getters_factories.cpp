// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace ClientFactory
{
struct Item
{
    const void* table;
    void* next;
    volatile s16 index;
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

using namespace ClientFactory;

extern "C" const void* Table_1413EF5C8[];

// @decomp va=0x1406e72b0 symbol=ClientFactory_1406E72B0 status=cleaned name=sub_1406e72b0 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_1406E72B0()
{
    Item* item = Allocate(0x18);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_1413EF5C8;
        item->index = -1;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413FB688[];

// @decomp va=0x1406e7360 symbol=ClientFactory_1406E7360 status=cleaned name=sub_1406e7360 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_1406E7360()
{
    Item* item = Allocate(0x18);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_1413FB688;
        item->index = -1;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413F2C18[];

// @decomp va=0x1406e7460 symbol=ClientFactory_1406E7460 status=cleaned name=sub_1406e7460 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_1406E7460()
{
    Item* item = Allocate(0x18);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_1413F2C18;
        item->index = -1;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_14142A8D8[];

// @decomp va=0x140747600 symbol=ClientFactory_140747600 status=cleaned name=sub_140747600 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140747600()
{
    Item* item = Allocate(0x60);
    if (item)
    {
        item->next = nullptr;
        item->table = Table_14142A8D8;
        item->index = -1;
        return item;
    }
    return nullptr;
}
