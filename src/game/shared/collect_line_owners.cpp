#include "tier0/wide_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
struct List
{
    void** data;
    s64 capacity, grow, initial;
    void* storage[16];
    s64 count;
};
struct Node { byte pad[0x60]; void* owner; };
struct Context { byte pad[0xd0]; List list; };
extern "C" void* g_Excluded_168160A78;
extern "C" void* g_pWorldEnt_14D4ECEF8;
extern "C" void Grow_1406B65D0(List*, s64);
}

static FORCEINLINE bool CollectOwner(Context* context, Node* node, void* excluded)
{
    if (!node->owner || node->owner == excluded)
        return false;
    List& list = context->list;
    s64 index = list.count;
    s64 count = index;
    s64 extra = WideOps::ThroughCarry(index - list.capacity + 1);
    _ReadWriteBarrier();
    if (extra > 0)
    {
        if (list.grow < 0)
        {
            list.grow = list.initial;
            if (list.capacity)
            {
                size_t bytes = list.capacity * sizeof(void*);
                void** data = static_cast<void**>(MemAlloc_Get()->AllocImpl(bytes));
                memmove(data, list.data, bytes);
                list.data = data;
            }
            else
                list.data = nullptr;
        }
        Grow_1406B65D0(&list, extra);
        count = list.count;
    }
    list.count = count + 1;
    list.data[index] = node->owner;
    return false;
}

// @decomp va=0x1408b6580 symbol=CollectOtherOwners_1408B6580 status=cleaned name=CollectOtherOwners subsys=client_entities
extern "C" DECOMP_NOINLINE bool CollectOtherOwners_1408B6580(Context* context, Node* node)
{
    return CollectOwner(context, node, g_Excluded_168160A78);
}

// @decomp va=0x140c497f0 symbol=CEntsAlongLineFilter_EnumElement_140C497F0 status=cleaned name=CollectOtherOwners subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CEntsAlongLineFilter_EnumElement_140C497F0(Context* context, Node* node)
{
    return CollectOwner(context, node, g_pWorldEnt_14D4ECEF8);
}
