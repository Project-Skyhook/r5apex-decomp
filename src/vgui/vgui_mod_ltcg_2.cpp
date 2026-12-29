// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zq2e_scalable_settings.cpp ---
namespace src_m0 {
// Source Engine vgui: vgui::ScalableImagePanel::ApplySettings implementation.

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct Color
{
    byte r, g, b, a;
};
struct Scheme
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual Color GetColor(const char*, Color) = 0;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
        void* reserved[5];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};
struct ScalableImage
{
    struct Methods
    {
        void* slots[26];
        int (*GetScheme)(ScalableImage*);
        bool (*IsProportional)(ScalableImage*);
        void* pad[44];
        void (*Invalidate)(ScalableImage*, bool, bool);
        void* pad2[166];
        void (*SetImage)(ScalableImage*, const char*);
    }* methods;
    byte reserved[0x274];
    int srcHeight, srcWidth, drawHeight, drawWidth;
    byte pad[0x14];
    char* colorName;
    Color color;
};
extern "C" SchemeManager* g_Scheme_14D40B3A8;
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void ApplyPanel_1404CA510(ScalableImage*, KeyValues*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}

// @decomp va=0x1404e2fc0 symbol=Scalable_ApplySettings_1404E2FC0 status=cleaned name=vgui::ScalableImagePanel::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Scalable_ApplySettings_1404E2FC0(ScalableImage* self, KeyValues* settings)
{
    ApplyPanel_1404CA510(self, settings);
    char* old = self->colorName;
    Memory()->Free(old);
    self->colorName = nullptr;
    const char* text = GetString_140474AE0(settings, "drawcolor", "");
    if (*text)
    {
        Color result;
        int r = 0, g = 0, b = 0, a = 255;
        int chars = static_cast<int>(strlen(text));
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        long long size = chars + 1LL;
        char* buffer = self->colorName = static_cast<char*>(g_pMemAlloc_14D40B538->Alloc(size));
        Strncpy_1411BD6D0(buffer, text, size);
        if (size > 0)
            buffer[_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(size))) - 1] = 0;
        if (Scan_1401DBD60(text, "%d %d %d %d", &r, &g, &b, &a) >= 3)
        {
            result.r = byte(r);
            result.g = byte(g);
            result.b = byte(b);
            result.a = byte(a);
            self->color = result;
        }
        else
        {
            SchemeManager* manager = g_Scheme_14D40B3A8;
            auto* scheme = manager->methods->GetScheme(manager, self->methods->GetScheme(self));
            result.r = result.g = result.b = result.a = 0;
            self->color = scheme->GetColor(text, result);
        }
    }
    auto* value = FindKey_1404744E0(settings, "src_corner_height", false);
    self->srcHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "src_corner_width", false);
    self->srcWidth = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_height", false);
    self->drawHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_width", false);
    self->drawWidth = value ? ReadInt(value) : 0;
    if (self->methods->IsProportional(self))
    {
        SchemeManager* manager = g_Scheme_14D40B3A8;
        self->drawHeight = manager->methods->Scale(manager, self->methods->GetScheme(self), self->drawHeight);
        manager = g_Scheme_14D40B3A8;
        self->drawWidth = manager->methods->Scale(manager, self->methods->GetScheme(self), self->drawWidth);
    }
    const char* image = GetString_140474AE0(settings, "image", "");
    self->methods->SetImage(self, image);
    self->methods->Invalidate(self, false, false);
}
} // namespace src_m0

// --- Merged from zq2e_scheme_font.cpp ---
namespace src_m1 {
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
struct Range {
    u16 alias, name;
    u16 size : 15;
    u16 bold : 1;
};
struct Surface {
    struct Methods {
        void* slots[8];
        int (*Size)(Surface*);
    }* methods;
};
struct Manager {
    struct Methods {
        void* slots[18];
        Surface* (*Get)(Manager*);
    }* methods;
};
extern "C" Manager manager_141F0ACB0;
extern "C" const char empty_141324120[];
struct Scheme;
extern "C" const char* Alias_140526F20(Scheme*, const char*, const char*, bool);
extern "C" void Assign_14047FE40(u16*, const char*);
struct Scheme {
    byte pad[0x30];
    const char* prefix;
    byte pad2[16];
    s64 length;
    byte pad3[0x58];
    Range* data;
    s64 capacity;
    s64 grow;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 6;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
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
        Range*& storage = data;
        if (storage)
            data = static_cast<Range*>(Memory()->Reallocate(storage, capacity * sizeof(Range)));
        else
        {
            size_t bytes = nNew * sizeof(Range);
            data = static_cast<Range*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x140525170 symbol=Scheme_AddFont_140525170 status=cleaned name=vgui::Scheme::AddFont subsys=vgui_and_input
extern "C" void Scheme_AddFont_140525170(Scheme* self, const char* name, bool bold)
{
    auto alias = Alias_140526F20(self, name, !self->length ? empty_141324120 : self->prefix, bold);
    auto surface = manager_141F0ACB0.methods->Get(&manager_141F0ACB0);
    auto size = surface->methods->Size(surface);
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    union { u64 slot; s64 signedSlot; };
    slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(index)));

