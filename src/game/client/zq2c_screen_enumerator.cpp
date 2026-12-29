#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientEntity;
struct EntityHandle { uint32_t value; };

struct EntityHandleSlot
{
    char pad00[8];
    EntityHandle handle;
};

struct ClientEntityInterface
{
    struct Methods
    {
        void* pad00[6];
        ClientEntity* (*GetEntity)(ClientEntityInterface*);
    }* methods;
};

struct EntityList
{
    struct Methods
    {
        void* pad00[3];
        ClientEntityInterface* (*Resolve)(EntityList*, const EntityHandle*);
    }* methods;
};

struct Screen
{
    char pad00[8];
    EntityHandle handle;
};

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct ScreenEnumerator
{
    void* methods;
    EntityHandle* handles;
    long long capacity;
    long long growSize;
    int count;

    __forceinline void EnsureCapacity(long long requested)
    {
        u64 diff;
        _subborrow_u64(0, requested, capacity, &diff);
        if (s64(diff) <= 0 || growSize < 0)
            return;

        long long newCapacity = capacity;
        if (growSize)
        {
            s64 base = requested - 1;
            newCapacity = growSize - base % growSize + base;
        }
        else
        {
            if (!newCapacity)
                newCapacity = 8;
            if (newCapacity >= requested)
                goto resize;
            do
                newCapacity *= 2;
            while (newCapacity < requested);
        }

        _ReadWriteBarrier();
        if (newCapacity < requested)
        {
            if (newCapacity == 0 && requested < 0)
                newCapacity = -1;
            else
                while (newCapacity < requested)
                    newCapacity = (newCapacity + requested) / 2;
        }

    resize:
        auto* allocator = g_Allocator_14D40B538;
        capacity = newCapacity;
        _ReadWriteBarrier();
        EntityHandle* data = handles;
        if (data)
        {
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                newCapacity = capacity;
                data = handles;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            handles = static_cast<EntityHandle*>(allocator->Reallocate(data, newCapacity * sizeof(*handles)));
        }
        else
        {
            const size_t bytes = newCapacity * sizeof(*handles);

            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            handles = static_cast<EntityHandle*>(allocator->Allocate(bytes));
        }
    }
};

extern "C" EntityList g_EntityList_1421B3FA8;
extern "C" char g_EntityType_142888A58;
extern "C" char g_ScreenType_14288A9D0;
extern "C" Screen* RuntimeCast_14119FA5C(ClientEntity*, int, const void*, const void*, int);

}

// @decomp va=0x1406e4630 symbol=EnumVGuiScreenEntity_1406E4630 status=cleaned name=CVGuiScreenEnumerator::EnumEntity subsys=client_entities
extern "C" int EnumVGuiScreenEntity_1406E4630(ScreenEnumerator* self, EntityHandleSlot* slot)
{
    EntityHandle handle = slot->handle;
    auto* interface = g_EntityList_1421B3FA8.methods->Resolve(&g_EntityList_1421B3FA8, &handle);
    if (interface)
    {
        auto* entity = interface->methods->GetEntity(interface);
        if (entity)
        {
            auto* screen = RuntimeCast_14119FA5C(entity, 0, &g_EntityType_142888A58, &g_ScreenType_14288A9D0, 0);
            if (screen)
            {
                const int index = self->count;
                self->EnsureCapacity(index + 1);
                ++self->count;
                const uintptr_t offset = static_cast<int64_t>(index) << 2;
                auto* entry = reinterpret_cast<EntityHandle*>(offset + reinterpret_cast<uintptr_t>(self->handles));
                entry->value = 0xffffffff;
                u64 address;
                _addcarry_u64(0, offset, u64(self->handles), &address);
                auto* assigned = reinterpret_cast<EntityHandle*>(address);
                *assigned = screen->handle;
            }
        }
    }

    // Keep the enumerator live through the common exit.
    u64 enumeratorAddress;
    _addcarry_u64(0, u64(self), 0, &enumeratorAddress);
    return 0;
}
