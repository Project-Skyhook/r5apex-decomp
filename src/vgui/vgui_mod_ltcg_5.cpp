// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

// --- Merged from zqui_rich_set.cpp ---
namespace src_m0 {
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
} // namespace src_m0

// --- Merged from zqui_scalable_border.cpp ---
namespace src_m1 {
// Source Engine vgui: vgui::ScalableImageBorder::ApplySchemeSettings implementation.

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

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}


struct Surface
{
    struct Methods
    {
        void* slots[40];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* unused[3];
        void (*GetTextureSize)(Surface*, int, int&, int&);
    }* methods;
};

struct Color
{
    byte r, g, b, a;
    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Scheme
{
    struct Methods
    {
        void* slots[5];
        Color* (*GetColor)(Scheme*, Color*, const char*, Color);
    }* methods;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[11];
        int (*Scale)(SchemeManager*, int);
    }* methods;
};
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;

struct ScalableImageBorder
{
    byte reserved[0x20];
    int backgroundType;
    int sourceHeight, sourceWidth;
    int drawHeight, drawWidth;
    int texture;
    float u, v;
    char* image;
    bool paintFirst;
    Color color;
};

extern "C" Surface* g_Surface_14D410958;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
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


// @decomp va=0x140522750 symbol=ScalableImageBorder_ApplyScheme_140522750 status=cleaned name=ScalableImageBorder::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScalableImageBorder_ApplyScheme_140522750(ScalableImageBorder* self, Scheme* scheme, KeyValues* settings)
{
    KeyValues* value = FindKey_1404744E0(settings, "backgroundtype", false);
    self->backgroundType = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "src_corner_height", false);
    self->sourceHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "src_corner_width", false);
    self->sourceWidth = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_height", false);
    self->drawHeight = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "draw_corner_width", false);
    self->drawWidth = value ? ReadInt(value) : 0;
    self->drawHeight = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, self->drawHeight);
    self->drawWidth = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, self->drawWidth);
    const char* name = GetString_140474AE0(settings, "image", "");
    char* old = self->image;
    if (old)
    {
        Memory()->Free(old);
        self->image = nullptr;
        old = nullptr;
    }
    union { int width; Color color; };
    if (*name)
    {
        int size = static_cast<int>(strlen(name)) + 1;
        Memory()->Free(old);
        self->image = static_cast<char*>(Memory()->Alloc(size));
        Format_14047CBE0(self->image, size, "%s", name);
        g_Surface_14D410958->methods->SetTextureFile(g_Surface_14D410958, self->texture, self->image, 1, false);
        int height;
        g_Surface_14D410958->methods->GetTextureSize(g_Surface_14D410958, self->texture, width, height);
        self->u = width > 0 ? float(self->sourceWidth) / float(width) : 0.f;
        self->v = height > 0 ? float(self->sourceHeight) / float(height) : 0.f;
    }
    value = FindKey_1404744E0(settings, "paintfirst", false);
    self->paintFirst = (value ? ReadInt(value) : 1) != 0;
    const char* colorName = GetString_140474AE0(settings, "color", nullptr);
    if (colorName && *colorName)
    {
        color.r = 255; color.g = 255; color.b = 255; color.a = 255;
        self->color = *scheme->methods->GetColor(scheme, &color, colorName, color);
    }
    else
    {
        color.r = 255; color.g = 255; color.b = 255; color.a = 255;
        self->color = color;
    }
}
} // namespace src_m1

// --- Merged from zqui_scheme_node.cpp ---
namespace src_m2 {
// VGUI: allocates and initializes a red-black tree record, growing pool storage when empty.

namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Node
{
    u16 left, right, parent, color;
    int id, padding;
    u64 data[7];
};
struct Tree
{
    u64 reserved;
    Node* memory;
    s64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAllocated;
    Node* nodes;

