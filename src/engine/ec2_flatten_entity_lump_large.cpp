// Source Engine engine: MapEntityLump_Flatten implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved0;
        char* (*Allocate)(Allocator*, size_t);
        void* reserved1;
        char* (*Reallocate)(Allocator*, char*, size_t);
    }* methods;
};
struct LumpAllocator
{
    void* reserved;
    void (*Free)(LumpAllocator*, char*);
};
struct Fragment
{
    int size;
    char* text;
};
struct EntityLump
{
    Fragment fragments[16];
    unsigned count;
    char* text;
    ptrdiff_t capacity, grow, size;
    bool isFlat;
};
static Allocator* g_Allocator_14D40B538;
extern "C" LumpAllocator g_LumpAllocator_14171C180;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ReportError_140464C60(const char*, ...);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x1402222d0 symbol=FlattenMapEntityLump_1402222D0 status=cleaned name=MapEntityLump_Flatten subsys=engine_core
extern "C" DECOMP_NOINLINE void FlattenMapEntityLump_1402222D0(EntityLump* lump)
{
    if (lump->isFlat)
        return;
    ptrdiff_t capacity = 1;
    unsigned count = lump->count;
    if (count)
    {
        const Fragment* fragment = lump->fragments;
        size_t remaining = count;
        do
        {
            capacity += fragment->size;
            ++fragment;
        } while (--remaining != 0);
    }
    if (lump->capacity < capacity)
    {
        if (lump->grow < 0)
            ReportError_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", capacity, lump->capacity);
        char* data = lump->text;
        lump->capacity = capacity;
        if (data)
        {
            Allocator* allocator = GetAllocator();
            lump->text = allocator->methods->Reallocate(allocator, lump->text, lump->capacity);
        }
        else
        {
            Allocator* allocator = GetAllocator();
            lump->text = allocator->methods->Allocate(allocator, capacity);
        }
    }
    char* text = lump->text;
    ptrdiff_t position = 0;
    Fragment* current = lump->fragments;
    for (unsigned index = 0; index != lump->count; ++index, ++current)
    {
        Fragment& fragment = *current;
        ptrdiff_t length = fragment.size;
        memcpy(text + position, fragment.text, length);
        if (fragment.text)
            g_LumpAllocator_14171C180.Free(&g_LumpAllocator_14171C180, fragment.text);
        position += length;
        fragment.text = nullptr;
        if (position > 0)
        {
            do
            {
                if (text[position - 1] != 0)
                    break;
            } while (--position > 0);
        }
    }
    text[position] = 0;
    lump->size = position + 1;
    lump->isFlat = true;
}
