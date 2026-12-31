#include "tier0/memalloc.h"
#include <float.h>

namespace
{
struct Ragdoll
{
    int count;
    byte elements[0xbd0];
    float lastUpdate;
    byte reserved[4];
    float origin[3];
    float settleTime;
    float lastMove;
    bool asleep;
    float times[2];
    int reservedTail;
    static void* operator new(size_t) noexcept;
    Ragdoll()
    {
        count = 0;
        origin[0] = 0;
        origin[1] = 0;
        origin[2] = 0;
        settleTime = -1;
        lastMove = -1;
        lastUpdate = -FLT_MAX;
        asleep = false;
        times[0] = 0;
        times[1] = 0;
    }
};
static_assert(sizeof(Ragdoll) == 0xc00, "Ragdoll fields");
extern "C" bool RagdollInit_1407432B0(Ragdoll*, void*, void*, void*, int, void*, void*, void*, float);
extern "C" void RagdollDestroy_140743920(Ragdoll*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

inline void* Ragdoll::operator new(size_t size) noexcept
{
    return MemAlloc_Get()->AllocImpl(size);
}

static FORCEINLINE Ragdoll* AllocateRagdoll(void* entity, void* model, void* force, int bone,
    void* prevBones, void* currentBones, void* boneToWorld, float dt)
{
    Ragdoll* ragdoll = new Ragdoll;
    if (!RagdollInit_1407432B0(ragdoll, entity, model, force, bone, prevBones, currentBones, boneToWorld, dt))
    {
        if (ragdoll)
        {
            RagdollDestroy_140743920(ragdoll);
            SizedDelete_14117FCF0(ragdoll, sizeof(Ragdoll));
        }
        return nullptr;
    }
    return ragdoll;
}

// @decomp va=0x1407446b0 symbol=CreateRagdoll_1407446B0 status=cleaned name=CreateRagdoll subsys=client_entities
extern "C" DECOMP_NOINLINE Ragdoll* CreateRagdoll_1407446B0(void* entity, void* model, void* force, int bone,
    void* prevBones, void* currentBones, void* boneToWorld, float dt)
{
    return AllocateRagdoll(entity, model, force, bone, prevBones, currentBones, boneToWorld, dt);
}
