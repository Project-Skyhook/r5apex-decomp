// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace ClientFactoryItems
{
struct Item
{
    const void* table;
    void* next;
    volatile s16 index;
    u8 reserved[14];
    unsigned long id;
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

using namespace ClientFactoryItems;

extern "C" const void* Table_1413FF710[];

// @decomp va=0x140707480 symbol=ClientFactory_140707480 status=cleaned name=sub_140707480 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140707480()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413FF710;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413F4C40[];

// @decomp va=0x140707690 symbol=ClientFactory_140707690 status=cleaned name=sub_140707690 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140707690()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413F4C40;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413FF500[];

// @decomp va=0x140707870 symbol=ClientFactory_140707870 status=cleaned name=sub_140707870 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140707870()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413FF500;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413ED250[];

// @decomp va=0x140707ae0 symbol=ClientFactory_140707AE0 status=cleaned name=sub_140707ae0 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140707AE0()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413ED250;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413FDFF0[];

// @decomp va=0x140707da0 symbol=ClientFactory_140707DA0 status=cleaned name=sub_140707da0 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140707DA0()
{
    Item* item = Allocate(0x60);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413FDFF0;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413F44E8[];

// @decomp va=0x140708150 symbol=ClientFactory_140708150 status=cleaned name=sub_140708150 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140708150()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413F44E8;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413F64D8[];

// @decomp va=0x1407082b0 symbol=ClientFactory_1407082B0 status=cleaned name=sub_1407082b0 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_1407082B0()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413F64D8;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413FB6C8[];

// @decomp va=0x140708400 symbol=ClientFactory_140708400 status=cleaned name=sub_140708400 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140708400()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413FB6C8;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413EE570[];

// @decomp va=0x140708ba0 symbol=ClientFactory_140708BA0 status=cleaned name=sub_140708ba0 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140708BA0()
{
    Item* item = Allocate(0x90);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413EE570;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413FEB68[];

// @decomp va=0x140708d40 symbol=ClientFactory_140708D40 status=cleaned name=sub_140708d40 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140708D40()
{
    Item* item = Allocate(0x30);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413FEB68;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_1413EB6E0[];

// @decomp va=0x140709030 symbol=ClientFactory_140709030 status=cleaned name=sub_140709030 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_140709030()
{
    Item* item = Allocate(0x40);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_1413EB6E0;
        return item;
    }
    return nullptr;
}

extern "C" const void* Table_141401220[];

// @decomp va=0x1407092c0 symbol=ClientFactory_1407092C0 status=cleaned name=sub_1407092c0 subsys=client_entities
extern "C" DECOMP_NOINLINE Item* ClientFactory_1407092C0()
{
    Item* item = Allocate(0x60);
    if (item)
    {
        item->id = -1;
        item->index = -1;
        item->table = Table_141401220;
        return item;
    }
    return nullptr;
}
