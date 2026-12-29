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
template<class T>
struct alignas(16) Vector {
    T* data;
    s64 capacity, grow;
    int size;
    FORCEINLINE void Init()
    {
        _mm_store_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
        grow = 0;
        size = 0;
    }
    FORCEINLINE void EnsureCapacity(int num)
    {
        if (capacity >= num)
            return;
        if (grow < 0)
            Warning_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", s64(num), capacity);
        capacity = num;
        if (data)
            data = static_cast<T*>(Memory()->Reallocate(data, capacity * sizeof(T)));
        else
        {
            size_t bytes = capacity * sizeof(T);
            data = static_cast<T*>(Memory()->Allocate(bytes));
        }
    }
};
struct Font {
    byte data[48];
};
struct Manager {
    Vector<Font> fonts;
    Vector<void*> maps;
    byte pad[0x40];
    Vector<void*> extra;
};
extern "C" Manager manager_1641E62C0;
extern "C" void Build_140533470(Manager*);
extern "C" char* Locale_1411C2D44(int, const char*);
}

// @decomp va=0x140532800 symbol=Manager_Init_140532800 status=cleaned name=vgui::FontManager::Init subsys=vgui_and_input
extern "C" Manager* Manager_Init_140532800()
{
    auto& self = manager_1641E62C0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&self.fonts), _mm_set_epi64x(128, 0));
    self.fonts.grow = 64;
    self.fonts.data = static_cast<Font*>(Memory()->Allocate(128 * sizeof(Font)));
    self.fonts.size = 0;
    self.maps.Init();
    self.extra.Init();
    self.fonts.EnsureCapacity(100);
    Build_140533470(&self);
    self.maps.EnsureCapacity(100);
    Locale_1411C2D44(2, "");
    Locale_1411C2D44(5, "");
    Locale_1411C2D44(1, "");
    Locale_1411C2D44(3, "");
    return &self;
}
