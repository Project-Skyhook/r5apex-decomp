#include "tier0/platform.h"
#include <cstddef>
#include <cstring>
#include <intrin.h>

namespace ParticleCollectionTeardown
{
struct CriticalSection
{
    alignas(8) byte storage[0x28];
};

struct Collection;

struct ListLink
{
    ListLink* next;
    ListLink* previous;
    ListLink** head;
};

struct Recording
{
    bool active;
    byte reserved01[0xc];
    bool frameOpen;
    byte reserved0E[0x38 - 0xe];
    byte* buffer;
    s64 capacity;
    s64 allocationMode;
    byte reserved50[0x40];
    CriticalSection section;
};
static_assert(sizeof(Recording) == 0xb8, "Particle recording layout");

struct Collection
{
    struct Methods
    {
        Collection* (*Delete)(Collection*, unsigned);
    };
    const Methods* methods;
    byte reserved08[8];
    ListLink managerLink;
    byte reserved28[0x60];
    ListLink definitionLink;
    byte reservedA0[0x18];
    Recording* recording;
    byte reservedC0[0x28];
    u64 bytes;
    byte reservedF0[0x5c];
    s32 controlPointCount;
    byte* controlPoints;
    u64 contextBytes;
    byte* operatorContext;
    Collection* nextSibling;
    byte reserved170[8];
    byte* scratchBuffers[4];
    byte reserved198[8];
    Collection* firstChild;
    byte reserved1A8[8];
    u16 commandIndex;
    byte reserved1B2[6];
    u64 changedPoints;
    byte reserved1C0[0x2c];
    s32 attributeBytes;
    byte* attributeData;
    s32 initialAttributeBytes;
    byte reserved1FC[4];
    byte* initialAttributeData;
    byte* ownAttributeTable;
    byte* previousAttributeData;
    byte reserved218[0x538];
};

static_assert(sizeof(Collection) == 0x750, "Particle collection layout");
static_assert(offsetof(Collection, definitionLink) == 0x88, "Definition list link");
static_assert(offsetof(Collection, recording) == 0xb8, "Recording pointer");
static_assert(offsetof(Collection, controlPoints) == 0x150, "Control points buffer");
static_assert(offsetof(Collection, scratchBuffers) == 0x178, "Scratch buffers");
static_assert(offsetof(Collection, nextSibling) == 0x168, "Next sibling pointer");
static_assert(offsetof(Collection, commandIndex) == 0x1b0, "Command index");
static_assert(offsetof(Collection, attributeBytes) == 0x1ec, "Attribute bytes");
static_assert(offsetof(Collection, previousAttributeData) == 0x210, "Previous attribute data");

struct CommandQueue
{
    void* state;
    volatile s64 cursor;
    u32* data;
};

struct CommandEntry
{
    byte reserved00[0x26];
    volatile short generation;
};

struct CommandManager
{
    byte reserved00[0x80];
    CommandEntry* entries;
    void* sharedCounts;
    CommandQueue* queues;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    };
    const Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" const Collection::Methods g_ParticleCollectionMethods_1414D5338;
extern "C" volatile s64 g_ParticleCollectionBytes_14D4E6D60;
extern "C" CommandManager* g_ParticleManager_14D4E6D50;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CriticalSection*);
extern "C" void CParticleCollection_FinishRecording_140B0FAA0(Collection*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void CParticleColl_UnlinkFromDef_140B13D20(Collection*);
extern "C" byte* ReserveWrappedCommand_140AA87E0(CommandQueue*, u32**, u32);
extern "C" void* PathSegArray_VecDtor_140B12A70(byte*);

FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    return allocator;
}

FORCEINLINE void SubtractBytes(u64 bytes)
{
    _InterlockedExchangeAdd64(&g_ParticleCollectionBytes_14D4E6D60, static_cast<s64>(0u - bytes));
}

// These particle buffers use the allocator's aligned-block prefix.
FORCEINLINE void* AllocationBase(const byte* data)
{
    const uintptr_t aligned = reinterpret_cast<uintptr_t>(data) & ~uintptr_t(7);
    void* allocation;
    std::memcpy(&allocation, reinterpret_cast<const void*>(aligned - sizeof(allocation)), sizeof(allocation));
    return allocation;
}

FORCEINLINE void FreeAligned(byte* data)
{
    void* const allocation = AllocationBase(data);
    Allocator* const allocator = GetAllocator();
    allocator->methods->Free(allocator, allocation);
}

