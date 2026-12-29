// Source Engine game/shared: ReleasePhysicsScratch, ReleasePhysicsWorld, CreatePhysicsSpace, and 2 more helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PhysicsAllocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

static PhysicsAllocator* g_physicsAllocator;

struct WorldBodyLink
{
    u8 pad_00[8];
    WorldBodyLink* next;
};

struct PhysicsWorldLinks;
struct WorldJointLink;

struct JointType
{
    s32 size;
    void (*initialize)(WorldJointLink*);
};

struct JointBodyLink
{
    WorldJointLink* joint;
    void* body;
    JointBodyLink* next;
};

struct WorldJointLink
{
    PhysicsWorldLinks* world;
    WorldJointLink* next;
    WorldJointLink** previousLink;
    void* userData;
    u32 tag;
    const JointType* type;
    u32 flags;
    JointBodyLink sides[2];
    u64 state68;
    f32 limit70;
    f32 limit74;
    u64 state78;
    u64 state80;
    u64 state88;
    u64 state90;
};

struct PhysicsSpace
{
    const void* methods;
    u8 pad_08[8];
    s32 type;
    u8 pad_14[0x2e7c];
    s32 count;
    void* first;
    u32 cleanChildren;
    u32 cachedIndex;
    void* cachedGeometry;
};

struct PhysicsWorldLinks
{
    WorldBodyLink* firstBody;
    WorldJointLink* firstJoint;
    s32 bodyCount;
    s32 jointCount;
};
}

extern "C" PhysicsAllocator* CreateGlobalMemAlloc();
extern "C" void FreeWithSize_14117FCF0(void*, size_t);
extern "C" s64 g_ScratchCapacity_165710CD0;
extern "C" void* g_ScratchBuffer_165710CC0;
extern "C" u64 g_ScratchUsed_165710CC8;

// @decomp va=0x140aa7230 symbol=ReleasePhysicsScratch_140AA7230 status=cleaned name=ReleasePhysicsScratch subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReleasePhysicsScratch_140AA7230()
{
    if (g_ScratchCapacity_165710CD0 >= 0)
    {
        if (void* storage = g_ScratchBuffer_165710CC0)
        {
            if (!g_physicsAllocator)
                g_physicsAllocator = CreateGlobalMemAlloc();

            g_physicsAllocator->Free(storage);
            g_ScratchBuffer_165710CC0 = nullptr;
        }
        g_ScratchUsed_165710CC8 = 0;
    }
}

// @decomp va=0x140aa69d0 symbol=ReleasePhysicsWorld_140AA69D0 status=cleaned name=ReleasePhysicsWorld subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReleasePhysicsWorld_140AA69D0(PhysicsWorldLinks* world)
{
    auto* body = world->firstBody;
    while (body)
    {
        auto* next = body->next;
        FreeWithSize_14117FCF0(body, 0x370);
        body = next;
    }

    auto* joint = world->firstJoint;
    while (joint)
    {
        auto* next = joint->next;
        if (joint->flags & 1)
        {
            joint->world = nullptr;
            joint->sides[0].body = nullptr;
            joint->sides[0].next = nullptr;
            joint->sides[1].body = nullptr;
            joint->sides[1].next = nullptr;
        }
        else
        {
            if (!g_physicsAllocator)
                g_physicsAllocator = CreateGlobalMemAlloc();

            g_physicsAllocator->Free(joint);
        }
        joint = next;
    }
    FreeWithSize_14117FCF0(world, 0x50);
}


extern "C" const void* const PhysicsSpaceMethods_1414BE1C0[];
extern "C" void InitializePhysicsSpace_140A81060(PhysicsSpace* space, void* parent, s32 flags);

// @decomp va=0x140aa5b20 symbol=CreatePhysicsSpace_140AA5B20 status=cleaned name=CreatePhysicsSpace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE PhysicsSpace* CreatePhysicsSpace_140AA5B20()
{
    if (!g_physicsAllocator)
        g_physicsAllocator = CreateGlobalMemAlloc();

    auto* space = static_cast<PhysicsSpace*>(g_physicsAllocator->Alloc(0x4180));
    if (space)
    {
        InitializePhysicsSpace_140A81060(space, nullptr, 0);
        space->cleanChildren = 1;
        space->cachedIndex = 0;
        space->count = 0;
        space->first = nullptr;
        space->cachedGeometry = nullptr;
        space->methods = PhysicsSpaceMethods_1414BE1C0;
        space->type = 10;
        return space;
    }
    return nullptr;
}


// @decomp va=0x140aa6780 symbol=CreatePhysicsJoint_140AA6780 status=cleaned name=CreatePhysicsJoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE WorldJointLink* CreatePhysicsJoint_140AA6780(
    PhysicsWorldLinks* world, void*, const JointType* type)
{
    const size_t allocationSize = type->size;
    if (!g_physicsAllocator)
        g_physicsAllocator = CreateGlobalMemAlloc();

    auto* joint = static_cast<WorldJointLink*>(g_physicsAllocator->Alloc(allocationSize));
    joint->world = world;
    joint->next = nullptr;
    joint->previousLink = nullptr;
    joint->userData = nullptr;
    joint->tag = 0;
    joint->type = nullptr;
    joint->flags = 0;
    joint->sides[0].joint = joint;
    joint->sides[0].body = nullptr;
    joint->sides[0].next = nullptr;
    joint->sides[1].joint = joint;
    joint->sides[1].body = nullptr;
    joint->sides[1].next = nullptr;
    joint->state90 = 0;
    joint->state68 = 0;
    joint->limit70 = -1.0f;
    joint->limit74 = -1.0f;
    joint->state78 = 0;
    joint->state80 = 0;
    joint->state88 = 0;

    joint->next = world->firstJoint;
    joint->previousLink = &world->firstJoint;
    if (world->firstJoint)
        world->firstJoint->previousLink = &joint->next;
    world->firstJoint = joint;
    _ReadWriteBarrier();
    ++world->jointCount;

    joint->type = type;
    if (type->initialize)
        type->initialize(joint);
    return joint;
}


namespace
{
struct GeometryEntry
{
    u8 pad_00[0x10];
    void* points;
    s32 ownsData;
    void* indices;
    u8 pad_28[0x18];
};

struct GeometryBucket
{
    GeometryEntry* entries;
    s32 count;
    u8 pad_0c[0x84];
};

struct GeometryStorage
{
    GeometryBucket* buckets;
    s32 count;
    u8 pad_0c[0x0c];
    s32 releaseDirectly;
};

static FORCEINLINE void FreeGeometryStorage(void* memory)
{
    if (!g_physicsAllocator)
        g_physicsAllocator = CreateGlobalMemAlloc();
    g_physicsAllocator->Free(memory);
}
}

// @decomp va=0x140a8cbf0 symbol=ReleaseGeometryStorage_140A8CBF0 status=cleaned name=ReleaseGeometryStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReleaseGeometryStorage_140A8CBF0(GeometryStorage* storage)
{
    if (storage->releaseDirectly)
    {
        FreeGeometryStorage(storage);
        return;
    }

    for (s32 i = 0; i < storage->count; ++i)
    {
        GeometryBucket* bucket = &storage->buckets[i];
        for (s32 j = 0; j < bucket->count; ++j)
        {
            GeometryEntry* entries = bucket->entries;
            if (entries[j].ownsData)
            {
                FreeGeometryStorage(entries[j].points);
                FreeGeometryStorage(entries[j].indices);
            }
        }
        FreeGeometryStorage(bucket->entries);
    }
    FreeGeometryStorage(storage->buckets);
    FreeWithSize_14117FCF0(storage, 0x20);
}
