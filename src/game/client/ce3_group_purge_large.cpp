#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: PurgeGroupList.
// ---------------------------------------------------------------------------

namespace
{
struct Item
{
    byte pad00[0x18];
    void* memory;
    byte pad20[8];
};
template <typename T>
struct Storage
{
    T** memory;
    int64_t capacity;
    int64_t growSize;
    int count;
};
struct Group
{
    byte pad00[0x4fd8];
    Storage<Item> items;
};
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

template <typename T>
FORCEINLINE void PurgeStorage(Storage<T>& storage)
{
    if (storage.memory) {
        auto* allocator = g_Allocator_14D40B538;
        void* memory = storage.memory;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            memory = storage.memory;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
        storage.memory = nullptr;
    }
    storage.capacity = 0;
}
}

// @decomp va=0x14070add0 symbol=PurgeGroupList_14070ADD0 status=cleaned name=PurgeGroupList subsys=client_entities
extern "C" void PurgeGroupList_14070ADD0(Storage<Group>* groups)
{
    int index = 0;
    if (groups->count > 0) {
        size_t offset = 0;
        do {
            auto** list = groups->memory;
            auto* group = *reinterpret_cast<Group**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + reinterpret_cast<uintptr_t>(list));
            if (group) {
                auto& items = group->items;
                int count = items.count;
                if (count > 0) {
                    do {
                        auto** memory = items.memory;
                        const int64_t remaining = count - 1;
                        auto* item = *memory;
                        if (remaining > 0) {
                            MoveBytes_14119E100(memory, memory + 1, remaining * sizeof(Item*));
                            count = items.count;
                        }
                        items.count = count - 1;
                        if (item) {
                            auto* allocator = g_Allocator_14D40B538;
                            auto* buffer = item->memory;
                            if (!allocator)
                                g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
                            allocator->methods->Free(allocator, buffer);
                            item->memory = nullptr;
                            SizedDelete_14117FCF0(item, sizeof(Item));
                        }
                        count = items.count;
                    } while (count > 0);
                }
                items.count = 0;
                if (items.growSize >= 0) {
                    PurgeStorage(items);
                    _ReadWriteBarrier();
                    if (items.growSize >= 0)
                        PurgeStorage(items);
                }
                SizedDelete_14117FCF0(group, sizeof(Group));
            }
            ++index;
            offset += sizeof(Group*);
        } while (index < groups->count);
    }
    groups->count = 0;
    if (groups->growSize >= 0)
        PurgeStorage(*groups);
}

