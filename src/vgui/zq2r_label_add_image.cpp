#include <intrin.h>
#include <new>
#include "tier0/platform.h"

namespace
{
struct Span
{
    void* image;
    short offset;
    short minimumWidth;
    short maximumWidth;
    bool ownsImage;
};

struct Label
{
    struct Methods
    {
        void* slots[72];
        void (*InvalidateLayout)(Label*, bool, bool);
    }* methods;
    byte reserved[0x288];
    Span* images;
    s64 capacity;
    s64 growSize;
    int count;
};

struct MemAlloc
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(MemAlloc*, size_t);
        void* reserved2;
        void* (*Realloc)(MemAlloc*, void*, size_t);
    }* methods;
};

extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();

static FORCEINLINE void GrowImages(Label* label, s64 needed, s64 capacity)
{
    auto next = label->growSize;
    if (next < 0)
        return;
    if (next != 0)
    {
        s64 last = needed - 1;
        u64 sum;
        _addcarry_u64(0, next - last % next, last, &sum);
        next = sum;
    }
    else
    {
        next = capacity;
        if (!next) next = 2;
        if (next < needed)
        {
            do { next *= 2; } while (next < needed);
            _ReadWriteBarrier();
        }
    }
    if (next < needed)
    {
        if (next == 0 && needed < 0)
            next = -1;
        else
        {
            while (next < needed)
                next = (next + needed) / 2;
        }
    }
    auto allocator = g_MemAlloc_14D40B538;
    new (&label->capacity) s64(next);
    auto images = label->images;
    if (images)
    {
        if (!allocator)
        {
            allocator = GetMemAlloc_140462930();
            images = label->images;
            next = label->capacity;
            g_MemAlloc_14D40B538 = allocator;
        }
        label->images = static_cast<Span*>(allocator->methods->Realloc(allocator, images, next * sizeof(Span)));
    }
    else
    {
        auto bytes = next * sizeof(Span);
        if (!allocator)
        {
            allocator = GetMemAlloc_140462930();
            g_MemAlloc_14D40B538 = allocator;
        }
        label->images = static_cast<Span*>(allocator->methods->Alloc(allocator, bytes));
    }
}
}

// @decomp va=0x1404ac660 symbol=Label_AddContentImage_1404AC660 status=cleaned name=vgui::Label::AddContentImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int Label_AddContentImage_1404AC660(Label* label, void* image, int offset)
{
    const int index = label->count;
    const s64 capacity = label->capacity;
    const s64 needed = index + 1;
    if (needed - capacity > 0)
        GrowImages(label, needed, capacity);
    ++label->count;

    auto& images = static_cast<volatile Label*>(label)->images;
    images[index].image = image;
    images[index].offset = static_cast<short>(offset);
    images[index].minimumWidth = -1;
    images[index].maximumWidth = -1;
    images[index].ownsImage = false;
    label->methods->InvalidateLayout(label, false, false);
    return index;
}
