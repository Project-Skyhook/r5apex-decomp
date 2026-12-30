#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    unsigned references;
};

struct Value
{
    unsigned type;
    unsigned padding;
    Ref* reference;
};

struct Shared
{
    byte reserved[0x4430];
    int bucket;
};

struct Instance
{
    byte reserved[0x38];
    Shared* shared;
    int count;
    Value members[1];
};

extern "C" u64 g_AllocatedByBucket_14D4F3900[];
extern "C" u64 g_Allocated_14D4F38F8;
extern "C" void DestroyInstance_140B35EF0(Instance*);
}

// @decomp va=0x140b35f70 symbol=ReleaseStructInstance_140B35F70 status=cleaned name=SQStructInstance::Release subsys=particles
extern "C" DECOMP_NOINLINE void ReleaseStructInstance_140B35F70(Instance* instance)
{
    for (int i = 0; i < instance->count; ++i)
    {
        const Value& member = instance->members[i];
        if (member.type & 0x8000000u)
        {
            if (--member.reference->references == 0)
                member.reference->Release();
        }
    }
    DestroyInstance_140B35EF0(instance);
    u64& allocated = g_AllocatedByBucket_14D4F3900[PointerOps::ThroughSimd(instance)->shared->bucket];
    const unsigned size = (instance->count + 9) * 16;
    allocated -= size;
    g_Allocated_14D4F38F8 -= size;
    MemAlloc_Get()->FreeImpl(instance);
}
