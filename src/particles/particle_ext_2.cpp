// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from pt1_shutdown_manager_large.cpp ---
namespace src_u0 {
// Source Engine particles: ShutdownParticleManager implementation.

namespace
{
struct ParticleDefinition;
struct ParticleDict
{
    byte reserved00[0x88];
    ParticleDefinition** pending;
    s64 capacity;
    s64 growSize;
    int count;
};
struct ParticleManager
{
    byte reserved00[0x100];
    ParticleDict* definitions;
    byte reserved108[0x190];
    bool releaseRenderBuffers;
};

struct Allocator;
struct AllocatorMethods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator
{
    AllocatorMethods* methods;
};

struct MaterialSystem;
struct MaterialMethods
{
    void* reserved[0x590 / sizeof(void*)];
    void (*releaseBuffer)(MaterialSystem*, int);
};
struct MaterialSystem
{
    MaterialMethods* methods;
};

struct CommandBuffer
{
    byte reserved[8];
    byte* memory;
    u32 used;
};
struct DeferredRelease
{
    void (*release)(void*);
    void* resource;
};
extern "C" ParticleManager g_StaticParticleManager_165788C30;
extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" MaterialSystem* g_Materials_14D40B320;
extern "C" void* g_ParticleManager_14D4E6D50;
extern "C" int g_ParticleIndexBuffers_1694B4510[10];
extern "C" int g_ParticleIndexBuffersEnd_1694B4538[];
extern "C" int g_ParticleVertexBuffers_1694B4540[12];
extern "C" void (*g_TaskSubmit_14C1DF328)(u32);
extern "C" void (*g_TaskFlush_14C1DF330)();
extern "C" CommandBuffer* (*g_TaskAlloc_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
extern "C" void IssueQueuedCall_1402A0370(CommandBuffer*);
extern "C" void ReleaseResource_140AA8370(void*);
extern "C" void ResetParticleManager_140B1B520(ParticleManager*);
extern "C" void DestroyParticleDefinition_140B0C730(ParticleDefinition*);
extern "C" void DestroyParticleDict_1402B00D0(ParticleDict*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" Allocator* CreateGlobalMemAlloc();

FORCEINLINE void PurgePending(ParticleDict* definitions)
{
    if (definitions->growSize >= 0)
    {
        auto items = definitions->pending;
        if (items)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                items = definitions->pending;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->free(allocator, items);
            definitions->pending = nullptr;
        }
        definitions->capacity = 0;
    }
}

FORCEINLINE void ReleaseBuffer(int handle)
{
    MaterialSystem* materials = g_Materials_14D40B320;
    materials->methods->releaseBuffer(materials, handle);
}
}

// @decomp va=0x140b1a260 symbol=ShutdownParticleManager_140B1A260 status=cleaned name=ShutdownParticleManager subsys=particles
extern "C" DECOMP_NOINLINE void ShutdownParticleManager_140B1A260()
{
    g_ParticleManager_14D4E6D68 = nullptr;
    ResetParticleManager_140B1B520(&g_StaticParticleManager_165788C30);
    ParticleDict* definitions = g_StaticParticleManager_165788C30.definitions;
    if (definitions)
    {
        const s64 count = definitions->count;
        if (count > 0)
        {
            s64 index = 0;
            do
            {
                ParticleDefinition* entry = definitions->pending[index];
                if (entry)
                {
                    DestroyParticleDefinition_140B0C730(entry);
                    Delete_14117FCF0(entry, 0x3e0);
                }
            } while (++index < count);
        }
        definitions->count = 0;
        PurgePending(definitions);
        PurgePending(definitions);
        DestroyParticleDict_1402B00D0(definitions);
        Delete_14117FCF0(definitions, 0xa8);
        g_StaticParticleManager_165788C30.definitions = nullptr;
    }

    if (!g_StaticParticleManager_165788C30.releaseRenderBuffers)
        return;

    void* resource = g_ParticleManager_14D4E6D50;
    if (resource)
    {
        CommandBuffer* buffer = g_TaskAlloc_14C1DF318(IssueQueuedCall_1402A0370, sizeof(DeferredRelease), 7);
        auto* command = reinterpret_cast<DeferredRelease*>(buffer->memory + buffer->used);
        command->release = ReleaseResource_140AA8370;
        command->resource = resource;
        g_TaskSubmit_14C1DF328(sizeof(DeferredRelease));
        g_TaskFlush_14C1DF330();
        g_ParticleManager_14D4E6D50 = nullptr;
    }

    int* indices = g_ParticleIndexBuffers_1694B4510;
    const size_t indexCount = indices > g_ParticleIndexBuffersEnd_1694B4538 ? 0 : 10;
    size_t index = 0;
    do
    {
        ReleaseBuffer(*indices);
        *indices++ = -1;
    } while (++index != indexCount);

    int* buffers = g_ParticleVertexBuffers_1694B4540 + 1;
    size_t pairs = 6;
    do
    {
        ReleaseBuffer(buffers[-1]);
        buffers[-1] = -1;
        ReleaseBuffer(buffers[0]);
        buffers[0] = -1;
        buffers += 2;
    } while (--pairs);
}
} // namespace src_u0

// --- Merged from pt1_start_collection_large.cpp ---
namespace src_u1 {
// Source Engine particles: StartParticleCollection implementation.

namespace
{
struct ParticleCollection;
struct ParticleOperator
{
    struct Methods
    {
        void* reserved[26];
        void (*Start)(ParticleOperator*, ParticleCollection*, byte*, bool);
    }* methods;
};

struct ChildDefinition
{
    byte reserved[0x1c];
    bool delayed;
    byte reserved1D[3];
};

struct ParticleDefinition
{
    byte reserved[0x1a0];
    float startDelay;
    byte reserved1A4[0xc4];
    ParticleOperator** operators;
    byte reserved270[0x10];
    int operatorCount;
    byte reserved284[0x44];
    ChildDefinition* children;
    byte reserved2D0[0x98];
    s64* offsets;
};

struct ParticleCollection
{
    byte reserved[0x70];
    float nextStart, lastStart;
    byte reserved78[0x20];
    ParticleDefinition* definition;
    byte reservedA0[0xa];
    bool stopped;
    byte reservedAB[0xb5];
    byte* operatorData;
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[8];
    u16 commandIndex;
};

struct CommandQueue
{
    u64 reserved;
    volatile s64 cursor;
    u32* commands;
};

struct CommandSystem
{
    byte reserved[0x90];
    CommandQueue* queues;
};
struct ParticleClock
{
    byte reserved[0x250];
    float time;
};

extern "C" CommandSystem* g_ParticleCommands_14D4E6D50;
extern "C" const ParticleClock* g_ParticleClock_14D4E6D68;
extern "C" byte* ReserveWrappedCommand_140AA87E0(CommandQueue*, u32**, u32);
}

// @decomp va=0x140b19080 symbol=StartParticleCollection_140B19080 status=cleaned name=StartParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE void StartParticleCollection_140B19080(ParticleCollection* collection, bool immediately)
{
    if (!collection->definition)
        return;

    collection->stopped = false;
    for (int i = 0; i < collection->definition->operatorCount; ++i)
    {
        auto* definition = collection->definition;
        auto* op = definition->operators[i];
        op->methods->Start(op, collection, collection->operatorData + definition->offsets[i], immediately);
    }

    size_t i = 0;
    for (auto* child = collection->firstChild; child; child = child->nextSibling, ++i)
    {
        if (!collection->definition->children[i].delayed)
            StartParticleCollection_140B19080(child, immediately);
    }

    const u16 commandIndex = collection->commandIndex;
    if (commandIndex != 0xffff)
    {
        auto* queue = &g_ParticleCommands_14D4E6D50->queues[commandIndex];
        const u32 oldCursor = static_cast<u32>(_InterlockedExchangeAdd64(&queue->cursor, 2));
        const u32 begin = oldCursor & 0x1ff;
        const u32 end = (oldCursor + 2) & 0x1ff;
        u32* payload;
        if (end > 0 && end < begin)
        {
            queue->commands[begin] = 0x10001;
            u32* wrapped;
            ReserveWrappedCommand_140AA87E0(queue, &wrapped, 0);
            payload = wrapped;
        }
        else
        {
            queue->commands[begin] = 0x10100;
            payload = static_cast<volatile CommandQueue*>(queue)->commands + begin + 1;
        }
        payload[-1] |= 7;
    }

    const float now = g_ParticleClock_14D4E6D68->time;
    const float start = now + collection->definition->startDelay;
    collection->lastStart = now;
    collection->nextStart = start;
}
} // namespace src_u1

// --- Merged from pt1_stop_duration.cpp ---
namespace src_u2 {
// Source Engine particles: C_OP_StopAfterCPDuration::vfunc_14 (StopAfterCPDuration) implementation.

namespace
{
struct StopDurationOperator
{
    byte reserved[0x70];
    float duration;
    int controlPoint, component;
    bool destroyParticles, stopChildren;
};

struct ParticleControlPoints
{
    byte reserved[0x50];
    float time;
    byte reserved54[0x56];
    bool stopped;
    byte reservedAB[0xa1];
    int count;
    float (*points)[28];
};

extern "C" void StopParticleEmission_140B18DF0(ParticleControlPoints*, bool, bool, bool, bool);
}

// @decomp va=0x140add6a0 symbol=StopAfterCPDuration_140ADD6A0 status=cleaned name=C_OP_StopAfterCPDuration::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void StopAfterCPDuration_140ADD6A0(const StopDurationOperator* op, ParticleControlPoints* particles)
{
    if (particles->stopped)
        return;

    float duration = op->duration;
    int index = op->controlPoint;
    if (index > -1)
    {
        int last = particles->count - 1;
        index = index >= last ? last : index;
        index = index < 0 ? 0 : index;
        duration *= particles->points[index][op->component];
    }
    if (_mm_comigt_ss(_mm_set_ss(particles->time), _mm_set_ss(duration)))
        StopParticleEmission_140B18DF0(particles, false, op->destroyParticles, true, op->stopChildren);
}
} // namespace src_u2

// --- Merged from pt1_unload_definitions.cpp ---
namespace src_u3 {
// Source Engine particles: UnloadParticleDefinitions implementation.

namespace
{
struct ParticleDefinition;
struct ParticleDict
{
    ParticleDefinition** items;
    byte reserved08[0x3a];
    u16 symbolCount;
    byte reserved44[0x3c];
    volatile long lock;
    u32 writerThread;
    ParticleDefinition** pendingItems;
    byte reserved90[0x10];
    int pendingCount;
};
struct ParticleManager
{
    byte reserved[0x100];
    ParticleDict* definitions;
    byte reserved108[0x168];
    int activeCount;
    byte reserved274[0x1c];
    int pendingCount;
};
extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" void sub_1404631f0(volatile long*);
extern "C" bool ParticleDict_IsValid_140b1c830(ParticleDict*, u16);
extern "C" void UnloadParticleDefinition_140B11150(ParticleDefinition*);
extern "C" void ResetParticleManager_140B1B520(ParticleManager*);

FORCEINLINE void LockForRead(volatile long* state)
{
    long current;
    if (!(*state & 0x10000) && ((current = *state & 0xffff), _InterlockedCompareExchange(state, current + 1, current) == current))
        return;
    sub_1404631f0(state);
}
FORCEINLINE ParticleDefinition* LookupParticle(ParticleDict* table, u16 index)
{
    if (!ParticleDict_IsValid_140b1c830(table, index))
        return nullptr;

    LockForRead(&table->lock);
    ParticleDefinition* particle = table->items[index];
    _InterlockedDecrement(&table->lock);
    return particle;
}

}

// @decomp va=0x140b1a8c0 symbol=UnloadParticleDefinitions_140B1A8C0 status=cleaned name=UnloadParticleDefinitions subsys=particles
extern "C" DECOMP_NOINLINE void UnloadParticleDefinitions_140B1A8C0()
{
    ParticleManager* manager = g_ParticleManager_14D4E6D68;
    manager->activeCount = 0;
    manager->pendingCount = 0;
    _ReadWriteBarrier();
    ParticleDict* definitions = manager->definitions;
    if (definitions)
    {
        const s64 pendingCount = definitions->pendingCount;
        if (pendingCount > 0)
        {
            s64 index = 0;
            do
            {
                UnloadParticleDefinition_140B11150(manager->definitions->pendingItems[index]);
            } while (++index < pendingCount);
        }

        definitions = manager->definitions;
        LockForRead(&definitions->lock);
        const u16 symbolCount = definitions->symbolCount;
        _InterlockedDecrement(&definitions->lock);
        const int count = symbolCount;
        for (int index = 0; index < count; ++index)
        {
            ParticleDict* table = manager->definitions;
            UnloadParticleDefinition_140B11150(LookupParticle(table, u16(index)));
        }
    }
    ResetParticleManager_140B1B520(manager);
}
} // namespace src_u3

// --- Merged from pt1_upload_vertices_large.cpp ---
namespace src_u4 {
// Source Engine particles: UploadParticleVertices and UploadParticleIndices implementations.

namespace
{
struct GroupData
{
    byte* vertices;
    int count;
    u32 firstVertex;
};
struct RenderEntry
{
    void* collection;
    GroupData* data;
    u16 renderer, group;
    u32 flags;
};
struct BuildState
{
    void* format;
    u32 stride;
    byte reservedC[8];
    u32 vertexCount;
    int handle;
    byte reserved1C[4];
    RenderEntry* entries;
    bool uploaded;
    byte reserved29[7];
    GroupData* waiting;
};
struct RenderContext
{
    struct Methods
    {
        void* reserved0;
        void (*Release)(RenderContext*);
        void* reserved10[81];
        byte* (*BeginVertices)(RenderContext*, u32, BuildState*, u32);
        void* reserved2A0;
        void (*FinishVertices)(RenderContext*, u32);
    }* methods;
};
struct ScopedContext
{
    RenderContext* value;
    ~ScopedContext()
    {
        if (value)
            value->methods->Release(value);
    }
    RenderContext* operator->() const { return value; }
};

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[126];
        RenderContext* (*GetContext)(MaterialSystem*);
    }* methods;
};

using WaitPredicate = bool (*)();
extern "C" bool ParticleRender_IsValidState();
extern "C" bool Help_14045BAC0(WaitPredicate, void*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(WaitPredicate, void*, u64, u64, void*, bool);
extern "C" void* memmove_14119e100(void*, const void*, size_t);
extern "C" MaterialSystem* g_Materials_14D40B320;
extern "C" BuildState g_ParticleBuildState_1694B44D8;
extern "C" int g_ParticleIndexBuffers_1694B4510[10];
extern "C" byte* (*g_LockParticleIndexBuffer_14C119AA0)(int);
extern "C" void (*g_UnlockParticleIndexBuffer_14C119AA8)(int);

FORCEINLINE u32 ComputeVertexOffsets(RenderEntry* entries, const RenderEntry* end)
{
    u32 vertexCount = 0;
    for (auto* entry = entries; entry != end; ++entry)
    {
        auto* data = entry->data;
        int size = data->count;
        if (size == -2)
        {
            g_ParticleBuildState_1694B44D8.waiting = data;
            _ReadWriteBarrier();
            if (!Help_14045BAC0(ParticleRender_IsValidState, nullptr, ~0ull, 0))
                HelpOrSleep_14045A1D0(ParticleRender_IsValidState, nullptr, ~0ull, 0, nullptr, true);
            data = entry->data;
            size = data->count;
        }
        data->firstVertex = vertexCount;
        vertexCount += size;
    }
    g_ParticleBuildState_1694B44D8.vertexCount = vertexCount;
    return vertexCount;
}

FORCEINLINE void CopyGroups(byte* vertices, u32 stride, RenderEntry* entries, const RenderEntry* end)
{
    u32 position = 0;
    for (; entries != end; ++entries)
    {
        const GroupData* data = entries->data;
        int size = data->count;
        memmove_14119e100(vertices + position * stride, data->vertices, u32(size) * stride);
        position += size;
    }
}
}

// @decomp va=0x140af4650 symbol=UploadParticleVertices_140AF4650 status=cleaned name=UploadParticleVertices subsys=particles
extern "C" DECOMP_NOINLINE void UploadParticleVertices_140AF4650(void* format, u32 stride,
    RenderEntry* entries, u32 count, u32 flags)
{
    g_ParticleBuildState_1694B44D8.uploaded = false;
    ScopedContext context{g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320)};
    g_ParticleBuildState_1694B44D8.entries = entries;
    g_ParticleBuildState_1694B44D8.format = format;
    auto* end = entries + count;
    g_ParticleBuildState_1694B44D8.stride = stride;
    g_ParticleBuildState_1694B44D8.handle = -1;

