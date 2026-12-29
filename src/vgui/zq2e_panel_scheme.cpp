// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
template<class T>
struct List {
    T* data = nullptr;
    s64 capacity = 0;
    int count = 0;
    FORCEINLINE ~List()
    {
        if (data)
            Memory()->Free(data);
    }
    FORCEINLINE void Append(const T& value)
    {
        int index = count;
        s64 needed = count + 1;
        if (needed - capacity > 0)
        {
            s64 previous = capacity;
            if (!previous)
                previous = 32 / sizeof(T);
            while (previous < needed)
                previous *= 2;
            capacity = previous;
            if (capacity < needed)
            {
                if (capacity == 0 && needed < 0)
                    capacity = -1;
                else
                    while (capacity < needed)
                        capacity = (capacity + needed) / 2;
            }
            if (data)
                data = static_cast<T*>(Memory()->Reallocate(data, capacity * sizeof(T)));
            else
            {
                size_t bytes = capacity * sizeof(T);
                data = static_cast<T*>(Memory()->Allocate(bytes));
            }
        }
        ++count;
        data[index] = value;
    }
};
struct Symbol {
    u16 index;
    FORCEINLINE const char* String() const;
};
struct Entry {
    u16 links[4];
    u16 pool, offset;
};
extern "C" Entry* entries_141F0A878;
extern "C" char** buffers_141F0A8B0;
FORCEINLINE const char* Symbol::String() const
{
    if (index == 0xffff)
        return "";
    const auto& entry = entries_141F0A878[index];
    return buffers_141F0A8B0[entry.pool] + 18 + entry.offset;
}
struct Scheme {
    struct Methods {
        void* slots[5];
        int* (*Color)(Scheme*, int*, const char*, int);
    }* methods;
};
struct Manager {
    struct Methods {
        void* slots[9];
        Scheme* (*Lookup)(Manager*, int);
    }* methods;
};
struct Color {
    const char* name;
    int* value;
    int overrideValue;
    Symbol key;
    bool changed;
};
struct Panel {
    struct Methods {
        void* slots[26];
        int (*SchemeID)(Panel*);
        void* pad[8];
        void* (*Get)(Panel*);
        void* next[58];
        void (*Apply)(Panel*, Scheme*);
    }* methods;
    byte pad[0x90];
    u32 flags;
    byte space[0x24];
    Color* colors;
    byte data[16];
    int count;
};
static FORCEINLINE Color& ColorAt(Panel* panel, int offset)
{
    return *reinterpret_cast<Color*>(offset + u64(panel->colors));
}

extern "C" Manager* schemes_14D40B3A8;
extern "C" void Update_1404CF5C0(Panel*, void*);
extern "C" void Panel_UpdateSibling_1404C9710(Panel*);
}

// @decomp va=0x1404c9a80 symbol=Panel_ApplyScheme_1404C9A80 status=cleaned name=vgui::Panel::PerformApplySchemeSettings subsys=vgui_and_input
extern "C" void Panel_ApplyScheme_1404C9A80(Panel* self)
{
    if (byte(self->flags >> 9) & 1)
        Update_1404CF5C0(self, self->methods->Get(self));
    if (!(byte(self->flags >> 8) & 1))
        return;
    auto manager = schemes_14D40B3A8;
    auto scheme = manager->methods->Lookup(manager, self->methods->SchemeID(self));

    List<int> saved;
    for (int i = 0, offset = 0; i < self->count; ++i, offset += sizeof(Color))
        saved.Append(*ColorAt(self, offset).value);

    self->methods->Apply(self, scheme);

    for (int i = 0, offset = 0; i < self->count; ++i, offset += sizeof(Color))
    {
        auto& color = ColorAt(self, offset);
        if (ColorAt(self, offset).changed)
        {
            int result;
            unsigned resolved;
            if (color.key.index != 0xffff)
            {
                resolved = _mm_cvtsi128_si32(_mm_cvtsi32_si128(
                    *scheme->methods->Color(scheme, &result, color.key.String(), *color.value)));
            }
            else
            {
                resolved = color.overrideValue;
            }
            u64 address;
            _addcarry_u64(0, 0, u64(color.value), &address);
            *reinterpret_cast<int*>(address) = _mm_cvtsi128_si32(_mm_cvtsi32_si128(resolved));
        }
    }
    for (int i = 0, offset = 0; i < self->count; ++i, offset += sizeof(Color))
        if (ColorAt(self, offset).changed)
            *ColorAt(self, offset).value = saved.data[i];

    Panel_UpdateSibling_1404C9710(self);
}