    FORCEINLINE void Grow()
    {
        s64 grow = growSize;
        if (grow < 0)
            return;
        s64 requested = capacity + 1;
        s64 count = capacity;
        if (grow)
        {
            s64 current = requested - 1;
            count = current - current % grow + grow;
        }
        else
        {
            if (!count)
                count = 1;
            while (count < requested)
                count *= 2;
        }
        if (u16(count) < requested)
        {
            if (u16(count) == 0 && requested <= 0xffff)
                --count;
            else
            {
                if (u16(requested) != requested)
                    return;
                while (u16(count) < requested)
                    count = (count + requested) / 2;
            }
        }
        capacity = count;
        if (memory)
        {
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Reallocate(memory, capacity * sizeof(Node)));
        }
        else
        {
            size_t bytes = count * sizeof(Node);
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Allocate(bytes));
        }
    }

    struct Iterator
    {
        u16 index;
        FORCEINLINE Iterator(u16 value) : index(value) {}
    };
    FORCEINLINE bool IsValid(const Iterator& it) const
    {
        return it.index < u16(capacity);
    }
    FORCEINLINE Iterator After(const Iterator& it) const
    {
        u16 index = it.index;
        ++index;
        return IsValid(index) ? Iterator(index) : Iterator(0xffff);
    }
    FORCEINLINE Iterator First() const
    {
        return IsValid(0) ? Iterator(0) : Iterator(0xffff);
    }
    FORCEINLINE Iterator NextIndex() const
    {
        return IsValid(lastAllocated) ? After(lastAllocated) : First();
    }
};
}

// @decomp va=0x14052ea30 symbol=AllocateTreeRecord_14052EA30 status=cleaned name=AllocateTreeRecord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_14052EA30(Tree* tree)
{
    u16 index;
    if (tree->firstFree == 0xffffu)
    {
        Tree::Iterator next = tree->NextIndex();
        if (!tree->IsValid(next))
        {
            tree->Grow();
            next = tree->NextIndex();
        }
        tree->lastAllocated = next.index;
        index = tree->lastAllocated;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }

    const size_t offset = static_cast<size_t>(index) * sizeof(Node);
    _ReadWriteBarrier();
    byte* storage = reinterpret_cast<byte*>(tree->memory);
    Node& node = *reinterpret_cast<Node*>(storage + offset);
    node.id = 0;
    node.padding = 0;
    node.data[0] = 0;
    node.data[1] = 0;
    node.data[2] = 0;
    node.data[3] = 0;
    node.data[4] = 0;
    node.data[5] = 0;
    node.data[6] = 0;
    tree->nodes = tree->memory;
    return index;
}
} // namespace src_m2

// --- Merged from zqui_section_layout.cpp ---
namespace src_m3 {
namespace
{
struct Item;
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* pad[37];
        void (*Show)(Panel*, bool);
        bool (*Visible)(Panel*);
        void* gap[200];
        int (*Value)(Panel*);
        void* gap2[14];
        int (*Font)(Panel*);
    }* methods;
};
struct Section
{
    int id;
    bool always;
    Panel* header;
    byte pad[40];
};
struct Menu
{
    struct Table
    {
        void* (*Handle)(Menu*);
        void* pad[257];
        int (*Count)(Menu*, int);
        void* gap[3];
        int (*Width)(Menu*, int, int);
    }* methods;
    byte pad[0x274];
    int spacing;
    byte gap[0x18];
    Section* sections;
    s64 capacity, growth;
    int count;
    byte gap2[0x74];
    Item** items;
    s64 itemCapacity, itemGrowth;
    int itemCount;
    s64 edit;
    int editRow, editColumn;
    int unused, rowHeight;
    Panel* scroll;
    byte gap3[12];
    bool headers;
};
struct Image
{
    struct Table
    {
        void* pad[2];
        void (*Size)(Image*, int&, int&);
    }* methods;
};
struct Item
{
    struct Table
    {
        void* (*Handle)(Item*);
        void* pad[46];
        void* (*Parent)(Item*);
        void* gap[22];
        bool (*Focused)(Item*);
        void* gap2[192];
        Image* (*GetImage)(Item*, int);
    }* methods;
    byte pad[0xdc];
    u32 background;
    byte gap[0x238];
    Menu* menu;
    int row, id;
    byte gap2[0x24];
    u32 focus, normal, selected, inactive;
    byte gap3[0x24];
    bool armed;
    byte gap4[2];
    bool play;
    int last;
    byte mask;