    const u32 vertexCount = ComputeVertexOffsets(entries, end);

    if (vertexCount)
    {
        auto* vertices = context->methods->BeginVertices(context.value, vertexCount, &g_ParticleBuildState_1694B44D8, flags);
        if (vertices)
        {
            CopyGroups(vertices, stride, entries, end);
            context->methods->FinishVertices(context.value, g_ParticleBuildState_1694B44D8.vertexCount);
            g_ParticleBuildState_1694B44D8.uploaded = true;
        }
    }
}


// @decomp va=0x140af47e0 symbol=UploadParticleIndices_140AF47E0 status=cleaned name=UploadParticleIndices subsys=particles
extern "C" DECOMP_NOINLINE void UploadParticleIndices_140AF47E0(u32 stride, RenderEntry* entries, u32 count)
{
    auto& state = g_ParticleBuildState_1694B44D8;
    state.uploaded = false;
    ScopedContext context{g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320)};
    state.entries = entries;
    state.format = nullptr;
    auto* end = entries + count;
    state.stride = 0;

    const u32 vertexCount = ComputeVertexOffsets(entries, end);

    if (!vertexCount)
        return;
    if (vertexCount > 2048)
    {
        state.handle = -1;
        return;
    }

    unsigned long highest;
    const int exponent = _BitScanReverse(&highest, vertexCount - 1) ? highest + 1 : 0;
    int slot = exponent - 2;
    slot = slot > 0 ? slot : 0;
    const int handle = g_ParticleIndexBuffers_1694B4510[u32(slot)];
    state.handle = handle;
    if (handle == -1)
        return;
    byte* vertices = g_LockParticleIndexBuffer_14C119AA0(handle);
    if (!vertices)
        return;

    CopyGroups(vertices, stride, entries, end);
    g_UnlockParticleIndexBuffer_14C119AA8(state.handle);
    state.uploaded = true;
}
} // namespace src_u4

