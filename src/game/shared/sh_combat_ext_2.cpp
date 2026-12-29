// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "mathlib/vector.h"
#include "vscript/script_numeric.h"
#include "tier1/utl_tree_free_values.h"

// --- Merged from wc2_ode_space_links.cpp ---
namespace src_u0 {
// Source Engine game/shared: dxSpace_Client::remove, dxSpace_Client::getGeom, and dxSweepSpace_Client::remove helpers.

namespace
{
struct GeometrySpace;

struct GeometryLink
{
    u8 prefix[0x14];
    s32 sweepIndex;
    u8 pad_18[8];
    GeometryLink* next;
    GeometryLink** previousLink;
    GeometrySpace* space;
};

struct GeometrySpace
{
    u8 prefix[0x2e90];
    s32 count;
    GeometryLink* first;
    u8 pad_2ea0[4];
    s32 cachedIndex;
    GeometryLink* cachedGeometry;
};
}

extern "C" void InvalidateGeometrySpace_140A816D0(GeometrySpace* space);

static FORCEINLINE void UnlinkGeometry(GeometrySpace* space, GeometryLink* geom)
{
    if (geom->next)
        geom->next->previousLink = geom->previousLink;
    *geom->previousLink = geom->next;

    --space->count;
    geom->next = nullptr;
    geom->previousLink = nullptr;
    geom->space = nullptr;
    space->cachedGeometry = nullptr;
}

// @decomp va=0x140a81a50 symbol=RemoveGeometry_140A81A50 status=cleaned name=dxSpace_Client::remove subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RemoveGeometry_140A81A50(GeometrySpace* space, GeometryLink* geom)
{
    UnlinkGeometry(space, geom);
    InvalidateGeometrySpace_140A816D0(space);
}

// @decomp va=0x140a819a0 symbol=FindGeometry_140A819A0 status=cleaned name=dxSpace_Client::getGeom subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE GeometryLink* FindGeometry_140A819A0(GeometrySpace* space, s32 index)
{
    GeometryLink* geometry;
    if (space->cachedGeometry && static_cast<u32>(space->cachedIndex) == static_cast<u32>(index) - 1u)
    {
        geometry = space->cachedGeometry->next;
    }
    else
    {
        geometry = space->first;
        for (s32 i = 0; i < index; ++i)
        {
            if (!geometry)
                return nullptr;
            geometry = geometry->next;
        }
    }

    space->cachedIndex = index;
    space->cachedGeometry = geometry;
    return geometry;
}


extern "C" void SweepSpace_RemoveIdx_aa3070_P6(u8* space, s32* index);

// @decomp va=0x140aa4400 symbol=RemoveSweepGeometry_140AA4400 status=cleaned name=dxSweepSpace_Client::remove subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RemoveSweepGeometry_140AA4400(GeometrySpace* space, GeometryLink* geom)
{
    if (geom->sweepIndex != -1)
        SweepSpace_RemoveIdx_aa3070_P6(reinterpret_cast<u8*>(space), &geom->sweepIndex);

    UnlinkGeometry(space, geom);
    InvalidateGeometrySpace_140A816D0(space);
}
} // namespace src_u0

// --- Merged from wc2_owned_physics_storage.cpp ---
namespace src_u1 {
// Source Engine game/shared: ReleaseOwnedPhysicsStorage implementation.

namespace
{
struct AuxiliaryStorage
{
    u8 state[16];
    void* primaryBlock;
    void* secondaryBlock;
};

struct OwnedPhysicsStorage
{
    void* firstBuffer;
    void* firstInterface;
    void* secondBuffer;
    void* secondInterface;
    AuxiliaryStorage* auxiliary;
};
}

extern "C" void ResetAuxiliaryStorage_140F6E870(AuxiliaryStorage* storage);
extern "C" void FreePhysicsBlock_140F6E800(void* block);
extern "C" void ReleaseSizedAllocation_14117FCF0(void* block, u64 size);
extern "C" void ReleasePhysicsBuffer_140AA69D0(void* buffer);

// @decomp va=0x140a844a0 symbol=ReleaseOwnedPhysicsStorage_140A844A0 status=cleaned name=ReleaseOwnedPhysicsStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReleaseOwnedPhysicsStorage_140A844A0(OwnedPhysicsStorage* storage)
{
    auto* auxiliary = storage->auxiliary;
    if (auxiliary)
    {
        ResetAuxiliaryStorage_140F6E870(auxiliary);
        if (auxiliary->primaryBlock)
            FreePhysicsBlock_140F6E800(auxiliary->primaryBlock);
        if (auxiliary->secondaryBlock)
            FreePhysicsBlock_140F6E800(auxiliary->secondaryBlock);
        ReleaseSizedAllocation_14117FCF0(auxiliary, sizeof(AuxiliaryStorage));
        storage->auxiliary = nullptr;
    }

    using DeletingDestructor = void (*)(void*, unsigned int);
    if (void* object = storage->firstInterface)
    {
        (*static_cast<DeletingDestructor**>(object))[0](object, 1);
        storage->firstInterface = nullptr;
    }
    if (storage->firstBuffer)
    {
        ReleasePhysicsBuffer_140AA69D0(storage->firstBuffer);
        storage->firstBuffer = nullptr;
    }
    if (void* object = storage->secondInterface)
    {
        (*static_cast<DeletingDestructor**>(object))[0](object, 1);
        storage->secondInterface = nullptr;
    }
    if (storage->secondBuffer)
    {
        ReleasePhysicsBuffer_140AA69D0(storage->secondBuffer);
        storage->secondBuffer = nullptr;
    }
}
} // namespace src_u1