    FORCEINLINE void Bounds(int column, int& x, int& width)
    {
        x = 0;
        width = 0;
        int spacing = menu->spacing;
        int count = menu->methods->Count(menu, id);
        for (int i = 0; i < count; ++i)
        {
            int fixed = menu->methods->Width(menu, id, i);
            auto image = methods->GetImage(this, i);
            if (image)
            {
                int w, h;
                image->methods->Size(image, w, h);
                if (fixed >= 0)
                    w = fixed;
                if (i == column)
                {
                    width = w;
                    break;
                }
                x += w + spacing;
            }
        }
    }
};
struct KeyValues;
struct Panels
{
    struct Table
    {
        void* pad[2];
        void (*Position)(Panels*, void*, int, int);
        void* gap[8];
        void (*Resize)(Panels*, void*, int, int);
        void (*Size)(Panels*, void*, int&, int&);
        void* gap2[65];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* pad[88];
        int (*Height)(Surface*, int);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
struct VGui
{
    struct Table
    {
        void* pad[19];
        void* (*Handle)(VGui*, s64);
        void* gap[3];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" Panels* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = vgui_14D40B3C0->methods->Handle(vgui_14D40B3C0, id);
        if (handle)
            return panels_14D40B358->methods->Resolve(panels_14D40B358, handle, module_167F4FAF0);
    }
    return nullptr;
}


template<class T>
static FORCEINLINE void Place(T* panel, int x, int y, int width, int height)
{
    auto panels = panels_14D40B358;
    panels->methods->Position(panels, panel->methods->Handle(panel), x, y);
    panels = panels_14D40B358;
    panels->methods->Resize(panels, panel->methods->Handle(panel), width, height);
}
}

// @decomp va=0x1404E8B50 symbol=Section_Layout_1404E8B50 status=cleaned name=vgui::SectionedListPanel::LayoutPanels subsys=vgui_and_input
extern "C" void Section_Layout_1404E8B50(Menu* self, int& total)
{
    int font = 0;
    if (self->count)
    {
        auto header = self->sections->header;
        font = header->methods->Font(header);
    }
    int headerHeight = font ? surface_14D40B3B0->methods->Height(surface_14D40B3B0, font) + 7 : 20;
    int width;
    {
        int w, h;
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, self->methods->Handle(self), w, h);
        width = w - 10;
    }
    int y = 5;
    if (self->scroll->methods->Visible(self->scroll))
    {
        y -= self->scroll->methods->Value(self->scroll);
        auto scroll = self->scroll;
        int sw, sh;
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, scroll->methods->Handle(scroll), sw, sh);
        width -= sw;
    }
    for (int n = 0; n < self->count; ++n)
    {
        auto& section = self->sections[n];
        int first = -1, last = -1;
        for (int i = 0; i < self->itemCount; ++i)
        {
            if (self->items[i]->id == section.id)
            {
                if (first == -1)
                    first = i;
                last = i;
            }
        }
        if (first == -1 && !section.always)
        {
            auto header = section.header;
            header->methods->Show(header, false);
            continue;
        }
        if (self->headers)
        {
            Place(section.header, 5, y, width, headerHeight);
            section.header->methods->Show(section.header, true);
            y += headerHeight;
        }
        else
            section.header->methods->Show(section.header, false);
        if (first != -1 || !section.always)
        {
            for (int i = first; i <= last; ++i)
            {
                auto item = self->items[i];
                Place(item, 5, y, width, self->rowHeight);
                if (Resolve(self->edit) && self->editRow == item->row)
                {
                    int offset, span;
                    item->Bounds(self->editColumn, offset, span);
                    Place(Resolve(self->edit), self->spacing + offset, y, span, self->rowHeight);
                }
                y += self->rowHeight + self->spacing;
            }
        }
        y += 8;
    }
    total = y;
    if (self->scroll->methods->Visible(self->scroll))
        total += self->scroll->methods->Value(self->scroll);
}
} // namespace src_m3

// --- Merged from zqui_tree20.cpp ---
namespace src_m4 {
namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Node
{
    u16 left, right, parent, color;
    int key;
    int image;
    u16 column;
    u16 reserved;
};
struct Tree
{
    u64 reserved;
    Node* memory;
    s64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAllocated;
    Node* nodes;