// --- Merged from pt2_active_objects_large.cpp ---
namespace src_u5 {
// Source Engine particles: AddActiveObjects implementation.

namespace
{
struct Object
{
    byte reserved[0x14];
    int index;
};

struct ActiveObjects
{
    byte reserved[0x3e818];
    int count;
    u16 freeIndex;
    u16 nextFree[1024];
    uintptr_t objects[1024];
    byte queue[1];
};

extern "C" ActiveObjects* g_ActiveObjects_14172BFB0;
extern "C" void QueueObjects_140F6B510(void*, Object* const*, int);
}

// @decomp va=0x140f6ae80 symbol=AddActiveObjects_140F6AE80 status=cleaned name=AddActiveObjects subsys=particles
extern "C" DECOMP_NOINLINE void AddActiveObjects_140F6AE80(void*, Object* const* objects, int count)
{
    ActiveObjects* active = g_ActiveObjects_14172BFB0;
    const int available = 1024 - active->count;
    if (count > available)
        count = available;
    const ptrdiff_t limit = count;
    if (count > 0)
    {
        ptrdiff_t i = 0;
        do
        {
            Object* object = objects[i++];
            unsigned index = active->freeIndex;
            unsigned next = active->nextFree[index];
            ++active->count;
            active->freeIndex = u16(next);
            active->nextFree[index] = 0xfffe;
            object->index = index;
            active->objects[index] = reinterpret_cast<uintptr_t>(object) | 1;
        }
        while (i < limit);
    }
    QueueObjects_140F6B510(active->queue, objects, count);
}
} // namespace src_u5