// --- Merged from wc2_particle_contexts.cpp ---
namespace src_u2 {
// Source Engine game/shared: C_OP_WorldTraceConstraint::InitializeTraceScratch and C_INIT_PositionWarp::InitializePositionWarpContext helpers.

namespace
{
struct TraceConstraint
{
    u8 pad_00[0x70];
    s32 collisionMode;
};

struct ParticleAllocation
{
    u8 pad_00[0xa0];
    s32 maxParticles;
};

struct TraceScratch
{
    s32* traceIndices;
    void* queryData;
};

struct ParticleSystem
{
    u8 pad_00[0x1a0];
    void*** query;
};

using TraceDataInit = void (*)(void*, void*, s64);

struct PositionWarpTiming
{
    u8 pad_00[0x50];
    s32 frame;
};

#pragma pack(push, 4)
struct PositionWarpContext
{
    s32 frame;
    u32 tick;
    u32 subTick;
};
#pragma pack(pop)
}

extern "C" ParticleSystem* volatile g_ParticleSystem_14D4E6D68;

// @decomp va=0x140aaa100 symbol=InitializeTraceScratch_140AAA100 status=cleaned name=C_OP_WorldTraceConstraint::InitializeTraceScratch subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeTraceScratch_140AAA100(
    const TraceConstraint* constraint, const ParticleAllocation* collection, TraceScratch* scratch)
{
    volatile TraceScratch* output = scratch;
    if (constraint->collisionMode == 0)
    {
        s32* indices = reinterpret_cast<s32*>(scratch + 1);
        output->traceIndices = indices;
        auto* queryStorage = reinterpret_cast<s32*>(scratch) + (static_cast<s64>(collection->maxParticles) + 4);
        auto* system = g_ParticleSystem_14D4E6D68;
        output->queryData = queryStorage;
        const s64 count = collection->maxParticles;
        auto query = system->query;
        reinterpret_cast<TraceDataInit>((*query)[12])(query, indices, count);
    }
    else
    {
        output->queryData = nullptr;
    }
}

// @decomp va=0x140ab7640 symbol=InitializePositionWarpContext_140AB7640 status=cleaned name=C_INIT_PositionWarp::InitializePositionWarpContext subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializePositionWarpContext_140AB7640(
    const void*, const PositionWarpTiming* timing, PositionWarpContext* context)
{
    context->frame = timing->frame;
    context->tick = 0;
    context->subTick = 0;
}
} // namespace src_u2

// --- Merged from wc2_physics_arena.cpp ---
namespace src_u3 {
// Source Engine game/shared: AllocatePhysicsArena implementation.

namespace
{
struct ArenaBlock
{
    ArenaBlock* next;
    s32 used;
    s32 capacity;
};

struct PhysicsArena
{
    ArenaBlock* first;
    ArenaBlock* active;
};

struct ArenaAllocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};

static ArenaAllocator* g_arenaAllocator;
}

extern "C" ArenaAllocator* CreateGlobalMemAlloc();

static FORCEINLINE ArenaBlock* CreateArenaBlock()
{
    if (!g_arenaAllocator)
        g_arenaAllocator = CreateGlobalMemAlloc();
    return static_cast<ArenaBlock*>(g_arenaAllocator->Alloc(0x4000));
}

static FORCEINLINE void AlignArenaBlock(ArenaBlock* block)
{
    const u32 base = static_cast<u32>(reinterpret_cast<size_t>(block));
    u32 padded;
    _addcarry_u32(0, static_cast<u32>(block->used), 15, &padded);
    block->used = static_cast<s32>(((padded + base) & ~u32{15}) - base);
}

// @decomp va=0x140a8cd80 symbol=AllocatePhysicsArena_140A8CD80 status=cleaned name=AllocatePhysicsArena subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* AllocatePhysicsArena_140A8CD80(PhysicsArena* arena, s32 bytes)
{
    if (!arena->first)
    {
        arena->first = arena->active = CreateArenaBlock();
        arena->first->next = nullptr;
        arena->first->used = sizeof(ArenaBlock);
        arena->first->capacity = 0x4000;
        AlignArenaBlock(arena->first);
    }
    else if (arena->active->used + bytes > arena->active->capacity)
    {
        if (!arena->active->next)
        {
            arena->active->next = CreateArenaBlock();
            arena->active->next->capacity = 0x4000;
            arena->active->next->next = nullptr;
        }
        arena->active = arena->active->next;
        arena->active->used = sizeof(ArenaBlock);
        AlignArenaBlock(arena->active);
    }

    auto* active = arena->active;
    const s64 offset = active->used;
    active->used = static_cast<s32>(offset) + bytes;
    auto* allocation = reinterpret_cast<u8*>(active) + offset;
    AlignArenaBlock(arena->active);
    return allocation;
}
} // namespace src_u3