    FORCEINLINE void Grow()
    {
        s64 grow = growSize;
        if (grow < 0)
            return;
        s64 requested = capacity + 1;
        s64 count = capacity;
        if (grow)
        {
            s64 current = requested - 1;
            count = current - current % grow + grow;
        }
        else
        {
            if (!count)
                count = 2;
            while (count < requested)
                count *= 2;
        }
        if (u16(count) < requested)
        {
            if (u16(count) == 0 && requested <= 0xffff)
                --count;
            else
            {
                if (u16(requested) != requested)
                    return;
                while (u16(count) < requested)
                    count = (count + requested) / 2;
            }
        }
        capacity = count;
        if (memory)
        {
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Reallocate(memory, capacity * sizeof(Node)));
        }
        else
        {
            size_t bytes = count * sizeof(Node);
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Allocate(bytes));
        }
    }

    struct Iterator
    {
        u16 index;
        FORCEINLINE Iterator(u16 value) : index(value) {}
    };
    FORCEINLINE bool IsValid(const Iterator& it) const
    {
        return it.index < u16(capacity);
    }
    FORCEINLINE Iterator After(const Iterator& it) const
    {
        u16 index = it.index;
        ++index;
        return IsValid(index) ? Iterator(index) : Iterator(0xffff);
    }
    FORCEINLINE Iterator First() const
    {
        return IsValid(0) ? Iterator(0) : Iterator(0xffff);
    }
    FORCEINLINE Iterator NextIndex() const
    {
        return IsValid(lastAllocated) ? After(lastAllocated) : First();
    }
};
}

// @decomp va=0x14049d390 symbol=AllocateTreeRecord_14049D390 status=cleaned name=AllocateTreeRecord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_14049D390(Tree* tree)
{
    u16 index;
    if (tree->firstFree == 0xffffu)
    {
        Tree::Iterator next = tree->NextIndex();
        if (!tree->IsValid(next))
        {
            tree->Grow();
            next = tree->NextIndex();
        }
        tree->lastAllocated = next.index;
        index = tree->lastAllocated;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    auto& node = tree->memory[index];
    node.image = -1;
    node.column = 0xffff;
    tree->nodes = tree->memory;
    return index;
}
} // namespace src_m4

