#include "vphysics/ivp_hash.h"
#include <cstring>
#include <new>
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include "tier0/memalloc.h"

namespace
{
static FORCEINLINE void* Allocate(size_t size)
{
    return MemAlloc_Get()->AllocImpl(size);
}

using IvpVHashImpl::IVP_VHash;
using PhysIvpQHullImpl::HashStore18;

struct PairHash
{
    const void* methods;
    const void* base;
    IVP_VHash* buckets;
    HashStore18* lookup;
    void* elements;
    s64 capacity;
    s64 grow;
    void* links;
    s64 linkCapacity;
    s64 linkGrow;
    u16 head, tail, firstFree, count;
    u16 used, last;
    u64 extra;
    u64 extraCapacity;
    u16 first, active;
    u32 flags;
    void* baseElements;
};
static_assert(sizeof(PairHash) == 0x80, "Physics object pair hash size");

extern "C" const byte PairMethods_1413A9558[], BaseMethods_1413A9090[];
extern "C" const byte BucketMethods_1413A90A8[], HashMethods_1413A94F8[];
}

// @decomp va=0x14058f160 symbol=CreateObjectPairHash_14058F160 status=cleaned name=CPhysicsInterface::CreateObjectPairHash subsys=physics
extern "C" DECOMP_NOINLINE PairHash* CreateObjectPairHash_14058F160()
{
    auto hash = static_cast<PairHash*>(Allocate(sizeof(PairHash)));
    if (hash)
    {
        hash->methods = PairMethods_1413A9558;
        hash->base = BaseMethods_1413A9090;
        auto buckets = static_cast<IVP_VHash*>(Allocate(sizeof(IVP_VHash)));
        if (buckets)
        {
            new (buckets) IVP_VHash(1024);
            // The pair hash specializes the bucket table after base construction.
            const void* methods = BucketMethods_1413A90A8;
            memcpy(buckets, &methods, sizeof(methods));
        }
        else
            buckets = nullptr;
        hash->buckets = buckets;
        hash->base = HashMethods_1413A94F8;
        hash->elements = nullptr;
        hash->capacity = 0;
        hash->grow = 0;
        hash->links = nullptr;
        hash->linkCapacity = 0;
        hash->linkGrow = 0;
        hash->used = 0;
        hash->last = 0xffff;
        hash->head = 0xffff;
        hash->tail = 0xffff;
        hash->firstFree = 0xffff;
        hash->count = 0;
        hash->extra = 0;
        hash->baseElements = *static_cast<void* volatile*>(PointerOps::ThroughCarry(&hash->elements));
        auto* allocator = g_pMemAlloc_14D40B538;
        hash->extraCapacity = 0;
        hash->first = 0xffff;
        hash->active = 0;
        hash->flags = 0;
        if (!allocator)
            g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        auto* storage = static_cast<HashStore18*>(allocator->AllocImpl(sizeof(HashStore18)));
        hash->lookup = storage ? PhysIvpQHullImpl::IVP_HashStore_Init(storage, 1024) : nullptr;
    }
    else
        hash = nullptr;
    return hash;
}