// --- Merged from wc2_physics_limits.cpp ---
namespace src_u4 {
// Source Engine game/shared: C_PhysicsObject::SetPhysicsObjectNonnegativePair implementation.

namespace
{
struct PhysicsObjectPair
{
    u8 pad_00[0x90];
    f32 first;
    f32 second;
};
}

// @decomp va=0x140a892b0 symbol=SetPhysicsObjectNonnegativePair_140A892B0 status=cleaned name=C_PhysicsObject::SetPhysicsObjectNonnegativePair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetPhysicsObjectNonnegativePair_140A892B0(
    PhysicsObjectPair* object, const f32* first, const f32* second)
{
    if (first)
        object->first = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(*first)));
    if (second)
        object->second = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(*second)));
}
} // namespace src_u4

// --- Merged from wc2_physics_release.cpp ---
namespace src_u5 {
// Source Engine game/shared: ReleasePhysicsScratch, ReleasePhysicsWorld, CreatePhysicsSpace, and 2 more helpers.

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
} // namespace src_u5

// --- Merged from wc2_scalar_vector_math.cpp ---
namespace src_u6 {
// Source Engine game/shared: ClampFloat and LengthXZ helpers.

// @decomp va=0x140a6ed70 symbol=ClampFloat_140A6ED70 status=cleaned name=ClampFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ClampFloat_140A6ED70(f32 value, f32 lower, f32 upper)
{
    const f32 atLeastLower = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(lower), _mm_set_ss(value)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(atLeastLower), _mm_set_ss(upper)));
}

// @decomp va=0x140a6ee00 symbol=LengthXZ_140A6EE00 status=cleaned name=LengthXZ subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 LengthXZ_140A6EE00(const Vector* vector)
{
    const f32 squareLength = vector->x * vector->x + vector->z * vector->z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squareLength)));
}
} // namespace src_u6

// --- Merged from wc2_screen_fields.cpp ---
namespace src_u7 {
// Source Engine game/shared: ScriptQuery implementation.

namespace
{
struct ScreenConfig
{
    u8 pad_00[0x13e4];
    s32 firstValue;
    s32 secondValue;
    s32 thirdValue;
    s32 firstFloatValue;
    s32 secondFloatValue;
    s32 thirdFloatValue;
};
}

extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" const char g_InvalidScreenIndex_1414BADA8[];

// @decomp va=0x140a61780 symbol=ScriptQuery_140A61780 status=cleaned name=ScriptQuery subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 ScriptQuery_140A61780(void* self, s32 index)
{
    const auto* config = static_cast<const ScreenConfig*>(self);
    if (static_cast<u32>(index) <= 2)
    {
        switch (index)
        {
        case 1:
            return config->secondValue;
        case 2:
            return config->thirdValue;
        default:
            return config->firstValue;
        }
    }
    LogWarning_1408ddb70(g_InvalidScreenIndex_1414BADA8, index);
    return 0;
}

// @decomp va=0x140a617d0 symbol=ScriptQuery_140A617D0 status=cleaned name=ScriptQuery subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ScriptQuery_140A617D0(void* self, s32 index)
{
    const auto* config = static_cast<const ScreenConfig*>(self);
    if (static_cast<u32>(index) <= 2)
    {
        switch (index)
        {
        case 1:
            return static_cast<f32>(config->secondFloatValue);
        case 2:
            return static_cast<f32>(config->thirdFloatValue);
        default:
            return static_cast<f32>(config->firstFloatValue);
        }
    }
    LogWarning_1408ddb70(g_InvalidScreenIndex_1414BADA8, index);
    return 0.0f;
}
} // namespace src_u7

// --- Merged from wc2_script_config.cpp ---
namespace src_u8 {
// Source Engine game/shared: GetScriptConfigFloat implementation.

namespace
{
using ScriptNumeric::VM;
using ScriptNumeric::Value;
}

extern "C" void* g_ConfigData_142346BC8;
extern "C" f32 ReadConfigFloat_140474A20(void* values, const char* key, f32 fallback);
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" const char g_InvalidKeyName_1414BD800[];

// @decomp va=0x140a6ec00 symbol=GetScriptConfigFloat_140A6EC00 status=cleaned name=GetScriptConfigFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 GetScriptConfigFloat_140A6EC00(VM* vm)
{
    const auto* key = reinterpret_cast<const char*>(reinterpret_cast<u64>(vm->args[1].stringObject) + 0x40);
    f32 value;
    if (key && *key)
        value = ReadConfigFloat_140474A20(g_ConfigData_142346BC8, key, 0.0f);
    else
    {
        LogWarning_1408ddb70(g_InvalidKeyName_1414BD800);
        value = 0.0f;
    }

    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return ScriptNumeric::Push(vm, result);
}
} // namespace src_u8

