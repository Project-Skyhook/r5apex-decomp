// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

static FORCEINLINE u64 CallbackAddress(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}

using Callback = void (*)(void*);
struct CallbackEntry
{
    Callback callback;
    void* context;
};

struct MaterialSystem
{
    byte reserved[0x960];
    CallbackEntry* callbacks;
    ptrdiff_t capacity;
    ptrdiff_t growth;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize - prior % nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (growth < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, growth, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;

        CallbackEntry*& storage = callbacks;
        if (storage)
            callbacks = static_cast<CallbackEntry*>(Memory()->Reallocate(storage, capacity * sizeof(CallbackEntry)));
        else
        {
            size_t bytes = nNew * sizeof(CallbackEntry);
            callbacks = static_cast<CallbackEntry*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x1403bddd0 symbol=MaterialSystem_AddCallback_1403BDDD0 status=cleaned name=CMaterialSystem::AddCallback subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool MaterialSystem_AddCallback_1403BDDD0(MaterialSystem* material, Callback callback, void* context)
{
    CallbackEntry entry;
    material = reinterpret_cast<MaterialSystem*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(material))));
    entry.callback = callback;
    entry.context = context;
    Callback check = reinterpret_cast<Callback>(CallbackAddress(reinterpret_cast<u64>(callback)));
    int index = 0;
    _ReadWriteBarrier();
    const int count = material->count;
    if (count > 0)
    {
        ptrdiff_t extent = count;
        ptrdiff_t visited = index;
        const CallbackEntry* current = material->callbacks;
        do
        {
            if (current->callback == check && current->context == entry.context)
                goto found;
            index = Index(index) + 1;
            ++visited;
            ++current;
        } while (visited < extent);
    }
append:
    if (static_cast<ptrdiff_t>(count + 1) - material->capacity > 0)
        material->EnsureCapacity(static_cast<ptrdiff_t>(count + 1));
    ++material->count;
    material->callbacks[count] = entry;
    return true;
found:
    if (index == -1)
        goto append;
    return false;
}