    Range*& storage = self->data;
    *reinterpret_cast<int*>(&storage[slot]) = -1;
    Assign_14047FE40(&self->data[slot].alias, alias);
    Assign_14047FE40(&self->data[slot].name, name);
    self->data[slot].size = size;
    self->data[slot].bold = bold;
}
} // namespace src_m1

// --- Merged from zq2e_scheme_ranges.cpp ---
namespace src_m2 {
namespace {
template<class T> static FORCEINLINE T* Address(T* ptr)
{
    u64 address;
    _addcarry_u64(0, 0, u64(ptr), &address);
    return reinterpret_cast<T*>(address);
}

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
struct Range {
    u16 symbol;
    int low, high;
};
extern "C" void InitSymbols_14047FDC0();
extern "C" void* symbols_14D40E7D0;
extern "C" const char* String_14033D690(void*, u16*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Assign_14047FE40(u16*, const char*);
struct Ranges {
    byte pad[0xe0];
    Range* data;
    s64 capacity;
    s64 grow;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 3;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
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
        Range*& storage = data;
        if (storage)
            data = static_cast<Range*>(Memory()->Reallocate(storage, capacity * sizeof(Range)));
        else
        {
            size_t bytes = nNew * sizeof(Range);
            data = static_cast<Range*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x1405248f0 symbol=Ranges_Set_1405248F0 status=cleaned name=vgui::Ranges::SetRange subsys=vgui_and_input
extern "C" void Ranges_Set_1405248F0(Ranges* self, const char* name, int low, int high)
{
    for (int i = 0; i < self->count; ++i)
    {
        auto symbol = self->data[i].symbol;
        InitSymbols_14047FDC0();
        if (!Compare_140466D30(Address(String_14033D690(symbols_14D40E7D0, &symbol)), name))
        {
            self->data[i].low = low;
            self->data[i].high = high;
            return;
        }
    }
    _ReadWriteBarrier();
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    union { u64 slot; s64 signedSlot; };
    slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(index)));
    Range*& storage = self->data;
    storage[slot].symbol = 0xffff;
    Assign_14047FE40(&self->data[slot].symbol, name);
    self->data[slot].low = low;
    self->data[slot].high = high;
}
} // namespace src_m2

// --- Merged from zq2e_surface_shutdown.cpp ---
namespace src_m3 {
namespace
{
struct SymbolNode
{
    u16 left, right, parent, tag;
    unsigned stringIndex;
};
struct SymbolTable
{
    void* compare;
    SymbolNode* nodes;
    size_t capacity, growSize;
    u16 root, count, firstFree, lastAlloc;
    SymbolNode* elements;
    bool insensitive;
    u16 currentPool;
    void* poolBase;
    void** pools;
    size_t poolCapacity, poolGrow;
    int poolCount;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static DECOMP_NOINLINE SymbolTable* SymbolTable_Init_14047FFF0(SymbolTable* table, int, u16 initial, bool insensitive)
{
    table->nodes = nullptr;
    table->capacity = initial;
    table->growSize = 0;
    if (table->capacity)
    {
        size_t bytes = table->capacity * sizeof(SymbolNode);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        table->nodes = static_cast<SymbolNode*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, bytes));
    }
    table->root = 0xffff;
    table->count = 0;
    table->firstFree = 0xffff;
    table->lastAlloc = 0xffff;
    table->elements = table->nodes;
    table->insensitive = insensitive;
    table->currentPool = 0;
    table->poolBase = nullptr;
    table->pools = nullptr;
    table->poolCapacity = 0;
    table->poolGrow = 8;
    table->poolCount = 0;
    return table;
}

using SmallTree = ContainerPurge::Tree<u16>;
extern "C" void ResetPanelMap_14052CF00(SmallTree*);
struct Font
{
    struct Methods
    {
        void* slots[6];
        void (*Destroy)(Font*, int);
    }* methods;
};
struct FontEntry
{
    u16 left, right, parent, color;
    void* name;
    Font* font;
};
extern "C" FontEntry* Links_14052F460(SmallTree*, u16);
static FORCEINLINE u16 First(SmallTree* tree, u16 i)
{
    while (Links_14052F460(tree, i)->left != 0xffff)
        i = Links_14052F460(tree, i)->left;
    return i;
}

static FORCEINLINE u16 Next(SmallTree* tree, u16 i)
{
    if (Links_14052F460(tree, i)->right != 0xffff)
        return First(tree, Links_14052F460(tree, i)->right);
    u16 parent = Links_14052F460(tree, i)->parent;
    while (Links_14052F460(tree, Links_14052F460(tree, i)->parent)->right == i)
    {
        i = parent;
        if (i == 0xffff)
            break;
        parent = Links_14052F460(tree, i)->parent;
    }
    return parent;
}

struct Symbols
{
    SymbolTable table;
    void* lock;
    static FORCEINLINE void* operator new(size_t bytes)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, bytes);
    }
    FORCEINLINE Symbols()
    {
        SymbolTable_Init_14047FFF0(&table, 0, 32, false);
        lock = nullptr;
    }
};
struct Surface
{
    struct Table
    {
        void* pad[104];
        int (*Count)(Surface*);
        void* (*Item)(Surface*, int);
        void* gap[3];
        void (*Remove)(Surface*, void*);
    }* methods;
    byte pad[16];
    SmallTree panels;
    byte gap[0xe8];
    u16* fonts;
    size_t capacity, grow;
    int count;
};
extern "C" byte fontManager_1641E62C0[];
extern "C" void Shutdown_140532A30(void*);
extern "C" bool initialized_1696CC5C9;
extern "C" bool active_16721506E;
extern "C" Symbols* symbols_14D40E7D0;
extern "C" const char* String_14033D690(Symbols*, const u16*);
extern "C" __declspec(dllimport) int RemoveFontResourceA(const char*);
extern "C" __declspec(dllimport) void* GetModuleHandleA(const char*);
extern "C" __declspec(dllimport) int UnregisterClassA(const char*, void*);
}