// --- Merged from wc2_sort_records.cpp ---
namespace src_u9 {
// Source Engine game/shared: SortThreePhysicsRecords implementation.

namespace
{
struct SortRecord
{
    u64 fields[2];
};

using RecordLess = bool (*)(const SortRecord*, const SortRecord*);

FORCEINLINE void SwapSortRecords(SortRecord* first, SortRecord* second)
{
    const SortRecord saved = *first;
    *first = *second;
    *second = saved;
}
}

// @decomp va=0x140aa7600 symbol=SortThreePhysicsRecords_140AA7600 status=cleaned name=SortThreePhysicsRecords subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SortThreePhysicsRecords_140AA7600(
    SortRecord* first, SortRecord* middle, SortRecord* last, RecordLess less)
{
    if (less(middle, first))
        SwapSortRecords(middle, first);

    if (less(last, middle))
    {
        SwapSortRecords(last, middle);
        if (less(middle, first))
            SwapSortRecords(middle, first);
    }
}
} // namespace src_u9

// --- Merged from wc2_sweep_range.cpp ---
namespace src_u10 {
// Source Engine game/shared: SweepSpaceBatchAdd implementation.

namespace
{
constexpr s32 kMaxSweepEntries = 1024;
constexpr u16 kAllocatedSweepEntry = 0xfffe;

struct SweepShapeEntry
{
    u8 pad_00[0x14];
    u32 sweepIndex;
};

struct SweepManager
{
    u8 pad_00[0x3e818];
    s32 count;
    u16 firstFree;
    u16 nextFree[kMaxSweepEntries];
    size_t entries[kMaxSweepEntries];
    u8 sweepSpace[1];
};
}

extern "C" u8* g_pSweepSpaceMgr_P5;
extern "C" void SweepSpace_InsertRange_aa3740_P5(u8* sub, u8** geometries, s32 count);

// @decomp va=0x140aa2fd0 symbol=SweepSpaceBatchAdd_140AA2FD0 status=cleaned name=SweepSpaceBatchAdd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SweepSpaceBatchAdd_140AA2FD0(void*, u8** geometries, s32 count)
{
    auto* manager = reinterpret_cast<SweepManager*>(g_pSweepSpaceMgr_P5);
    const s32 slotsAvailable = kMaxSweepEntries - manager->count;
    if (count > slotsAvailable)
        count = slotsAvailable;

    const s64 insertionCount = count;
    if (count > 0)
    {
        s64 i = 0;
        do
        {
            auto* shape = reinterpret_cast<SweepShapeEntry*>(geometries[i]);
            const u16 index = manager->firstFree;
            const u16 nextFree = manager->nextFree[index];
            ++manager->count;
            manager->firstFree = nextFree;
            manager->nextFree[index] = kAllocatedSweepEntry;
            shape->sweepIndex = index;
            manager->entries[index] = reinterpret_cast<size_t>(shape) | 1;
            ++i;
        }
        while (i < insertionCount);
    }

    SweepSpace_InsertRange_aa3740_P5(manager->sweepSpace, geometries, count);
}
} // namespace src_u10

// --- Merged from wc2_vector_length.cpp ---
namespace src_u11 {
// Source Engine game/shared: NormalizeVector implementation.

namespace
{
struct Vector3
{
    f32 x, y, z;
};

static FORCEINLINE f32 LengthSquared(const Vector3& value)
{
    return value.x * value.x + value.y * value.y + value.z * value.z;
}
}

// @decomp va=0x140a6ee20 symbol=NormalizeVector_140A6EE20 status=cleaned name=NormalizeVector subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 NormalizeVector_140A6EE20(Vector3* vector)
{
    const f32 length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSquared(*vector))));
    if (length > 0.0f)
    {
        const f32 scale = 1.0f / length;
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
    else
    {
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = 0.0f;
    }
    return length;
}
} // namespace src_u11

// --- Merged from wc2_viewport_cleanup_template_large.cpp ---
namespace src_u12 {
// Source Engine game/shared: FullscreenViewport::RemovePanels implementation.

namespace
{
using Tree = UtlTree::CUtlRBTree<s32, 32>;
using TreeNode = UtlTree::RBNode<s32, 32>;

struct Panel
{
    struct Table
    {
        void* reserved00[11];
        void* (*GetHandle)(Panel*);
        void* reserved60[74];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};

struct Manager
{
    struct Table
    {
        void* reserved[51];
        void (*Remove)(Manager*, void*);
    }* methods;
};

struct Viewport
{
    u8 reserved00[0x2e8];
    Panel* background;
    Tree tree;
    u8 reserved320[8];

