#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<class T> struct Entries
{
    T* entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        u64 result;
        _addcarry_u64(0, grow - previous % grow, previous, &result);
        return result;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

template<class T> static FORCEINLINE void Grow(Entries<T>& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;

    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* cached = g_Allocator_14D40B538;
    list.capacity = capacity;
    _ReadWriteBarrier();
    T* current = list.entries;

    if (current)
    {
        T* memory = current;
        long long size = capacity;
        Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)cached)));
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = (T*)allocator->Realloc(memory, size * sizeof(T));
    }
    else
    {
        unsigned long long size = capacity * sizeof(T);
        Allocator* allocator = cached;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.entries = (T*)allocator->Alloc(size);
    }
}

struct ColorLookup
{
    int id;
    void* texture;
    void* colors;
    bool active;
    float weight;
    bool enabled;
};

struct CorrectionSystem
{
    void* owner;
    Entries<ColorLookup*> list;

    FORCEINLINE ColorLookup* FindByHandle(int id)
    {
        int index = 0;
        if (list.count <= 0)
            return nullptr;
        s64 n = list.count;
        s64 i = 0;
        ColorLookup** cursor = list.entries;
        do
        {
            if ((*cursor)->id == id)
                return list.entries[index];
            ++index;
            ++i;
            ++cursor;
        } while (i < n);
        return nullptr;
    }
};

extern "C" void RefreshColorLookups_1403a8990(CorrectionSystem*);
extern "C" void ResetLookup_1403A9A10(CorrectionSystem*, int);
extern "C" void CreateColorCorrectionTexture_1403A7F30(ColorLookup*);
struct FileSystem
{
    struct Methods
    {
        void* pad[41];
        int (*Handle)(FileSystem*, const char*);
    }* methods;
};
extern "C" FileSystem* g_FileSystem_14D40B390;

static FORCEINLINE void* Allocate(size_t size)
{
    auto allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    return allocator->Alloc(size);
}
}

// @decomp va=0x1403a8ac0 symbol=CreateHandleAndAddLookup_1403A8AC0 status=cleaned name=CreateHandleAndAddLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CreateHandleAndAddLookup_1403A8AC0(CorrectionSystem* self, const char* path)
{
    auto fs = g_FileSystem_14D40B390;
    int id = fs->methods->Handle(fs, path);
    if (self->FindByHandle(id))
        return id;
    ColorLookup* item = static_cast<ColorLookup*>(Allocate(sizeof(ColorLookup)));
    if (item)
    {
        item->id = id;
        item->active = false;
        item->weight = 1.0f;
        item->enabled = true;
        item->colors = Allocate(0x18000);
        CreateColorCorrectionTexture_1403A7F30(item);
    }
    else
        item = nullptr;
    auto& list = self->list;
    int index = list.count;
    s64 needed = index + 1;
    if (needed - list.capacity > 0)
        Grow(list, needed);
    ++list.count;
    list.entries[index] = item;
    if (auto current = self->FindByHandle(id))
        current->active = true;

    ResetLookup_1403A9A10(self, id);
    if (auto current = self->FindByHandle(id))
    {
        current->active = false;
        using Reset = void (*)(void*, int, int, int);
        (*static_cast<Reset**>(current->texture))[17](current->texture, 0, 0, 0);
    }
    if (auto current = self->FindByHandle(id))
        if (1.0f > current->weight)
            current->weight = 1.0f;
    RefreshColorLookups_1403a8990(self);
    return id;
}