// --- Merged from pt2_collision_shapes_large.cpp ---
namespace src_u6 {
// Source Engine particles: BuildCapsule and BuildCylinder implementations.

namespace
{
struct Vector
{
    float x, y, z;
};

struct AxisShape
{
    Vector start;
    float radius;
    Vector displacement;
    float halfLength;
    Vector axis;
    float radiusSquared;
    Vector tangent;
    Vector bitangent;
};

template<int Axis, int Bitangent>
FORCEINLINE void BuildShape(AxisShape* shape, const Vector* origin, const float (*basis)[4], float length, float radius)
{
    const float halfLength = length * 0.5f;
    shape->start.x = origin->x - halfLength * basis[0][Axis];
    shape->start.y = origin->y - halfLength * basis[1][Axis];
    shape->start.z = origin->z - halfLength * basis[2][Axis];
    shape->radius = radius;
    shape->radiusSquared = radius * radius;
    shape->tangent.x = basis[0][0];
    if (Axis == 2)
        shape->bitangent.x = basis[0][Bitangent];
    const float x = basis[0][Axis];
    shape->axis.x = x;
    if (Axis == 1)
        shape->bitangent.x = basis[0][Bitangent];
    shape->tangent.y = basis[1][0];
    if (Axis == 2)
        shape->bitangent.y = basis[1][Bitangent];
    const float y = basis[1][Axis];
    shape->axis.y = y;
    if (Axis == 1)
        shape->bitangent.y = basis[1][Bitangent];
    shape->tangent.z = basis[2][0];
    if (Axis == 2)
        shape->bitangent.z = basis[2][Bitangent];
    const float z = basis[2][Axis];
    shape->axis.z = z;
    if (Axis == 1)
        shape->bitangent.z = basis[2][Bitangent];
    shape->displacement.z = z * length;
    shape->displacement.x = x * length;
    shape->displacement.y = y * length;
    shape->halfLength = halfLength;
}
}

// @decomp va=0x140f58710 symbol=BuildCapsule_140F58710 status=cleaned name=BuildCapsule subsys=particles
extern "C" DECOMP_NOINLINE void BuildCapsule_140F58710(AxisShape* shape, const Vector* origin, const float (*basis)[4], float length, float radius)
{
    BuildShape<2, 1>(shape, origin, basis, length, radius);
}

// @decomp va=0x140f58b30 symbol=BuildCylinder_140F58B30 status=cleaned name=BuildCylinder subsys=particles
extern "C" DECOMP_NOINLINE void BuildCylinder_140F58B30(AxisShape* shape, const Vector* origin, const float (*basis)[4], float length, float radius)
{
    BuildShape<1, 2>(shape, origin, basis, length, radius);
}
} // namespace src_u6