    Panel** panels;
    u8 reserved330[16];
    s32 count;
    u8 reserved344[12];
    void* focus;
    void* lastFocus;
};

extern "C" TreeNode* TreeLinks_140A6D860(Tree*, s32);
extern "C" void TreeRemoveAll_140A6D760(Tree*);
extern "C" Manager* g_Panels_14D40B358;
}

// @decomp va=0x140a6c9e0 symbol=RemovePanels_140A6C9E0 status=cleaned name=FullscreenViewport::RemovePanels subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RemovePanels_140A6C9E0(Viewport* viewport)
{
    for (s32 index = 0; index < viewport->count; ++index)
    {
        auto* panel = viewport->panels[index];
        auto* handle = panel->methods->GetHandle(panel);
        g_Panels_14D40B358->methods->Remove(g_Panels_14D40B358, handle);
    }
    if (viewport->background)
    {
        viewport->background->methods->MarkForDeletion(viewport->background);
        viewport->background = nullptr;
    }

    TreeValueCleanup::FreeValues<s32, 32, TreeLinks_140A6D860, TreeRemoveAll_140A6D760>(&viewport->tree);
    viewport->count = 0;
    viewport->focus = nullptr;
    viewport->lastFocus = nullptr;
}
} // namespace src_u12

// --- Merged from wc2_viewport_destroy_large.cpp ---
namespace src_u13 {
// Source Engine game/shared: BaseViewport_Destroy implementation.

namespace
{
struct Panel
{
    struct Table
    {
        void* pad[86];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};
struct Allocator
{
    struct Table
    {
        void* pad[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* pad[36];
        void (*Remove)(Manager*, void*, u16);
    }* methods;
};
extern "C" Manager* g_Manager_14D40B3C0;
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
struct Memory
{
    void* data;
    s64 capacity;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
            data = nullptr;
        }
        capacity = 0;
    }
};
struct Tree
{
    void* compare;
    Memory memory;
    byte pad[24];
};
struct Viewport
{
    void* methods;
    byte pad[0x60];
    void* panel;
    byte pad1[0x2d0 - 0x70];
    void* viewportMethods;
    byte pad2[0x10];
    Panel* background;
    Tree tree;
    Memory panels;
    int count;
    byte pad3[4];
    bool external, initialized;
    byte pad4[0x378 - 0x34a];
    u16 token;
};
extern "C" void* g_Methods_1414BC6E0[];
extern "C" void* g_ViewportMethods_1414BBCF8[];
extern "C" void RemovePanels_140A6C9E0(Viewport*);
extern "C" void TreeFreeValues_140A6D5C0(Tree*);
extern "C" void PurgeTree_140A6D7F0(Tree*);
extern "C" void DestroyBase_14049E930(Viewport*);
}

// @decomp va=0x140a6cc10 symbol=BaseViewport_Destroy_140A6CC10 status=cleaned name=BaseViewport_Destroy subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BaseViewport_Destroy_140A6CC10(Viewport* self)
{
    self->methods = g_Methods_1414BC6E0;
    self->viewportMethods = g_ViewportMethods_1414BBCF8;
    g_Manager_14D40B3C0->methods->Remove(g_Manager_14D40B3C0, self->panel, self->token);
    self->initialized = false;
    if (!self->external && self->background)
        self->background->methods->MarkForDeletion(self->background);
    self->background = nullptr;
    RemovePanels_140A6C9E0(self);
    self->count = 0;
    self->panels.Purge();
    self->panels.Purge();
    u64 address;
    _addcarry_u64(0, uintptr_t(self), offsetof(Viewport, tree), &address);
    Tree* tree = reinterpret_cast<Tree*>(address);
    TreeFreeValues_140A6D5C0(tree);
    PurgeTree_140A6D7F0(tree);
    PurgeTree_140A6D7F0(tree);
    tree->memory.Purge();
    DestroyBase_14049E930(self);
}
} // namespace src_u13

// --- Merged from wc3_alternate_activities_large.cpp ---
namespace src_u14 {
// Source Engine game/shared: TranslateWeaponActivity implementation.

extern "C" bool UsesAlternateActivities_14101AB30(void* weapon);

// @decomp va=0x14101aba0 symbol=TranslateWeaponActivity_14101ABA0 status=cleaned name=TranslateWeaponActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TranslateWeaponActivity_14101ABA0(void* weapon, int activity)
{
    if (UsesAlternateActivities_14101AB30(weapon))
    {
        switch (activity)
        {
        case 449: return 579;
        case 451: return 580;
        case 453: return 581;
        case 455: return 582;
        case 456: return 583;
        case 457: return 584;
        case 458: return 585;
        case 460: return 586;
        case 461: return 587;
        case 462: return 588;
        case 463: return 589;
        case 464: return 590;
        case 465: return 591;
        case 466: return 592;
        case 467: return 593;
        case 468: return 594;
        case 469: return 595;
        case 470: return 596;
        case 471: return 597;
        case 472:
        case 473:
        case 474:
        case 475:
        case 476: return 598;
        case 478: return 599;
        case 484: return 600;
        case 485: return 601;
        case 486: return 602;
        case 487: return 603;
        case 488: return 604;
        case 489: return 605;
        case 490: return 606;
        case 491: return 607;
        case 499: return 608;
        case 500: return 609;
        case 501: return 610;
        case 502: return 611;
        case 503: return 612;
        case 504: return 613;
        case 505: return 614;
        case 506: return 615;
        case 507: return 616;
        case 508: return 617;
        case 509: return 618;
        case 510: return 619;
        case 511: return 620;
        case 512: return 621;
        case 513: return 622;
        case 514: return 623;
        case 515: return 624;
        case 516: return 625;
        case 517: return 626;
        case 518: return 627;
        case 519: return 628;
        case 520: return 629;
        case 521: return 630;
        case 522: return 631;
        case 523: return 632;
        case 524: return 633;
        case 525: return 634;
        case 537: return 635;
        case 538: return 636;
        case 539: return 637;
        case 540: return 638;
        case 542: return 639;
        case 543: return 640;
        case 544: return 641;
        case 545: return 642;
        case 546: return 643;
        case 549: return 644;
        case 550: return 645;
        case 551: return 646;
        case 552: return 647;
        case 566: return 648;
        }
    }
    return activity;
}
} // namespace src_u14

// --- Merged from wc3_ammo_reserve_large.cpp ---
namespace src_u15 {
// Source Engine game/shared: Weapon_AddReserve implementation.

namespace WeaponAmmo
{
struct Globals
{
    u8 pad[0x78];
    short* flags;
};
extern Globals* g_Globals_14D4EC368;

struct Weapon
{
    u8 pad[0x58];
    short index;
    u8 pad2[0x1224 - 0x5a];
    u32 clip;
    u32 ammo;
    u8 pad3[0x1acc - 0x122c];
    int capacity;
    u8 pad4[8];
    int limit;
};
}
using namespace WeaponAmmo;

// @decomp va=0x14101dbc0 symbol=Weapon_AddReserve_14101DBC0 status=cleaned name=Weapon_AddReserve subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 Weapon_AddReserve_14101DBC0(Weapon* weapon, void*, u32 count)
{
    u32 current = weapon->ammo;
    int rawCapacity = weapon->capacity;
    u32 capacity = 0;
    if (rawCapacity > 0)
        capacity = rawCapacity;
    u32 available = current > capacity ? 0 : capacity - current;
    u32 added = count < available ? count : available;
    short index = weapon->index;
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
    weapon->ammo += added;
    return added;
}
} // namespace src_u15

// --- Merged from wc3_clear_settings_large.cpp ---
namespace src_u16 {
// Source Engine game/shared: ClearWeaponSettings implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* pad[2];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Entry
{
    byte pad[0x1e08];
    void* settings;
};

struct SettingsList
{
    Entry* data;
    byte pad[16];
    int count;
};
extern "C" Allocator g_Allocator_141F105C0;
extern "C" void DestroySettings_140473210(void*);
}

// @decomp va=0x140fe3dc0 symbol=ClearWeaponSettings_140FE3DC0 status=cleaned name=ClearWeaponSettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearWeaponSettings_140FE3DC0(SettingsList* list)
{
    for (int i = list->count - 1; i >= 0; --i)
    {
        Entry& entry = list->data[i];
        void* settings = entry.settings;
        if (settings)
        {
            DestroySettings_140473210(settings);
            g_Allocator_141F105C0.methods->Free(&g_Allocator_141F105C0, settings);
            entry.settings = nullptr;
        }
    }
    list->count = 0;
}
} // namespace src_u16