FORCEINLINE void ReleaseCommandIndex(Collection* self, u16 index)
{
    _InterlockedIncrement16(&g_ParticleManager_14D4E6D50->entries[index].generation);
    auto* queue = &g_ParticleManager_14D4E6D50->queues[index];
    const u32 cursor = static_cast<u32>(_InterlockedExchangeAdd64(&queue->cursor, 2));
    const u32 begin = cursor & 0x1ff;
    const u32 end = (cursor + 2) & 0x1ff;
    // The queue returns the word after the command header, including on wrap.
    u32* payload;
    if (end > 0 && end < begin)
    {
        queue->data[begin] = 0x10001;
        ReserveWrappedCommand_140AA87E0(queue, &payload, 0);
    }
    else
    {
        queue->data[begin] = 0x10100;
        payload = static_cast<volatile CommandQueue*>(queue)->data + begin + 1;
    }
    payload[-1] |= 3;
    self->commandIndex = 0xffff;
    self->changedPoints = 0;
}

FORCEINLINE void Unlink(ListLink* link)
{
    ListLink** const head = link->head;
    if (!head)
        return;
    ListLink* const previous = link->previous;
    if (previous)
    {
        previous->next = link->next;
        if (link->next)
            link->next->previous = link->previous;
    }
    else if (*head == link)
    {
        ListLink* const next = link->next;
        *head = next;
        if (next)
            next->previous = nullptr;
    }
    link->previous = nullptr;
    link->next = nullptr;
    link->head = nullptr;
}
}

using namespace ParticleCollectionTeardown;

// @decomp va=0x140b125b0 symbol=Destroy_140B125B0 status=cleaned name=C_ParticleCollection::~C_ParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE void Destroy_140B125B0(Collection* self)
{
    self->methods = &g_ParticleCollectionMethods_1414D5338;
    Recording* recording = self->recording;
    if (recording)
    {
        if (recording->active && recording->frameOpen)
            CParticleCollection_FinishRecording_140B0FAA0(self);

        recording = self->recording;
        if (recording)
        {
            DeleteCriticalSection(&recording->section);
            if (recording->allocationMode >= 0)
            {
                byte* buffer = recording->buffer;
                if (buffer)
                {
                    Allocator* allocator = g_Allocator_14D40B538;
                    if (!allocator)
                    {
                        allocator = CreateGlobalMemAlloc_140462930();
                        buffer = recording->buffer;
                        g_Allocator_14D40B538 = allocator;
                    }
                    allocator->methods->Free(allocator, buffer);
                    recording->buffer = nullptr;
                }
                recording->capacity = 0;
            }
            SizedDelete_14117FCF0(recording, sizeof(Recording));
        }
        self->recording = nullptr;
    }

    SubtractBytes(self->bytes);
    CParticleColl_UnlinkFromDef_140B13D20(self);
    const u16 commandIndex = self->commandIndex;
    if (commandIndex != 0xffff)
        ReleaseCommandIndex(self, commandIndex);

    while (Collection* child = self->firstChild)
    {
        Collection* const next = child->nextSibling;
        child->methods->Delete(child, 1);
        self->firstChild = next;
    }

    if (self->attributeData)
    {
        FreeAligned(self->attributeData);
        const s32 bytes = self->attributeBytes;
        self->attributeData = nullptr;
        SubtractBytes(bytes);
    }
    if (self->previousAttributeData)
    {
        FreeAligned(self->previousAttributeData);
        const s32 bytes = self->attributeBytes;
        self->previousAttributeData = nullptr;
        SubtractBytes(bytes);
    }
    if (self->initialAttributeData)
    {
        FreeAligned(self->initialAttributeData);
        const s32 bytes = self->initialAttributeBytes;
        self->initialAttributeData = nullptr;
        SubtractBytes(bytes);
    }
    if (self->ownAttributeTable)
    {
        FreeAligned(self->ownAttributeTable);
        self->ownAttributeTable = nullptr;
        SubtractBytes(0x4c0);
    }
    if (self->operatorContext)
    {
        FreeAligned(self->operatorContext);
        SubtractBytes(self->contextBytes);
        self->operatorContext = nullptr;
        self->contextBytes = 0;
    }
    byte** scratch = self->scratchBuffers;
    size_t remaining = 4;
    do
    {
        if (*scratch)
        {
            SubtractBytes(0x1f10);
            byte* const data = *scratch;
            if (data)
                FreeAligned(data);
            *scratch = nullptr;
        }
        ++scratch;
    } while (--remaining);

    if (self->controlPoints)
    {
        PathSegArray_VecDtor_140B12A70(self->controlPoints);
        const s64 bytes = static_cast<s64>(self->controlPointCount) * 0x70;
        self->controlPoints = nullptr;
        SubtractBytes(bytes);
    }
    Unlink(&self->definitionLink);
    Unlink(&self->managerLink);
}