// --- Merged from pt2_collision_unlink_large.cpp ---
namespace src_u7 {
// Source Engine particles: UnlinkNode implementation.

namespace
{
struct Link
{
    byte reserved[0xa0];
    Link* next;
    Link* previous;
    short listIndex;
};

struct LinkList
{
    byte reserved[0x20];
    Link* head;
};

extern "C" LinkList* g_Lists_169587418;
}

// @decomp va=0x140f6a260 symbol=UnlinkNode_140F6A260 status=cleaned name=UnlinkNode subsys=particles
extern "C" DECOMP_NOINLINE void UnlinkNode_140F6A260(Link* node)
{
    if (node->next)
        node->next->previous = node->previous;
    if (node->previous)
        node->previous->next = node->next;
    else if (node->listIndex >= 0)
    {
        LinkList& list = g_Lists_169587418[node->listIndex];
        if (list.head == node)
            list.head = node->next;
    }
    node->previous = nullptr;
    node->next = nullptr;
    node->listIndex = -1;
}
} // namespace src_u7

// --- Merged from pt2_damage_force_large.cpp ---
namespace src_u8 {
// Source Engine particles: GetDamageForce implementation.

namespace
{
struct Vector
{
    float x, y, z;
    Vector() = default;
    Vector(float x, float y, float z) : x(x), y(y), z(z) {}
};
struct DamageInfo
{
    float magnitude;
    Vector direction;
    Vector position;
};
struct Handle
{
    DamageInfo* writable;
    const DamageInfo* info;
};
struct Shared
{
    byte reserved[0x4428];
    void* handler;
    byte pad[8];
    int error;
};
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Object
{
    union
    {
        struct { u32 type; Vector v; };
        struct
        {
            u64 pad;
            Ref* ref;
        };
    };
};
struct VM
{
    byte pad[0x58];
    Object* args;
    Shared* shared;
    byte reserved[16];
    volatile unsigned top;
    byte pad2[12];
    Object* stack;
};
extern "C" Handle* GetHandle_141056980(VM*, Object*, void*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" void HandleError_141055B50(void*, VM*);
extern "C" Vector g_ZeroVector_167215060;
extern "C" byte g_DamageInfoType_142348D70;

static FORCEINLINE Vector GetForce(VM* vm, Object& arg)
{
    arg = vm->args[1];
    if (arg.type != 0x1000001)
    {
        Handle* handle = GetHandle_141056980(vm, &arg, &g_DamageInfoType_142348D70);
        if (handle)
        {
            const DamageInfo* info = handle->info;
            return { info->magnitude * info->direction.x,
                     info->magnitude * info->direction.y,
                     info->magnitude * info->direction.z };
        }
    }
    Report_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return { g_ZeroVector_167215060.x, g_ZeroVector_167215060.y, g_ZeroVector_167215060.z };
}

static FORCEINLINE int PushVector(VM* vm, Object& value, const Vector& v)
{
    unsigned top = vm->top;
    vm->top = top + 1;
    Object& out = vm->stack[top];
    value.type = 0x40000;
    value.v.x = v.x;
    value.v.y = v.y;
    value.v.z = v.z;
    if (out.type & 0x8000000)
    {
        Ref* old = out.ref;
        out = value;
        if (--old->refs == 0)
            old->Release();
    }
    else
        out = value;
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
}


// @decomp va=0x140bc5150 symbol=GetDamageForce_140BC5150 status=cleaned name=GetDamageForce subsys=particles
extern "C" DECOMP_NOINLINE int GetDamageForce_140BC5150(VM* vm)
{
    Object value;
    return PushVector(vm, value, GetForce(vm, value));
}
} // namespace src_u8

// --- Merged from pt2_damage_large.cpp ---
namespace src_u9 {
// Source Engine particles: GetDamageDirection and GetDamagePosition implementations.

namespace
{
struct Vector
{
    float x, y, z;
};
struct DamageInfo
{
    float magnitude;
    Vector direction;
    Vector position;
};
struct Handle
{
    DamageInfo* writable;
    const DamageInfo* info;
};
struct Shared
{
    byte reserved[0x4428];
    void* handler;
    byte pad[8];
    int error;
};
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Object
{
    union
    {
        struct { u32 type; Vector v; };
        struct
        {
            u64 pad;
            Ref* ref;
        };
    };
};
struct VM
{
    byte pad[0x58];
    Object* args;
    Shared* shared;
    byte reserved[16];
    volatile unsigned top;
    byte pad2[12];
    Object* stack;
};
extern "C" Handle* GetHandle_141056980(VM*, Object*, void*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" void HandleError_141055B50(void*, VM*);
extern "C" Vector g_ZeroVector_167215060;
extern "C" byte g_DamageInfoType_142348D70;

template<Vector DamageInfo::*member>
static FORCEINLINE Vector GetVector(VM* vm)
{
    Object arg = vm->args[1];
    if (arg.type != 0x1000001)
    {
        Handle* handle = GetHandle_141056980(vm, &arg, &g_DamageInfoType_142348D70);
        if (handle)
            return handle->info->*member;
    }
    Report_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return g_ZeroVector_167215060;
}

static FORCEINLINE int PushVector(VM* vm, const Vector& v)
{
    unsigned top = vm->top;
    vm->top = top + 1;
    Object& out = vm->stack[top];
    Object value;
    value.type = 0x40000;
    value.v.x = v.x;
    value.v.y = v.y;
    value.v.z = v.z;
    if (out.type & 0x8000000)
    {
        Ref* old = out.ref;
        out = value;
        if (--old->refs == 0)
            old->Release();
    }
    else
        out = value;
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
}

// @decomp va=0x140bc5040 symbol=GetDamageDirection_140BC5040 status=cleaned name=GetDamageDirection subsys=particles
extern "C" DECOMP_NOINLINE int GetDamageDirection_140BC5040(VM* vm)
{
    return PushVector(vm, GetVector<&DamageInfo::direction>(vm));
}

// @decomp va=0x140bc59d0 symbol=GetDamagePosition_140BC59D0 status=cleaned name=GetDamagePosition subsys=particles
extern "C" DECOMP_NOINLINE int GetDamagePosition_140BC59D0(VM* vm)
{
    return PushVector(vm, GetVector<&DamageInfo::position>(vm));
}
} // namespace src_u9

// --- Merged from pt2_dirty_first_large.cpp ---
namespace src_u10 {
// Source Engine particles: UpdateFirstChannel_A and UpdateFirstChannel_B implementations.

namespace
{
struct DirtyList
{
    byte reserved[0x40];
    volatile short flags[65536];
};
struct Server
{
    byte reserved[0x78];
    DirtyList* dirty;
};
extern "C" Server* g_Server_14D4EC368;
struct Pair
{
    float first, second;
};
struct Entity
{
    byte pad[0x58];
    volatile short index;
    byte reserved[0x200 - 0x5a];
    Pair values[3];