// --- Merged from zqui_tree_node.cpp ---
namespace src_m5 {
namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    alignas(16) PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = 1;
    message.type1 = 7;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Panels
{
    struct Table
    {
        void* slots[2];
        void (*Pos)(Panels*, void*, int, int);
    }* methods;
};
extern "C" const char* ClassName_1405049C0();
static bool g_MessagesRegistered_1696CCC18;
static bool g_AnimationsRegistered_1696CCC1F;
static bool g_VariablesRegistered_1696CCC19;
extern "C" const char* ClassName_140504850();
static bool g_MessagesRegistered_1696CCC09;
static bool g_AnimationsRegistered_1696CCC10;
static bool g_VariablesRegistered_1696CCC20;

struct TreeView { byte reserved[0x27c]; signed char flags; };
struct TreeNode;
struct Input { byte reserved[0x78]; bool enabled; };
struct Control
{
    struct Table
    {
        void* (*Handle)(Control*);
        void (*Position)(Control*, int, int);
        void* reserved[52];
        void (*SetTarget)(Control*, TreeNode*);
        void* reserved2[104];
        void (*Drop)(Control*, bool, float);
        void* reserved3[125];
        void (*Editable)(Control*, bool);
        void* reserved4[4];
        void (*Multiline)(Control*, bool);
    }* methods;
    byte pad[0x28];
    Input* input;
};
struct DropPanel : Control
{
    byte reserved[0x244];
    int id;
    TreeView* tree;
};
struct TreeNode
{
    void* methods;
    byte reserved[0x274];
    int id;
    byte gap[8];
    void* data;
    void* children;
    s64 capacity, grow;
    int count;
    int pad;
    bool expanded;
    int imageIndex, selectedIndex;
    Control* text;
    Control* plus;
    Control* image;
    DropPanel* drop;
    TreeView* tree;
    int depth;
    byte flags;
};
extern "C" void Panel_Init_1404C1920(void*, void*, const char*);
extern "C" byte methods_141390908;
extern "C" Control::Table image_1413910B0, drop_141391858;
extern "C" Panels* g_Panels_14D40B358;
extern "C" Control* InitPlus_1404FE4C0(void*, const char*);
extern "C" void InitImage_1404A9110(Control*, TreeNode*, const char*);
static bool g_LabelChanged_1696CCC1D;
extern "C" void LabelChanged_1404BB48C();

static FORCEINLINE void SetPos(Control* control, int x, int y)
{
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->Pos(panels, control->methods->Handle(control), x, y);
}
struct NodeText;

struct InputState
{
    bool enabled;
    byte mode;
    bool restricted;
    byte attributes[0x55];
    bool active;
    int offset;
};

struct NodeText
{
    struct Methods
    {
        void* reserved[208];
        void (*UpdateText)(NodeText*, int, int, int);
    }* methods;
    byte base[0x28];
    InputState* input;
    byte panel[0x60];
    unsigned flags;
    byte entryData[0x6d0];
    bool readOnly;
    byte storage[3];
    u64 ranges[4];
    bool state;
    bool selecting;
    bool cancelSelection;
    bool editPending;
    int line;
    int itemId;
    void* tree;
};

extern "C" void HandleTextChanged_1402CF9E8();
extern "C" void TextEntry_Construct_1404EF2C0(NodeText*, void*, const char*);
extern "C" void AddActionSignalTarget_1404C8680(NodeText*, NodeText*);
extern "C" const char* CreateTreeNodeText_140503930();
extern "C" NodeText::Methods g_TreeNodeTextMethods_141392758;
static bool g_MessagesRegistered_1696CCC1A;
static bool g_AnimationsRegistered_1696CCC21;
static bool g_VariablesRegistered_1696CCC11;
static bool g_TextChangedRegistered_1696CCC1E;
}

static DECOMP_NOINLINE NodeText* InitTreeNodeText_140503940(NodeText* self, void* parent, const char*, int itemId, void* tree)
{
    TextEntry_Construct_1404EF2C0(self, parent, "TreeNodeText");
    self->methods = &g_TreeNodeTextMethods_141392758;

    if (!g_MessagesRegistered_1696CCC1A)
    {
        g_MessagesRegistered_1696CCC1A = true;
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNodeText");
        map->className = CreateTreeNodeText_140503930;
        map->base = FindMessages_1404D4190(GetMessages_1404D4770(), "TextEntry");
    }

    if (!g_AnimationsRegistered_1696CCC21)
    {
        g_AnimationsRegistered_1696CCC21 = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeNodeText");
        map->className = CreateTreeNodeText_140503930;
        map->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "TextEntry");
    }

    if (!g_VariablesRegistered_1696CCC11)
    {
        g_VariablesRegistered_1696CCC11 = true;
        auto map = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeNodeText");
        map->className = CreateTreeNodeText_140503930;
        map->base = FindVariables_1404D4540(GetVariables_1404D4800(), "TextEntry");
    }

    if (!g_TextChangedRegistered_1696CCC1E)
    {
        g_TextChangedRegistered_1696CCC1E = true;
        PanelMethod handler = { HandleTextChanged_1402CF9E8, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNodeText");
        alignas(16) PanelMessage message;
        message.name = "TextChanged";
        message.method = handler;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(map, &message);
    }

    self->ranges[0] = 0;
    self->ranges[1] = 0;
    self->ranges[2] = 0;
    self->ranges[3] = 0;
    self->tree = tree;
    self->itemId = itemId;
    self->readOnly = false;
    self->state = false;
    if (self->input->restricted)
        self->methods->UpdateText(self, 0, -1, 0);
    self->input->enabled = false;
    self->input->active = false;
    self->input->offset = 0;
    AddActionSignalTarget_1404C8680(self, self);
    self->flags |= 0x400;
    self->line = 0;
    self->selecting = true;
    self->cancelSelection = false;
    self->editPending = false;
    return self;
}