// --- Merged from wc3_custom_activity_large.cpp ---
namespace src_u17 {
// Source Engine game/shared: StartCustomActivityByName implementation.

extern "C" void Error_1408DDB70(const char*, ...);
namespace
{
struct Activity
{
    int id;
    int flags;
};
}

extern "C" byte g_ActivityTable_1657895E0[];
extern "C" Activity* g_Activities_1657892E8;
extern "C" int LookupActivity_140C95E10(void*, const char*);
extern "C" bool StartActivity_141000480(void*, int, byte);

// @decomp va=0x141000a10 symbol=StartCustomActivityByName_141000A10 status=cleaned name=StartCustomActivityByName subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool StartCustomActivityByName_141000A10(void* self, const char* name, int flags)
{
    int index = LookupActivity_140C95E10(g_ActivityTable_1657895E0, name);
    Activity* activity = index < 0 ? nullptr : &g_Activities_1657892E8[index];
    if (!activity || activity->id == -1)
    {
        Error_1408DDB70("Invalid activity: %s\n", name);
        return false;
    }
    if ((flags & 0x3f) != flags)
    {
        Error_1408DDB70("Invalid weapon custom activity flags %d. Only accepts WCAF_% values.", flags);
        return false;
    }
    return StartActivity_141000480(self, activity->id, byte(flags));
}
} // namespace src_u17