// @decomp va=0x1405140E0 symbol=Surface_Shutdown_1405140E0 status=cleaned name=vgui::Surface::Shutdown subsys=vgui_and_input
extern "C" void Surface_Shutdown_1405140E0(Surface* self)
{
    auto tree = &self->panels;
    for (int i = First(tree, tree->root); i != 0xffff; i = Next(tree, u16(i)))
    {
        auto font = static_cast<FontEntry*>(self->panels.memory.data)[u16(i)].font;
        if (font)
            font->methods->Destroy(font, 1);
    }
    ResetPanelMap_14052CF00(tree);
    Shutdown_140532A30(fontManager_1641E62C0);
    for (int i = 0; i < self->count; ++i)
    {
        auto symbol = self->fonts[i];
        if (!initialized_1696CC5C9)
        {
            symbols_14D40E7D0 = new Symbols;
            initialized_1696CC5C9 = true;
        }
        RemoveFontResourceA(String_14033D690(symbols_14D40E7D0, &symbol));
    }
    int& count = self->count;
    count = 0;
    active_16721506E = false;
    while (self->methods->Count(self))
        self->methods->Remove(self, self->methods->Item(self, 0));
    UnregisterClassA("Surface", GetModuleHandleA(nullptr));
}

extern "C" __declspec(dllexport) void WinSurface_InitFontSymbols(SymbolTable* table, u16 size, bool insensitive)
{
    SymbolTable_Init_14047FFF0(table, 0, size, insensitive);
}
} // namespace src_m3

// --- Merged from zq2e_tick_signal.cpp ---
namespace src_m4 {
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
struct Clock {
    struct Table {
        void* a[6];
        int (*Time)(Clock*);
    }* methods;
};
extern "C" Clock clock_141F0AD10;
struct Client {
    struct Table {
        void* a[24];
        const char* (*Name)(Client*);
        const char* (*Class)(Client*);
    }* methods;
};
struct Panel {
    byte pad[0x40];
    Client* client;
};
struct Tick {
    Panel* panel;
    int interval;
    int next;
    char name[64];
};
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);
struct Timers {
    byte pad[0x68];
    Tick** data;
    s64 capacity;
    s64 grow;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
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
        Tick**& storage = data;
        if (storage)
            data = static_cast<Tick**>(Memory()->Reallocate(storage, capacity * sizeof(Tick*)));
        else
        {
            size_t bytes = nNew * sizeof(Tick*);
            data = static_cast<Tick**>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x140528860 symbol=AddTick_140528860 status=cleaned name=vgui::CVGui::AddTickSignal subsys=vgui_and_input
extern "C" void AddTick_140528860(Timers* self, Panel* panel, int interval)
{
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        union { Tick* tick; u64 address; };
        tick = self->data[i];
        if (tick->panel == panel)
        {
            tick->interval = interval;
            tick->next = clock_141F0AD10.methods->Time(&clock_141F0AD10) + tick->interval;
            return;
        }
    }
    auto tick = static_cast<Tick*>(Memory()->Allocate(sizeof(Tick)));
    tick->panel = panel;
    tick->interval = interval;
    tick->next = clock_141F0AD10.methods->Time(&clock_141F0AD10) + tick->interval;
    auto name = strlen(panel->client->methods->Name(panel->client)) ?
        panel->client->methods->Name(panel->client) : panel->client->methods->Class(panel->client);
    Copy_1411BD6D0(tick->name, name, _mm_cvtsi128_si64(_mm_cvtsi64_si128(sizeof(tick->name))));
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    self->data[index] = tick;
}
} // namespace src_m4