// @decomp va=0x1405049D0 symbol=TreeNode_Init_1405049D0 status=cleaned name=vgui::TreeNode::TreeNode subsys=vgui_and_input
extern "C" TreeNode* TreeNode_Init_1405049D0(TreeNode* self, void* parent, int id, TreeView* tree)
{
    Panel_Init_1404C1920(self, parent, "TreeNode");
    self->methods = &methods_141390908;
    if (!g_MessagesRegistered_1696CCC18)
    {
        g_MessagesRegistered_1696CCC18 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNode");
        entry->className = ClassName_1405049C0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCC1F)
    {
        g_AnimationsRegistered_1696CCC1F = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeNode");
        entry->className = ClassName_1405049C0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCC19)
    {
        g_VariablesRegistered_1696CCC19 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeNode");
        entry->className = ClassName_1405049C0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_LabelChanged_1696CCC1D, "TreeNode", "LabelChanged", LabelChanged_1404BB48C);
    auto allocator = g_MemAlloc_14D40B538;
    self->id = id;
    self->children = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    _WriteBarrier();
    self->flags &= ~2;
    self->drop = nullptr;
    self->depth = 0;
    self->data = nullptr;
    self->tree = tree;
    self->imageIndex = 0;
    self->selectedIndex = 0;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    auto memory = allocator->Allocate(0x3c0);
    auto plus = memory ? InitPlus_1404FE4C0(memory, "+") : nullptr;
    self->plus = plus;
    plus->methods->Position(plus, 3, 1);

    auto image = static_cast<Control*>(Memory()->Allocate(0x2d8));
    if (image)
    {
        InitImage_1404A9110(image, self, "TreeImage");
        image->methods = &image_1413910B0;
        _ReadWriteBarrier();
        auto input = reinterpret_cast<Input*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)image->input)));
        input->enabled = true;
    }
    else
        image = nullptr;
    self->image = image;
    SetPos(image, 20, 3);
    memory = Memory()->Allocate(0x7a8);
    auto text = memory ? reinterpret_cast<Control*>(InitTreeNodeText_140503940(static_cast<NodeText*>(memory), self, "TreeNodeText", self->id, tree)) : nullptr;
    self->text = text;
    text->methods->Multiline(text, false);
    self->text->methods->Editable(self->text, false);
    SetPos(self->text, 40, 0);
    self->text->methods->SetTarget(self->text, self);
    if (tree->flags < 0)
    {
        auto drop = static_cast<DropPanel*>(Memory()->Allocate(0x288));
        if (drop)
        {
            Panel_Init_1404C1920(drop, self, "TreeNodeDropPanel");
            drop->methods = &drop_141391858;
            if (!g_MessagesRegistered_1696CCC09)
            {
                g_MessagesRegistered_1696CCC09 = true;
                auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNodeDropPanel");
                entry->className = ClassName_140504850;
                entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
            }

            if (!g_AnimationsRegistered_1696CCC10)
            {
                g_AnimationsRegistered_1696CCC10 = true;
                auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeNodeDropPanel");
                entry->className = ClassName_140504850;
                entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
            }

            if (!g_VariablesRegistered_1696CCC20)
            {
                g_VariablesRegistered_1696CCC20 = true;
                auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeNodeDropPanel");
                entry->className = ClassName_140504850;
                entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
            }

            drop->id = id;
            drop->tree = tree;
        }
        else
            drop = nullptr;
        self->drop = drop;
        SetPos(drop, 0, 0);
        self->drop->methods->Drop(self->drop, true, 0.0f);
    }
    self->flags &= ~1;
    self->expanded = false;
    return self;
}
} // namespace src_m5