// --- Merged from wc3_fire_shots_large.cpp ---
namespace src_u18 {
// Source Engine game/shared: FireWeaponShots implementation.

struct Vector { float x, y, z; };
extern "C" void GenerateDirections_141014F20(byte*, const Vector*, const Vector*, float, Vector*);
extern "C" void EmitFire_141010FC0(byte*, float, float, bool);
extern "C" void* GetOwner_140B618B0(byte*);
extern "C" void FireBullet_141014A00(byte*, const Vector*, const Vector*, float, bool, int, int, bool, int, bool, int);
extern "C" void LaunchProjectile_141011E30(byte*, const Vector*, const Vector*, int, int, bool, bool, bool, bool, bool, bool, bool);

// @decomp va=0x141015250 symbol=FireWeaponShots_141015250 status=cleaned name=FireWeaponShots subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FireWeaponShots_141015250(byte* weapon, const Vector* origin, const Vector* aim,
                                                        float scale, float spread, int damage, bool predicted)
{
    Vector directions[12];
    GenerateDirections_141014F20(weapon, origin, aim, spread, directions);
    EmitFire_141010FC0(weapon, weapon[0x1960] ? 300.f : 5000.f, 0.2f, true);
    for (int i = 0; i < *reinterpret_cast<int*>(weapon + 0x1ab0); ++i)
    {
        const Vector* dir = &directions[i];
        int type = *reinterpret_cast<int*>(weapon + 0x2770);
        if (type == 0)
        {
            FireBullet_141014A00(weapon, origin, dir, scale, true, damage, damage,
                                 GetOwner_140B618B0(weapon) != nullptr, 0, predicted, 0);
        }
        else if (type == 1)
        {
            LaunchProjectile_141011E30(weapon, origin, dir, 1, damage, false, predicted,
                                       false, false, false, false, false);
        }
    }
}
} // namespace src_u18

// --- Merged from wc3_format_field_large.cpp ---
namespace src_u19 {
// Source Engine game/shared: FormatWeaponField implementation.

extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);

// @decomp va=0x140fb40f0 symbol=FormatWeaponField_140FB40F0 status=cleaned name=FormatWeaponField subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FormatWeaponField_140FB40F0(const byte* data, void*, void*, void*, u16 type, unsigned offset)
{
    if (!data)
        return;
    char text[256];
    switch (type)
    {
    case 0:
        Format_14047CBE0(text, sizeof(text), "%s", data[offset] ? "true" : "false");
        break;
    case 1:
        Format_14047CBE0(text, sizeof(text), "%i", *reinterpret_cast<const int*>(data + offset));
        break;
    case 2:
        Format_14047CBE0(text, sizeof(text), "%g", *reinterpret_cast<const float*>(data + offset));
        break;
    case 3:
    {
        const float* p = reinterpret_cast<const float*>(data + offset);
        Format_14047CBE0(text, sizeof(text), "%g %g", p[0], p[1]);
        break;
    }
    case 4:
    {
        const float* p = reinterpret_cast<const float*>(data + offset);
        Format_14047CBE0(text, sizeof(text), "%g %g %g", p[0], p[1], p[2]);
        break;
    }
    case 5:
    case 6:
    case 7:
        Format_14047CBE0(text, sizeof(text), "\"%s\"", *reinterpret_cast<const char* const*>(data + offset));
        break;
    case 8:
    case 9:
        return;
    }
}
} // namespace src_u19

// --- Merged from wc3_init_physics_large.cpp ---
namespace src_u20 {
// Source Engine game/shared: CWeaponX::WeaponInitPhysics implementation.

struct PhysicsObject
{
    struct Methods
    {
        void* pad[0xb8 / 8];
        void (*Wake)(PhysicsObject*);
    }* methods;
};

extern "C" void DestroyPhysics_140B5D750(byte*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" const void* GetAngles_140B38640(byte*);
extern "C" const void* GetOrigin_140B38600(byte*);
extern "C" PhysicsObject* CreatePhysics_140BD60B0(byte*, int, const void*, const void*, void*);
extern "C" void SetPhysics_140B5D5E0(byte*, PhysicsObject*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);

static FORCEINLINE PhysicsObject* CreateObject(byte* weapon, int flags)
{
    if (*reinterpret_cast<short*>(weapon + 0x58) == -1 || (weapon[0x230] & 1))
        return nullptr;
    using Prepare = void (*)(byte*);
    (*reinterpret_cast<Prepare**>(weapon))[0x570 / 8](weapon);
    int oldSolid = weapon[0x354];
    int oldFlags = *reinterpret_cast<int*>(weapon + 0x350);
    SetSolid_140B72690(weapon + 0x328, 3);
    SetFlags_140B72A90(weapon + 0x328, flags);
    int model = *reinterpret_cast<short*>(weapon + 0xde);
    PhysicsObject* object = CreatePhysics_140BD60B0(weapon, model, GetOrigin_140B38600(weapon), GetAngles_140B38640(weapon), nullptr);
    if (object)
    {
        SetPhysics_140B5D5E0(weapon, object);
        SetMoveType_140CFA4A0(weapon, 7, 0);
        object->methods->Wake(object);
    }
    else
    {
        SetSolid_140B72690(weapon + 0x328, oldSolid);
        SetFlags_140B72A90(weapon + 0x328, oldFlags);
    }
    return object;
}

// @decomp va=0x140ffdd90 symbol=WeaponInitPhysics_140FFDD90 status=cleaned name=CWeaponX::WeaponInitPhysics subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponInitPhysics_140FFDD90(byte* weapon)
{
    DestroyPhysics_140B5D750(weapon);
    int flags = *reinterpret_cast<int*>(weapon + 0x350);
    return CreateObject(weapon, flags | 8) != nullptr;
}
} // namespace src_u20

// --- Merged from wc3_list_insert_large.cpp ---
namespace src_u21 {
// Source Engine game/shared: AddWeaponToList implementation.

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct List
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

extern "C" List g_List_1427D48D8;
extern "C" List g_List_1427D4908;
extern "C" u16 Allocate_141029210(List*);
extern "C" void Unlink_1402ACA30(List*, u16);

static FORCEINLINE void AddToHead(List& list, byte* value)
{
    u16 index = Allocate_141029210(&list);
    if (index == 0xffff)
        return;
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (linked)
        Unlink_1402ACA30(&list, index);

    Node& node = list.nodes[index];
    node.prev = 0xffff;
    node.next = list.head;
    list.head = index;
    if (node.next == 0xffff)
        list.tail = index;
    else
        list.nodes[node.next].prev = index;
    ++list.count;
    list.nodes[index].object = value;
}
}

// @decomp va=0x140feb250 symbol=AddWeaponToList_140FEB250 status=cleaned name=AddWeaponToList subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AddWeaponToList_140FEB250(void*, byte* value, bool primary)
{
    if (primary)
        AddToHead(g_List_1427D48D8, value);
    else
        AddToHead(g_List_1427D4908, value);
}
} // namespace src_u21

