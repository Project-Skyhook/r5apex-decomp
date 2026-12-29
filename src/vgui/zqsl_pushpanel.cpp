// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel;
struct PanelManager
{
    struct Methods
    {
        void* pad[12];
        void (*Size)(PanelManager*, Panel*, int*, int*);
        void* pad2[6];
        void (*Position)(PanelManager*, Panel*, int*, int*);
        void* pad3[2];
        void (*Clip)(PanelManager*, Panel*, int*, int*, int*, int*);
        void* pad4;
        void (*Inset)(PanelManager*, Panel*, int*, int*, int*, int*);
    }* methods;
};
struct Rect { int left, top, right, bottom; };
struct Entry
{
    Panel* panel;
    int x, y;
    int left, right, top, bottom;
};
extern "C" PanelManager* g_Panels_14D40B358;
extern "C" Rect g_Clip_167F50700;
template<class T>
struct List
{
    T* memory;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, size_t size) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE Allocator* GetMemory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
static FORCEINLINE void Grow(List<T>& list, s64 amount)
{
    if (list.growSize < 0)
        return;

    s64 requested = amount + list.capacity;
    s64 capacity = list.capacity;

    if (list.growSize)
    {
        capacity = requested - 1;
        u64 result;
        _addcarry_u64(0, list.growSize - capacity % list.growSize, capacity, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;

    T*& storage = list.memory;
    if (storage)
    {
        list.memory = (T*)GetMemory()->Reallocate(storage, list.capacity * sizeof(T));
    }
    else
    {
        size_t size = capacity * sizeof(T);
        list.memory = (T*)GetMemory()->Allocate(size);
    }
}

struct Surface
{
    byte header[0x18];
    int x, y;
    byte gap[8];
    int originX, originY;
    byte pad[0xc0];
    List<Entry> stack;
};
}

// @decomp va=0x14053f250 symbol=PushPanel_14053F250 status=cleaned name=PushPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PushPanel_14053F250(Surface* self, Panel* panel, bool useInsets)
{
    struct Bounds { Rect pos, clip, inset; } bounds;
    Rect& pos = bounds.pos;
    Rect& clip = bounds.clip;
    Rect& inset = bounds.inset;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&inset), _mm_setzero_si128());
    if (useInsets)
        g_Panels_14D40B358->methods->Inset(g_Panels_14D40B358, panel, &inset.left, &inset.top, &inset.right, &inset.bottom);

    int wide, tall;
    g_Panels_14D40B358->methods->Position(g_Panels_14D40B358, panel, &pos.left, &pos.top);
    g_Panels_14D40B358->methods->Size(g_Panels_14D40B358, panel, &wide, &tall);
    pos.right = wide + pos.left;
    pos.bottom = tall + pos.top;
    g_Panels_14D40B358->methods->Clip(g_Panels_14D40B358, panel, &clip.left, &clip.top, &clip.right, &clip.bottom);

    List<Entry>& list = self->stack;
    int index = list.count;
    s64 amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    Entry& current = list.memory[index];
    current.panel = panel;
    current.x = _mm_cvtsi128_si32(_mm_cvtsi32_si128(pos.left - self->originX)) + inset.left;
    current.y = _mm_cvtsi128_si32(_mm_cvtsi32_si128(pos.top - self->originY)) + inset.top;
    current.left = clip.left - self->originX;
    current.top = clip.top - self->originY;
    current.right = clip.right - self->originX;
    current.bottom = clip.bottom - self->originY;

    self->x = current.x;
    self->y = current.y;
    g_Clip_167F50700.left = current.left;
    g_Clip_167F50700.top = current.top;
    g_Clip_167F50700.right = current.right;
    g_Clip_167F50700.bottom = current.bottom;
}
