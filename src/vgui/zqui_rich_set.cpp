// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
extern "C" void Warning_140464C60(const char*, ...);
struct Vector;
extern "C" void Grow_1403A6E30(Vector*, int);
struct Vector {
    FORCEINLINE void Append(const wchar_t& ch)
    {
        int index = size;
        Grow_1403A6E30(this, 1);
        data[index] = ch;
    }
    wchar_t* data;
    s64 capacity, grow;
    int size;
    FORCEINLINE void EnsureCapacity(int num)
    {
        if (capacity >= num)
            return;
        if (grow < 0)
            Warning_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", s64(num), capacity);
        capacity = num;
        if (data)
            data = static_cast<wchar_t*>(Memory()->Reallocate(data, capacity * sizeof(wchar_t)));
        else
        {
            size_t bytes = capacity * sizeof(wchar_t);
            data = static_cast<wchar_t*>(Memory()->Allocate(bytes));
        }
    }
};
struct RichText {
    struct Table {
        void* a[72];
        void (*Invalidate)(RichText*, bool, bool);
        void* b[180];
        void (*Refresh)(RichText*);
        void* c[7];
        void (*Reset)(RichText*);
        void* d[37];
        void (*Rebuild)(RichText*);
    }* methods;
    byte pad[0xd8];
    volatile unsigned color;
    byte rest[0x1ac];
    Vector text, lines, formats;
};
struct Format {
    unsigned color;
    int index;
    float start;
    float duration;
    void* data;
    int flags;
};
extern "C" void AddFormat_1404E1AF0(Vector*, Format*);
extern "C" void Grow_1403A6E30(Vector*, int);
}

// @decomp va=0x1404db1a0 symbol=RichText_Set_1404DB1A0 status=cleaned name=vgui::RichText::SetText subsys=vgui_and_input
extern "C" void RichText_Set_1404DB1A0(RichText* self, const wchar_t* text)
{
    {
        Format format;
        const float duration = -1.0f;
        *reinterpret_cast<volatile int*>(&self->formats.size) = 0;
        format.duration = duration;
        format.start = 0.0f;
        format.color = self->color;
        format.index = 0;
        format.flags = 0;
        AddFormat_1404E1AF0(&self->formats, &format);
    }
    self->text.size = 0;
    if (text && *text)
    {
        s64 length = wcslen(text) + 1;
        self->text.EnsureCapacity(int(length));
        for (s64 i = 0; i < length; ++i)
        {
            self->text.Append(text[i]);
        }
    }
    self->methods->Reset(self);
    self->methods->Refresh(self);
    self->methods->Rebuild(self);
    self->methods->Invalidate(self, false, false);
}