// --- Merged from wc3_missile_airburst_large.cpp ---
namespace src_u22 {
// Source Engine game/shared: MissileAirBurst implementation.

namespace
{
struct Vector { float x, y, z; };

struct alignas(16) EffectData
{
    Vector origin;
    float pad;
    __m128 start;
    float flags;
    Vector direction;
    int material;
    u32 handle;
    int index;
    float scale;
    u64 value;
    u64 color;
    byte attachment;
    int params[2];
    int count;
    u64 extra;
    int effect;
    byte enabled;
    int source;
    byte reserved[12];
    byte custom;
};
extern "C" void DispatchTempEffect_140E1EEB0(const char*, const EffectData*, u64);
}

// @decomp va=0x141017b90 symbol=MissileAirBurst_141017B90 status=cleaned name=MissileAirBurst subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileAirBurst_141017B90(const byte* entity, const Vector& origin, const Vector& direction, int effect, u64 mask)
{
    EffectData data;
    data.scale = 1.f;
    data.start = _mm_setzero_ps();
    data.origin.x = origin.x;
    data.origin.y = origin.y;
    data.origin.z = origin.z;
    data.direction.x = direction.x;
    data.direction.y = direction.y;
    data.direction.z = direction.z;
    data.pad = 0.f;
    data.flags = 0.f;
    data.material = 0;
    data.index = -1;
    data.color = 0;
    data.attachment = 0;
    data.value = 0;
    data.params[0] = data.params[1] = 0;
    data.extra = 0;
    data.enabled = false;
    data.custom = false;
    data.count = 1;
    data.source = -1;
    data.effect = effect;
    data.handle = entity ? *reinterpret_cast<const u32*>(entity + 8) : ~0u;
    DispatchTempEffect_140E1EEB0("MissileAirBurst", &data, mask);
}
} // namespace src_u22

// --- Merged from wc3_missile_think_large.cpp ---
namespace src_u23 {
// Source Engine game/shared: MissileThink implementation.

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        void* unused;
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;

struct Vector { float x, y, z; };
using ChangedFn = void (*)(byte*, void*);
extern "C" float* g_Globals_14D4EC368;
extern "C" void Finish_140FC8890(byte*, void*);
extern "C" __declspec(noalias) void SetAngles_140D02300(byte*, const Vector&);
extern "C" __declspec(noalias) void AngleVectors_14042C150(const Vector&, Vector*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

// @decomp va=0x140fc8720 symbol=MissileThink_140FC8720 status=cleaned name=MissileThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileThink_140FC8720(byte* self)
{
    float time = g_Globals_14D4EC368[4];
    if (time > *reinterpret_cast<float*>(self + 0x24a0))
        return Finish_140FC8890(self, nullptr);
    if (time > *reinterpret_cast<float*>(self + 0x24a4) && self[0x499] != 1)
    {
        (*reinterpret_cast<ChangedFn**>(self))[0x7e8 / 8](self, self + 0x499);
        self[0x499] = 1;
    }

    Vector& current = *reinterpret_cast<Vector*>(self + 0x560);
    Vector angles = current;
    auto& rng = g_Random_14241D000;
    angles.y += rng.methods->RandomFloat(&rng, -20.f, 20.f);
    angles.x += rng.methods->RandomFloat(&rng, -1.f, 8.f);
    SetAngles_140D02300(self, angles);
    Vector forward;
    AngleVectors_14042C150(current, &forward);
    Vector velocity = { forward.x * 1000.f, forward.y * 1000.f, forward.z * 1000.f };
    SetVelocity_140D01D90(self, velocity);
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368[4] + 0.05f, nullptr);
}
} // namespace src_u23