    FORCEINLINE Pair* Modify(int component)
    {
        Pair* result = &values[component];
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_Server_14D4EC368->dirty->flags[id], 0x200);
        return result;
    }
};
extern "C" bool IsEnabled_140B5A1E0(Entity*);
extern "C" void Apply_140BC2800(float, float*, float*, float*);
extern "C" void Apply_140BC28B0(float, float*, float*, float*);
}

// @decomp va=0x140b5a9d0 symbol=UpdateFirst_140B5A9D0 status=cleaned name=UpdateFirstChannel_A subsys=particles
extern "C" DECOMP_NOINLINE void UpdateFirst_140B5A9D0(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC2800(value, reinterpret_cast<float*>(self->Modify(0)), reinterpret_cast<float*>(self->Modify(1)), reinterpret_cast<float*>(self->Modify(2)));
}

// @decomp va=0x140b5ab30 symbol=UpdateFirst_140B5AB30 status=cleaned name=UpdateFirstChannel_B subsys=particles
extern "C" DECOMP_NOINLINE void UpdateFirst_140B5AB30(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC28B0(value, reinterpret_cast<float*>(self->Modify(0)), reinterpret_cast<float*>(self->Modify(1)), reinterpret_cast<float*>(self->Modify(2)));
}
} // namespace src_u10

// --- Merged from pt2_dirty_second_large.cpp ---
namespace src_u11 {
// Source Engine particles: UpdateSecondChannel_A and UpdateSecondChannel_B implementations.

namespace
{
struct DirtyList
{
    byte reserved[0x40];
    volatile short flags[65536];
};
struct Server
{
    byte reserved[0x78];
    DirtyList* dirty;
};
extern "C" Server* g_Server_14D4EC368;
struct Pair
{
    float first, second;
};
struct Entity
{
    byte pad[0x58];
    short index;
    byte reserved[0x200 - 0x5a];
    Pair values[3];

