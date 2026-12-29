// Source Engine: Resets and releases a CEngineTrace trace list data object.
#include "tier0/platform.h"

#include <string.h>
#include <emmintrin.h>

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void* alloc(size_t) = 0;
    virtual void slot2() = 0;
    virtual void* resize(void*, size_t) = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    return g_allocator_14D40B538;
}

struct TraceList
{
    void* methods;
    void* data;
    ptrdiff_t capacity, grow;
    size_t position;
    byte cache[0x400];
    size_t count, cursor;
    size_t reserved;
    byte bits[32];

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            GetAllocator()->free(data);
            data = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Reset()
    {
        count = 0;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(bits), _mm_setzero_si128());
        _mm_storeu_si128(reinterpret_cast<__m128i*>(bits + 16), _mm_setzero_si128());
        cursor = 0;
    }
};

extern "C" void* g_TraceMethods_141329D60[];

}

// @decomp va=0x14021dd70 symbol=ResetTraceList_14021DD70 status=cleaned name=CEngineTrace::ResetTraceListData subsys=engine_core
extern "C" DECOMP_NOINLINE TraceList* ResetTraceList_14021DD70(void*, TraceList** target)
{
    auto* old = *target;
    if (old)
    {
        old->Reset();
        return old;
    }

    auto* list = static_cast<TraceList*>(GetAllocator()->alloc(sizeof(TraceList)));
    if (list)
    {
        list->methods = g_TraceMethods_141329D60;
        list->data = list->cache;
        static_cast<volatile TraceList*>(list)->position = 0;
        static_cast<volatile TraceList*>(list)->capacity = 64;
        static_cast<volatile TraceList*>(list)->grow = -1;
        list->count = 0;
        list->cursor = 0;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(list->bits), _mm_setzero_si128());
        _mm_storeu_si128(reinterpret_cast<__m128i*>(list->bits + 16), _mm_setzero_si128());
    }
    else
        list = nullptr;
    *target = list;
    return list;
}