// --- Merged from zq2e_vgui_pool.cpp ---
namespace src_m5 {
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
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* AllocatorHandle(Allocator* allocator)
{
    return reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(allocator))));
}

struct Entry
{
    u16 flags;
    u16 type;
    void* value;
    u16 previous, next;
};
struct Pool
{
    Entry* data;
    s64 capacity;
    s64 grow;
    byte pad[0x38];
    u16 free, count;
    int allocated;
    Entry* entries;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nAllocationCount;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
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
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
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
        Allocator* allocator = g_MemAlloc_14D40B538;
        capacity = nNew;
        _ReadWriteBarrier();
        Entry* memory = data;
        if (memory)
        {
            allocator = AllocatorHandle(allocator);
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                nNew = capacity;
                memory = data;
                g_MemAlloc_14D40B538 = allocator;
            }
            data = static_cast<Entry*>(AllocatorHandle(allocator)->Reallocate(memory, nNew * sizeof(Entry)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            allocator = AllocatorHandle(allocator);
            if (!allocator)
                g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
            data = static_cast<Entry*>(allocator->Allocate(bytes));
        }
    }
};
}

extern "C" int full_1696CC5DC;
extern "C" int failed_1696CC5FC;

// @decomp va=0x140481a00 symbol=Pool_Allocate_140481A00 status=cleaned name=vgui::Pool::Allocate subsys=vgui_and_input
extern "C" u16 Pool_Allocate_140481A00(Pool* self)
{
    u16 index;
    if (self->free == 0xffff)
    {
        int next = self->allocated;
        if (u16(next) != next || u16(next) == 0xffff)
        {
            if (full_1696CC5DC < 10)
                ++full_1696CC5DC;
            return 0xffff;
        }
        if (self->allocated == self->capacity)
        {
            self->EnsureCapacity(self->capacity + 1);
            self->entries = self->data;
            if (self->allocated >= self->capacity)
            {
                if (failed_1696CC5FC < 10)
                    ++failed_1696CC5FC;
                return 0xffff;
            }
        }
        index = u16(self->allocated++);
    }
    else
    {
        index = self->free;
        self->free = self->data[self->free].next;
    }
    self->data[index].previous = index;
    _ReadWriteBarrier();
    self->data[index].next = index;
    ++self->count;
    _ReadWriteBarrier();
    auto& item = self->data[index];
    item.flags = 0;
    item.type = 1;
    item.value = nullptr;
    return index;
}
} // namespace src_m5