    FORCEINLINE Pair* Modify(int component)
    {
        if (index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->dirty->flags[index], 0x200);
        return &values[component];
    }
};
extern "C" bool IsEnabled_140B5A1E0(Entity*);
extern "C" void Apply_140BC2800(float, float*, float*, float*);
extern "C" void Apply_140BC28B0(float, float*, float*, float*);
}

// @decomp va=0x140b5aa80 symbol=UpdateSecond_140B5AA80 status=cleaned name=UpdateSecondChannel_A subsys=particles
extern "C" DECOMP_NOINLINE void UpdateSecond_140B5AA80(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC2800(value, &self->Modify(0)->second, &self->Modify(1)->second, &self->Modify(2)->second);
}

// @decomp va=0x140b5abe0 symbol=UpdateSecond_140B5ABE0 status=cleaned name=UpdateSecondChannel_B subsys=particles
extern "C" DECOMP_NOINLINE void UpdateSecond_140B5ABE0(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC28B0(value, &self->Modify(0)->second, &self->Modify(1)->second, &self->Modify(2)->second);
}
} // namespace src_u11

// --- Merged from pt2_messages_large.cpp ---
namespace src_u12 {
// Source Engine particles: RegisterUserMessages implementation.

namespace
{
// The registration function ignores the first argument slot.
using RegistryTag = float;
extern "C" RegistryTag RegisterMessage_140C40C70(RegistryTag, const char*, int);
}

// @decomp va=0x140f7feb0 symbol=RegisterUserMessages_140F7FEB0 status=cleaned name=RegisterUserMessages subsys=particles
extern "C" DECOMP_NOINLINE RegistryTag RegisterUserMessages_140F7FEB0(RegistryTag tag)
{
    tag = RegisterMessage_140C40C70(tag, "Geiger", 1);
    tag = RegisterMessage_140C40C70(tag, "Train", 1);
    tag = RegisterMessage_140C40C70(tag, "HudText", -1);
    tag = RegisterMessage_140C40C70(tag, "SayText", -1);
    tag = RegisterMessage_140C40C70(tag, "AnnounceText", -1);
    tag = RegisterMessage_140C40C70(tag, "TextMsg", -1);
    tag = RegisterMessage_140C40C70(tag, "HudMsg", -1);
    tag = RegisterMessage_140C40C70(tag, "ResetHUD", 1);
    tag = RegisterMessage_140C40C70(tag, "ItemPickup", -1);
    tag = RegisterMessage_140C40C70(tag, "ShowMenu", -1);
    tag = RegisterMessage_140C40C70(tag, "Shake", 13);
    tag = RegisterMessage_140C40C70(tag, "Fade", 10);
    tag = RegisterMessage_140C40C70(tag, "VGUIMenu", -1);
    tag = RegisterMessage_140C40C70(tag, "Rumble", 3);
    tag = RegisterMessage_140C40C70(tag, "Damage", -1);
    tag = RegisterMessage_140C40C70(tag, "VoiceMask", 33);
    tag = RegisterMessage_140C40C70(tag, "RequestState", 0);
    tag = RegisterMessage_140C40C70(tag, "WeapProjFireCB", 66);
    tag = RegisterMessage_140C40C70(tag, "PredSVEvent", -1);
    tag = RegisterMessage_140C40C70(tag, "CreditsMsg", 1);
    tag = RegisterMessage_140C40C70(tag, "LogoTimeMsg", 4);
    tag = RegisterMessage_140C40C70(tag, "AchievementEvent", -1);
    tag = RegisterMessage_140C40C70(tag, "UpdateJalopyRadar", -1);
    tag = RegisterMessage_140C40C70(tag, "CurrentTimescale", 4);
    tag = RegisterMessage_140C40C70(tag, "DesiredTimescale", 13);
    tag = RegisterMessage_140C40C70(tag, "CreditsPortalMsg", 1);
    tag = RegisterMessage_140C40C70(tag, "InventoryFlash", 5);
    tag = RegisterMessage_140C40C70(tag, "IndicatorFlash", 5);
    tag = RegisterMessage_140C40C70(tag, "ControlHelperAnimate", 2);
    tag = RegisterMessage_140C40C70(tag, "TakePhoto", 5);
    tag = RegisterMessage_140C40C70(tag, "Flash", 16);
    tag = RegisterMessage_140C40C70(tag, "HudPingIndicator", 12);
    tag = RegisterMessage_140C40C70(tag, "OpenRadialMenu", -1);
    tag = RegisterMessage_140C40C70(tag, "AddLocator", -1);
    tag = RegisterMessage_140C40C70(tag, "MPMapCompleted", 2);
    tag = RegisterMessage_140C40C70(tag, "MPMapIncomplete", 2);
    tag = RegisterMessage_140C40C70(tag, "MPMapCompletedData", -1);
    tag = RegisterMessage_140C40C70(tag, "MPTauntEarned", -1);
    tag = RegisterMessage_140C40C70(tag, "MPTauntUnlocked", -1);
    tag = RegisterMessage_140C40C70(tag, "MPTauntLocked", -1);
    tag = RegisterMessage_140C40C70(tag, "MPAllTauntsLocked", -1);
    tag = RegisterMessage_140C40C70(tag, "PortalFX_Surface", -1);
    tag = RegisterMessage_140C40C70(tag, "ChangePaintColor", 5);
    tag = RegisterMessage_140C40C70(tag, "StartSurvey", 4);
    tag = RegisterMessage_140C40C70(tag, "ApplyHitBoxDamageEffect", 6);
    tag = RegisterMessage_140C40C70(tag, "SetMixLayerTriggerFactor", -1);
    tag = RegisterMessage_140C40C70(tag, "TransitionFade", 4);
    tag = RegisterMessage_140C40C70(tag, "HudElemSetVisibility", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemLabelSetText", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemImageSet", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemSetColor", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemSetColorBG", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteUntypedFunctionCall", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteFunctionCall", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteFunctionCallsChecksum", -1);
    tag = RegisterMessage_140C40C70(tag, "PlayerNotifyDidDamage", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteBulletFired", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteWeaponReload", -1);
    return tag;
}
} // namespace src_u12

// --- Merged from pt2_mode_large.cpp ---
namespace src_u13 {
// Source Engine particles: GetScriptMode implementation.

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    unsigned refs;
};
struct Object
{
    unsigned type, pad;
    union { int integer; float number; u64 raw; Ref* ref; };

