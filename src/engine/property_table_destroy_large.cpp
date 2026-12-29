// Source Engine: Recursively frees property table fields, metadata strings, and child tables.

#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);

FORCEINLINE void FreeData(void* data)
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    g_allocator_14D40B538->free(data);
}

struct PropertyTable
{
    struct Field
    {
        byte pad[0x30];
        void* extra;
        void* reserved;
        void* name;
        byte pad2[0x28];
        PropertyTable* child;
        byte pad3[0x10];
    }* fields;
    int count;
    byte reserved[0x4ac];
    void* storage;
    byte padding[0x50];
};
}

// @decomp va=0x140219ae0 symbol=DestroyPropertyTable_140219AE0 status=cleaned name=DestroyPropertyTable_140219AE0 subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyPropertyTable_140219AE0(PropertyTable* table)
{
    if (table->fields)
    {
        for (int i = 0; i < table->count; ++i)
        {
            auto& field = table->fields[i];
            if (field.child)
                DestroyPropertyTable_140219AE0(field.child);
            FreeData(field.name);
            if (field.extra)
                FreeData(field.extra);
        }
        FreeData(table->fields);
        table->fields = nullptr;
    }
    FreeData(table->storage);
    SizedDelete_14117FCF0(table, sizeof(PropertyTable));
}