// --- Merged from zqsl_customfont.cpp ---
namespace src_m6 {
namespace
{
struct KeyValues
{
    byte prefix[3];
    byte low;
    byte pad[0x26];
    u16 high;
    KeyValues* next;
    KeyValues* child;
};
struct Scheme { byte reserved[0x50]; KeyValues* values; };
struct Surface
{
    struct Methods { void* gap[15]; void (*AddFont)(Surface*, const char*); }* methods;
};
struct Gui
{
    struct Methods { void* gap[18]; Surface* (*GetSurface)(Gui*); }* methods;
};
struct Symbols
{
    struct Methods { void* gap[4]; const char* (*Get)(Symbols*, int); }* methods;
};
extern "C" Gui g_Gui_141F0ACB0;
extern "C" Symbols g_Symbols_141F105C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void SetRange_1405248F0(Scheme*, const char*, int, int);
static FORCEINLINE void AddFont(const char* path)
{
    Surface* surface = g_Gui_141F0ACB0.methods->GetSurface(&g_Gui_141F0ACB0);
    surface->methods->AddFont(surface, path);
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareName(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x140524e40 symbol=LoadCustomFonts_140524E40 status=cleaned name=LoadCustomFonts subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LoadCustomFonts_140524E40(Scheme* self, const char* language)
{
    KeyValues* files = FindKey_1404744E0(self->values, "CustomFontFiles", true);
    if (!files)
        return;
    for (KeyValues* entry = files->child; entry; entry = entry->next)
    {
        const char* path = GetString_140474AE0(entry, nullptr, "");
        if (path && *path)
        {
            AddFont(path);
            continue;
        }
        int low = 0, high = 0;
        const char* name = nullptr;
        bool hasRange = false;
        for (KeyValues* key = entry->child; key; key = key->next)
        {
            const char* label = g_Symbols_141F105C0.methods->Get(&g_Symbols_141F105C0, key->low | (key->high << 8));
            if (!CompareName((const byte*)"font", (const byte*)label))
                path = GetString_140474AE0(key, nullptr, "");
            else if (!CompareName((const byte*)"name", (const byte*)label))
                name = GetString_140474AE0(key, nullptr, "");
            else if (!Compare_140466D30(language, label))
            {
                KeyValues* range = FindKey_1404744E0(key, "range", false);
                if (range)
                {
                    hasRange = true;
                    const char* value = GetString_140474AE0(range, nullptr, "");

                    Scan_1401DBD60((const char*)Cursor((const byte*)value), "%x %x", &low, &high);
                    if (low > high)
                    {
                        int temp = low;
                        low = high;
                        high = temp;
                    }
                }
            }
        }
        if (path && *path)
        {
            AddFont(path);
            if (hasRange)
                SetRange_1405248F0(self, name, low, high);
        }
    }
}
} // namespace src_m6

// --- Merged from zqsl_menukey.cpp ---
namespace src_m7 {
namespace
{
struct KeyValues;
struct Item { byte gap[0x338]; KeyValues* data; };
struct Node { Item* item; u64 links; };
struct Menu
{
    struct Methods
    {
        void* gap[248];
        void (*Activate)(Menu*, int);
        void* gap2[8];
        void (*Highlight)(Menu*, int);
    }* methods;
    byte pad[0x280];
    Node* nodes;
    byte gap[0x30];
    int* order;
    s64 capacity, grow;
    int count;
    byte gap2[0x3c];
    int active;
};
struct Localize
{
    struct Methods
    {
        void* reserved[14];
        int (*Convert)(Localize*, const wchar_t*, char*, int);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" int IsControl_1411BBDEC(wchar_t);
extern "C" void Panel_PostKeyTyped_1404C7820(Menu*, u16);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);

static FORCEINLINE int Upper(int ch)
{
    return unsigned(ch - 'a') <= 25 ? ch - 32 : ch;
}

static FORCEINLINE bool BeginsWith(const char* text, const char* prefix, size_t length)
{
    do
    {
        int x = *text++, y = *prefix++;
        --length;
        if (x != y)
        {
            x = Upper(x);
            y = Upper(y);
            if (x != y)
                return false;
        }
        if (!x)
            break;
    } while (length);
    return true;
}

static FORCEINLINE bool Matches(Menu* menu, int pos, const char* prefix)
{
    Item* item = menu->nodes[menu->order[pos]].item;
    return BeginsWith(GetString_140474AE0(item->data, "text", ""), prefix, 1);
}

static FORCEINLINE void Select(Menu* menu, int pos)
{
    menu->methods->Highlight(menu, menu->order[pos]);
    menu->methods->Activate(menu, menu->order[pos]);
}
}

// @decomp va=0x1404ba1c0 symbol=MenuKeyTyped_1404BA1C0 status=cleaned name=MenuKeyTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuKeyTyped_1404BA1C0(Menu* menu, wchar_t key)
{
    if (!IsControl_1411BBDEC(key))
    {
        wchar_t input[2] = {key, 0};
        char prefix[2];
        g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, input, prefix, 2);
        int active;
        for (active = 0; active < menu->count; ++active)
            if (menu->order[active] == menu->active)
                goto found;
        active = -1;
    found:

        int count;
        if (active >= 0 && active < (count = *static_cast<volatile int*>(&menu->count)))
        {
            ++active;
            for (int i = active; i != count; ++i)
            {
                if (Matches(menu, i, prefix))
                {
                    Select(menu, i);
                    return;
                }
                count = *static_cast<volatile int*>(&menu->count);
            }
        }
        else
            count = *static_cast<volatile int*>(&menu->count);
        for (int i = 0; i < count && i != active; ++i)
        {
            if (Matches(menu, i, prefix))
            {
                Select(menu, i);
                return;
            }

            count = menu->count;
        }
    }
    else
        Panel_PostKeyTyped_1404C7820(menu, key);
}
} // namespace src_m7