    FORCEINLINE int AsInt() const
    {
        return type == 0x5000002 ? integer : int(number);
    }
};
struct Shared
{
    byte pad[0x4428];
    void* handler;
    byte pad2[8];
    int error;
};
struct VM
{
    byte pad[0x58];
    Object* args;
    Shared* shared;
    byte reserved[16];
    volatile unsigned top;
    byte pad2[12];
    Object* stack;
};
extern "C" void HandleError_141055B50(void*, VM*);

struct Engine
{
    struct Methods
    {
        void* reserved[167];
        int (*GetMode)(Engine*);
    }* methods;
};
extern "C" Engine* g_Engine_14D4EC388;

static FORCEINLINE int GetMode()
{
    switch (g_Engine_14D4EC388->methods->GetMode(g_Engine_14D4EC388))
    {
    case 1:
    case 3:
        return 1;
    case 2:
        return 2;
    }
    return 2;
}
}

// @decomp va=0x140bc71f0 symbol=GetScriptMode_140BC71F0 status=cleaned name=GetScriptMode subsys=particles
extern "C" DECOMP_NOINLINE int GetScriptMode_140BC71F0(VM* vm)
{
    int mode = GetMode();
    Object value;
    value.type = 0x5000002;
    value.pad = 0;
    value.raw = 0;
    value.integer = mode;
    unsigned top = vm->top;
    vm->top = top + 1;
    Object& out = vm->stack[top];
    if (out.type & 0x8000000)
    {
        Ref* old = out.ref;
        out = value;
        if (--old->refs == 0)
            old->Release();
    }
    else
        out = value;
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
} // namespace src_u13

// --- Merged from pt2_script_value_large.cpp ---
namespace src_u14 {
// Source Engine particles: GetScriptValue implementation.

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    unsigned refs;
};
struct Object
{
    unsigned type, pad;
    union { int integer; float number; u64 raw; Ref* ref; };

    FORCEINLINE int AsInt() const
    {
        return type == 0x5000002 ? integer : int(number);
    }
};
struct Shared
{
    byte pad[0x4428];
    void* handler;
    byte pad2[8];
    int error;
};
struct VM
{
    byte pad[0x58];
    Object* args;
    Shared* shared;
    byte reserved[16];
    volatile unsigned top;
    byte pad2[12];
    Object* stack;
};
extern "C" void HandleError_141055B50(void*, VM*);

extern "C" int GetValue_140BB5BB0(int, int);
}

// @decomp va=0x140bc6280 symbol=GetScriptValue_140BC6280 status=cleaned name=GetScriptValue subsys=particles
extern "C" DECOMP_NOINLINE int GetScriptValue_140BC6280(VM* vm)
{
    int second = vm->args[2].AsInt();
    int first = vm->args[1].AsInt();
    Object value;
    value.type = 0x5000002;
    value.pad = 0;
    value.raw = 0;
    value.integer = GetValue_140BB5BB0(first, second);
    unsigned top = vm->top;
    vm->top = top + 1;
    Object& out = vm->stack[top];
    if (out.type & 0x8000000)
    {
        Ref* old = out.ref;
        out = value;
        if (--old->refs == 0)
            old->Release();
    }
    else
        out = value;
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
} // namespace src_u14

// --- Merged from pt2_viewmodel_transmit_large.cpp ---
namespace src_u15 {
// Source Engine particles: CBaseViewModel::vfunc_218 (QueryViewModelState) implementation.

namespace
{
struct ViewModel
{
    byte reserved[0xc8];
    unsigned flags;
    byte padding[0x15b0 - 0xcc];
    unsigned owner;
};

struct Entity
{
    struct Methods
    {
        void* reserved[218];
        bool (*QueryState)(Entity*, bool);

    }* methods;
};

struct Entry
{
    Entity* entity;
    unsigned serial;
    byte reserved[36];
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" bool QueryEntityState_140B5A030(ViewModel*, bool);
}

// @decomp va=0x140b6c3b0 symbol=QueryViewModelState_140B6C3B0 status=cleaned name=CBaseViewModel::vfunc_218 subsys=particles
extern "C" DECOMP_NOINLINE bool QueryViewModelState_140B6C3B0(ViewModel* model, bool allowLead)
{
    if (byte(model->flags >> 11) & 1)
        return false;
    unsigned handle = model->owner;
    if (handle != 0xffffffff)
    {
        const Entry& entry = g_Entities_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
        {
            Entity* owner = entry.entity;
            if (owner)
                return owner->methods->QueryState(owner, allowLead);
        }
    }
    return QueryEntityState_140B5A030(model, allowLead);
}
} // namespace src_u15
