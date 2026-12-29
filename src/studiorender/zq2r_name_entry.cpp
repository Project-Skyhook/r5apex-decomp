#include "tier0/platform.h"
#include <new>
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
        void* slot2;
        void* (*Realloc)(Allocator*, void*, size_t);
    }* methods;
};

// Global allocator cache at 0x14D40B538.
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct alignas(8) Handle { int id; };
struct State
{
    union
    {
        u64 value;
        struct { bool enabled; byte pad[3]; int flags; };
    };
    void* item;
};

struct Entry
{
    u64 reserved[2];
    Handle handle;
    const char* name;
    State state;
};
static_assert(sizeof(Entry) == 0x30, "Animation name entry size");

struct Table
{
    byte pad[0x788];
    Entry* data;
    s64 capacity, grow;
    int count;
};
extern "C" int FindNameIndex_7d6f10(Table*, const char*);
extern "C" byte g_StringPool_1647CCF48[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
}

// @decomp va=0x1407d6fa0 symbol=AddNameEntry_1407D6FA0 status=cleaned name=AddNameEntry subsys=animation
extern "C" DECOMP_NOINLINE int AddNameEntry_1407D6FA0(Table* self, const char* name)
{
    int existing = FindNameIndex_7d6f10(self, name);
    if (existing != -1)
        return existing;

    // Copy the entry in three 16-byte blocks, with the handle staged separately.
    struct Scratch
    {
        u64 reserved[2];
        Handle handle;
        byte gap[16];
        Handle copy;
        const char* name;
        State state;
    } tmp;
    tmp.state.value = 0;
    tmp.handle.id = -1;
    tmp.state.enabled = false;
    _mm_store_sd(reinterpret_cast<double*>(&tmp.copy), _mm_load_sd(reinterpret_cast<double*>(&tmp.handle)));
    tmp.state.flags = 0;
    _ReadWriteBarrier();
    *reinterpret_cast<const char* volatile*>(&tmp.name) = nullptr;
    tmp.state.item = nullptr;
    tmp.reserved[0] = 0;
    tmp.reserved[1] = 0;
    tmp.name = name && *name ? Intern_14047BDA0(g_StringPool_1647CCF48, name) : nullptr;

    Table& list = *self;
    int index = list.count;
    s64 required = index + 1;
    s64 capacity = list.capacity;
    if (required - capacity > 0 && list.grow >= 0)
    {
        if (list.grow != 0)
            capacity = (1 + (required - 1) / list.grow) * list.grow;
        else
        {
            if (!capacity)
                capacity = 1;
            while (capacity < required)
                capacity *= 2;
        }
        if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                do { capacity = (capacity + required) / 2; } while (capacity < required);
        }
        _ReadWriteBarrier();
        auto* cached = g_Allocator_14D40B538;
        new (&list.capacity) s64(capacity);
        if (list.data)
        {
            auto* mem = cached ? cached : Memory();
            list.data = static_cast<Entry*>(mem->methods->Realloc(mem, list.data, list.capacity * sizeof(Entry)));
        }
        else
        {
            size_t bytes = list.capacity * sizeof(Entry);
            auto* mem = cached ? cached : Memory();
            list.data = static_cast<Entry*>(mem->methods->Alloc(mem, bytes));
        }
    }
    ++self->count;
    auto* entries = self->data;
    __m128 v0 = _mm_loadu_ps(reinterpret_cast<const float*>(&tmp.reserved));
    __m128 v1 = _mm_loadu_ps(reinterpret_cast<const float*>(&tmp.copy));
    __m128 v2 = _mm_loadu_ps(reinterpret_cast<const float*>(&tmp.state));
    _mm_storeu_ps(reinterpret_cast<float*>(&entries[index].reserved), v0);
    _mm_storeu_ps(reinterpret_cast<float*>(&entries[index].handle), v1);
    _mm_storeu_ps(reinterpret_cast<float*>(&entries[index].state), v2);
    return index;
}
