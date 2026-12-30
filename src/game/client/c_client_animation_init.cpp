#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>

namespace
{
using Method = void (*)();

struct alignas(8) AnimationState
{
    int count;
    byte reserved04[0xbd4 - 4];
    float previousTime;
    byte reservedBD8[4];
    float position[3];
    float yaw;
    float pitch;
    bool initialized;
    byte reservedBF1[3];
    int frame[2];
};

struct ClientAnimating
{
    Method* vtable;
    byte reserved08[8];
    Method* interfaces[4];
    byte reserved30[0x10];
    Method* animationInterface;
    byte reserved48[0x8de - 0x48];
    u16 listIndex;
    byte reserved8E0[0xb88 - 0x8e0];
    AnimationState* state;
    byte reservedB90[0x1300 - 0xb90];
    u16 animationFlags;
    byte reserved1302[6];
    int sequence;
    byte reserved130C[0x10];
    int animationHandle;
    u16 activity;
};

struct MemoryAllocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(MemoryAllocator*, size_t);
    }* methods;
};

struct AnimationQueue
{
    byte reserved[0xc0020];
    ClientAnimating* entries[0x8000];
};

extern "C" MemoryAllocator* g_Allocator_14D40B538;
extern "C" MemoryAllocator* CreateGlobalMemAlloc_140462930();
extern "C" void InitBaseAnimation_1405EB5A0(ClientAnimating*);
extern "C" Method g_VTable_1413CB7D0[];
extern "C" Method g_VTable_1413D5FF8[];
extern "C" Method g_VTable_1413E50A8[];
extern "C" Method g_VTable_1413D8610[];
extern "C" Method g_VTable_1413D5888[];
extern "C" Method g_VTable_1413B0500[];
extern "C" long g_AnimationCount_168020958;
extern "C" AnimationQueue g_AnimationQueue_167F60940;

FORCEINLINE void AddAnimationToQueue(ClientAnimating* entity)
{
    if (entity->listIndex == 0xffff)
    {
        const long index = _InterlockedExchangeAdd(&g_AnimationCount_168020958, 1);
        u64 slot;
        _addcarry_u64(0, s64(index), 0, &slot);
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(&g_AnimationQueue_167F60940), 0, &address);
        reinterpret_cast<AnimationQueue*>(address)->entries[slot] = entity;
        entity->listIndex = static_cast<u16>(index);
    }
}
}

// @decomp va=0x1405ea930 symbol=InitClientAnimation_1405EA930 status=cleaned name=InitClientAnimation subsys=client_entities
extern "C" DECOMP_NOINLINE ClientAnimating* InitClientAnimation_1405EA930(ClientAnimating* entity, unsigned char animationMode)
{
    InitBaseAnimation_1405EB5A0(entity);
    entity->animationHandle = -1;
    entity->sequence = 0;
    entity->vtable = g_VTable_1413CB7D0;
    entity->interfaces[0] = g_VTable_1413D5FF8;
    entity->interfaces[1] = g_VTable_1413E50A8;
    entity->interfaces[2] = g_VTable_1413D8610;
    entity->interfaces[3] = g_VTable_1413D5888;
    entity->animationInterface = g_VTable_1413B0500;
    entity->activity = 0;
    entity->animationFlags = 0;

    if (animationMode == 1)
    {
        MemoryAllocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();

        auto* state = static_cast<AnimationState*>(allocator->methods->Alloc(allocator, sizeof(AnimationState)));
        if (state)
        {
            state->count = 0;
            state->position[0] = 0.0f;
            state->position[1] = 0.0f;
            state->position[2] = 0.0f;
            state->yaw = -1.0f;
            state->pitch = -1.0f;
            state->previousTime = -FLT_MAX;
            state->initialized = false;
            state->frame[0] = 0;
            state->frame[1] = 0;
        }
        else
            state = nullptr;
        entity->state = state;

        AddAnimationToQueue(entity);
    }
    return entity;
}
