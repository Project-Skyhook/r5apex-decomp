// Server template entity deletion helper.
#include <string.h>

namespace
{
struct Template
{
    char* name;
    char* data;
    char pad[8];
    int size;
    char* fixedData;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual char* Allocate(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static __forceinline Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

// @decomp va=0x140e1a130 symbol=DeleteTemplate_140E1A130 status=cleaned name=DeleteTemplate subsys=server_and_world
extern "C" void DeleteTemplate_140E1A130(Template* item)
{
    Memory()->Free(item->name);
    Memory()->Free(item->data);
    if (item->fixedData)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        char* data = item->fixedData;
        if (!allocator)
        {
            allocator = GetAllocator_140462930();
            data = item->fixedData;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->Free(data);
    }
    Memory()->Free(item);
}