// --- Merged from zqui_vpanel_back.cpp ---
namespace src_m6 {
namespace
{
struct VPanel;
struct Client {
    struct Table {
        void* pad[10];
        void (*ChildAdded)(Client*, VPanel*);
    }* methods;
};
struct Vector;
extern "C" void Grow_1401EE690(Vector*, int);
struct Vector {
    VPanel** data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Set(int index, VPanel* panel)
    {
        int required = index + 1;
        int oldCount = count;
        if (oldCount < required) {
            int extra = required - oldCount;
            if (extra) {
                Grow_1401EE690(this, extra);
                s64 moved = _mm_cvtsi128_si32(_mm_cvtsi32_si128(count - oldCount)) - extra;
                if (moved > 0 && extra > 0)
                    memmove(data + required, data + oldCount, moved * sizeof(VPanel*));
            }
        }
        data[index] = panel;
    }
    FORCEINLINE void Remove(VPanel* id)
    {
        int index = -1;
        for (int i = 0; i < count; ++i)
        {
            if (data[i] == id)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            int n = count;
            s64 move = n - index - 1;
            if (move > 0)
            {
                memmove(&data[index], &data[index + 1], move * sizeof(VPanel*));
                n = count;
            }
            count = n - 1;
        }
    }
};
struct VPanelMethods {
    void* slots[23];
    void (*SetZ)(VPanel*, int);
    void* slots2[18];
    int (*Count)(VPanel*);
    VPanel* (*Child)(VPanel*, int);
};
struct VPanel {
    VPanelMethods* methods;
    Vector children;
    VPanel* parent;
    byte gap[0x10];
    Client* client;
    byte pad2[0x44];
    short z;
    unsigned char visible : 1;
    byte pad3[9];
    VPanel* sibling;
    void* spare;
    VPanel* previous;
    VPanel* next;
    VPanel* visibleChildren;
    VPanel* hiddenChildren;
    int visibleCount;
    bool inVisibleChildren;
    bool inHiddenChildren;
};
static DECOMP_NOINLINE void UnlinkVisiblePanel_14052C230(VPanel* p) {
    if (p->previous)
        p->previous->next = p->next;
    else
        p->parent->visibleChildren = p->next;
    if (p->next)
        p->next->previous = p->previous;
    p->previous = nullptr;
    p->next = nullptr;
    --p->parent->visibleCount;
    p->inVisibleChildren = false;
}
}

// @decomp va=0x14052bda0 symbol=VPanel_Back_14052BDA0 status=cleaned name=vgui::VPanel::MoveToBack subsys=vgui_and_input
extern "C" void VPanel_Back_14052BDA0(VPanel* panel)
{
    if (!panel->parent)
        return;
    panel->parent->children.Remove(panel);
    auto& children = panel->parent->children;
    Grow_1401EE690(&children, 1);
    s64 moved = children.count - 1;
    if (moved > 0)
        memmove(children.data + 1, children.data, moved * sizeof(VPanel*));
    children.data[0] = panel;
    for (int i = 1; i < panel->parent->children.count; ++i) {
        auto item = panel->parent->children.data[i];
        if (item->z >= panel->z)
            break;
        panel->parent->children.Set(i - 1, item);
        panel->parent->children.Set(i, panel);
    }
    if (panel->inVisibleChildren) {
        UnlinkVisiblePanel_14052C230(panel);
        auto* parent = panel->parent;
        auto* head = parent->visibleChildren;
        VPanel* item;
        if (!head) {
            parent->visibleChildren = panel;
        } else {
            const short z = panel->z;
            item = head;
            while (z > item->z) {
                if (!item->next)
                    goto append;
                item = item->next;
            }
            if (auto* previous = item->previous) {
                panel->next = item;
                panel->previous = previous;
                previous->next = panel;
                panel->next->previous = panel;
            } else {
                parent->visibleChildren = panel;
                panel->next = head;
                head->previous = panel;
            }
        }
        goto inserted;
    append:
        item->next = panel;
        panel->previous = item;
    inserted:
        ++panel->parent->visibleCount;
        panel->inVisibleChildren = true;
    }
}
} // namespace src_m6

// --- Merged from zqui_vpanel_front.cpp ---
namespace src_m7 {
namespace
{
struct VPanel;
struct Client {
    struct Table {
        void* pad[10];
        void (*ChildAdded)(Client*, VPanel*);
    }* methods;
};
struct Vector;
extern "C" void Grow_1401EE690(Vector*, int);
struct Vector {
    VPanel** data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Set(int index, VPanel* panel)
    {
        int required = index + 1;
        int oldCount = count;
        if (oldCount < required) {
            int extra = required - oldCount;
            if (extra) {
                Grow_1401EE690(this, extra);
                s64 moved = _mm_cvtsi128_si32(_mm_cvtsi32_si128(count - oldCount)) - extra;
                if (moved > 0 && extra > 0)
                    memmove(data + required, data + oldCount, moved * sizeof(VPanel*));
            }
        }
        data[index] = panel;
    }
    FORCEINLINE void Remove(VPanel* id)
    {
        int index = -1;
        for (int i = 0; i < count; ++i)
        {
            if (data[i] == id)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            int n = count;
            s64 move = n - index - 1;
            if (move > 0)
            {
                memmove(&data[index], &data[index + 1], move * sizeof(VPanel*));
                n = count;
            }
            count = n - 1;
        }
    }
};
struct VPanelMethods {
    void* slots[23];
    void (*SetZ)(VPanel*, int);
    void* slots2[18];
    int (*Count)(VPanel*);
    VPanel* (*Child)(VPanel*, int);
};
struct VPanel {
    VPanelMethods* methods;
    Vector children;
    VPanel* parent;
    byte gap[0x10];
    Client* client;
    byte pad2[0x44];
    short z;
    unsigned char visible : 1;
    byte pad3[9];
    VPanel* sibling;
    void* spare;
    VPanel* previous;
    VPanel* next;
    VPanel* visibleChildren;
    VPanel* hiddenChildren;
    int visibleCount;
    bool inVisibleChildren;
    bool inHiddenChildren;
};
static DECOMP_NOINLINE void UnlinkVisiblePanel_14052C230(VPanel* p) {
    if (p->previous)
        p->previous->next = p->next;
    else
        p->parent->visibleChildren = p->next;
    if (p->next)
        p->next->previous = p->previous;
    p->previous = nullptr;
    p->next = nullptr;
    --p->parent->visibleCount;
    p->inVisibleChildren = false;
}
struct Surface {
    struct Table {
        void* pad[110];
        void (*BringToFront)(Surface*, VPanel*);
    }* methods;
};
extern "C" Surface* g_Surface_14D410958;
extern "C" void RemoveAt_14038D5C0(Vector*, int);
}

// @decomp va=0x14052baf0 symbol=VPanel_Front_14052BAF0 status=cleaned name=vgui::VPanel::MoveToFront subsys=vgui_and_input
extern "C" void VPanel_Front_14052BAF0(VPanel* panel)
{
    panel = reinterpret_cast<VPanel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)panel)));
    g_Surface_14D410958->methods->BringToFront(g_Surface_14D410958, panel);
    auto parent = panel->parent;
    if (!parent)
        return;
    auto& children = parent->children;
    int count = children.count;
    if (count && children.data[count - 1] != panel) {
        int index = -1;
        for (int i = 0; i < count; ++i) {
            if (children.data[i] == panel) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            RemoveAt_14038D5C0(&children, index);
            int end = children.count;
            Grow_1401EE690(&children, 1);
            children.data[end] = panel;
        }
    }
    for (int i = panel->parent->children.count - 2; i >= 0; --i) {
        auto item = panel->parent->children.data[i];
        if (item->z <= panel->z)
            break;
        panel->parent->children.Set(i + 1, item);
        panel->parent->children.Set(i, panel);
    }
    if (panel->inVisibleChildren) {
        UnlinkVisiblePanel_14052C230(panel);
        auto* parent = panel->parent;
        auto* head = parent->visibleChildren;
        VPanel* item;
        if (!head) {
            parent->visibleChildren = panel;
        } else {
            const short z = panel->z;
            item = head;
            while (z > item->z) {
                if (!item->next)
                    goto append;
                item = item->next;
            }
            while (z == item->z) {
                if (!item->next)
                    goto append;
                item = item->next;
            }
            if (auto* previous = item->previous) {
                panel->next = item;
                panel->previous = previous;
                previous->next = panel;
                panel->next->previous = panel;
            } else {
                parent->visibleChildren = panel;
                panel->next = head;
                head->previous = panel;
            }
        }
        goto inserted;
    append:
        item->next = panel;
        panel->previous = item;
    inserted:
        ++panel->parent->visibleCount;
        panel->inVisibleChildren = true;
    }
}
} // namespace src_m7
