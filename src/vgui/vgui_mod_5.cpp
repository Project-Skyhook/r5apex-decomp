// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqui_focus_calc.cpp ---
namespace src_m0 {
namespace {
struct Panel;
struct Client {
    struct Methods {
        void* slots[21];
        Panel* (*Focus)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[38];
        bool (*Visible)(Panel*);
        void* pad[6];
        Panel* (*Parent)(Panel*);
        void* a[2];
        bool (*HasParent)(Panel*, Panel*);
        void* b[6];
        bool (*KeyboardEnabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct Surface {
    struct Methods {
        void* slots[60];
        bool (*Minimized)(Surface*, Panel*);
        void* a[11];
        bool (*HasFocus)(Surface*);
        bool (*SupportsPopups)(Surface*);
        void* b[30];
        int (*Count)(Surface*);
        Panel* (*Popup)(Surface*, int);
    }* methods;
};
struct Context {
    Panel* root;
    byte pad[0x4f8];
    Panel* focus;
    byte unused[0xd8];
};
struct Input {
    byte pad[0x368];
    union {
        Context fallback;
        struct {
            byte pad2[0x5d8];
            int current;
        };
    };
    Context* contexts;
};
extern "C" Surface* surface_14D410958;
extern "C" bool Allowed_14051D8A0(Input*, Panel*);
extern "C" bool Valid_14051D930(Input*, Panel*, bool);
}

// @decomp va=0x14051c630 symbol=Input_Focus_14051C630 status=cleaned name=vgui::Input::CalculateNewKeyFocus subsys=vgui_and_input
extern "C" Panel* Input_Focus_14051C630(Input* self)
{
    auto context = self->current == -1 ? &self->fallback : &self->contexts[self->current];
    Panel* root = context->root;
    Panel* panel = root;
    Panel* focus = nullptr;
    if (surface_14D410958->methods->SupportsPopups(surface_14D410958))
    {
        if (surface_14D410958->methods->Count(surface_14D410958) > 0)
        {
            for (int i = surface_14D410958->methods->Count(surface_14D410958); i;)
            {
                panel = surface_14D410958->methods->Popup(surface_14D410958, --i);
                if (panel && panel->methods->Visible(panel) && panel->methods->KeyboardEnabled(panel)
                    && !surface_14D410958->methods->Minimized(surface_14D410958, panel)
                    && Allowed_14051D8A0(self, panel) && (!root || panel->methods->HasParent(panel, root)))
                {
                    auto parent = panel->methods->Parent(panel);
                    while (parent && parent->methods->Visible(parent))
                        parent = parent->methods->Parent(parent);
                    if (!parent && !surface_14D410958->methods->Minimized(surface_14D410958, panel))
                        break;
                }
                panel = root;
            }
        }
        if (panel)
        {
            focus = panel->client->methods->Focus(panel->client);
            if (!focus)
                focus = panel;
        }
    }
    if (!surface_14D410958->methods->HasFocus(surface_14D410958))
        focus = nullptr;
    if (!Valid_14051D930(self, focus, true))
    {
        if (Valid_14051D930(self, context->focus, true))
            return context->focus;
        return reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    }
    return focus;
}
} // namespace src_m0

// --- Merged from zqui_font_chars.cpp ---
namespace src_m1 {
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

static FORCEINLINE int Get(KeyValues* keys, const char* name, int fallback = 0)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : fallback;
}


struct Text
{
    char* data;
    s64 capacity, grow, length;
};
struct Font
{
    byte flags;
    bool common, upper, lower, numbers, punctuation, extended, asian, skipAsian, russian;
    Text name;
    Text explicitChars;
};
struct List
{
    Font* entries;
    s64 capacity, grow;
    int count;
};
struct Scheme
{
    byte pad[0x100];
    List fonts;
};
extern "C" int Append_14052D170(List*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Grow_1401C8320(Text*, s64);
extern "C" void Assign_14047FA30(Text*, const char*, size_t);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
static FORCEINLINE void Set(Text& text, const char* name)
{
    Assign_14047FA30(&text, name, name ? strlen(name) + 1 : 0);
}
}

// @decomp va=0x140527310 symbol=Scheme_FontChars_140527310 status=cleaned name=vgui::Scheme::LoadFontCharacters subsys=vgui_and_input
extern "C" void Scheme_FontChars_140527310(Scheme* self, const char* name, KeyValues* keys)
{
    int i;
    for (i = self->fonts.count - 1; i >= 0; --i)
    {
        auto& field = self->fonts.entries[i].name;
        if (!field.length)
        {
            field.length = 1;
            _ReadWriteBarrier();
            if (field.capacity < 1)
            {
                Grow_1401C8320(&field, 1 - field.capacity);
                if (field.capacity < 1)
                    field.length = field.capacity;
            }
            *field.data = 0;
        }
        if (!Compare_140466D30(field.data, name))
            break;
    }
    if (i == -1)
        i = Append_14052D170(&self->fonts);
    Set(self->fonts.entries[i].name, name);
    self->fonts.entries[i].common = Get(keys, "commonchars") != 0;
    self->fonts.entries[i].upper = Get(keys, "uppercase") != 0;
    self->fonts.entries[i].lower = Get(keys, "lowercase") != 0;
    self->fonts.entries[i].numbers = Get(keys, "numbers") != 0;
    self->fonts.entries[i].punctuation = Get(keys, "punctuation") != 0;
    self->fonts.entries[i].extended = Get(keys, "extendedchars") != 0;
    self->fonts.entries[i].asian = Get(keys, "asianchars") != 0;
    self->fonts.entries[i].skipAsian = Get(keys, "skipifasian", 1) != 0;
    auto& chars = self->fonts.entries[i].explicitChars;
    auto text = GetString_140474AE0(keys, "explicit", "");
    auto output = reinterpret_cast<Text*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)&chars)));
    Set(*output, text);
    self->fonts.entries[i].russian = Get(keys, "russianchars") != 0;
}
} // namespace src_m1

// --- Merged from zqui_frame_config.cpp ---
namespace src_m2 {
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
static FORCEINLINE int GetInt(KeyValues* keys, const char* name, int fallback)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : fallback;
}
struct Frame
{
    struct Methods {
        void* (*Handle)(Frame*);
        void* slots1[270];
        void (*MoveToCenter)(Frame*);
        void* slots272[30];
        bool (*GetDefaultBounds)(Frame*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x394];
    byte flags;
};
struct Surface {
    struct Methods {
        void* slots[117];
        void (*GetWorkspaceBounds)(Surface*, int&, int&, int&, int&);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[3];
        void (*GetMinimumSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" void SetBounds_1404C3930(Frame*, int, int, int, int);
extern "C" void BaseApplyConfig_14049F3D0(Frame*, KeyValues*);
}

// @decomp va=0x1404a61e0 symbol=Frame_Config_1404A61E0 status=cleaned name=vgui::Frame::ApplyUserConfigSettings subsys=vgui_and_input
extern "C" void Frame_Config_1404A61E0(Frame* self, KeyValues* config)
{
    int left, top, wide, tall;
    surface_14D40B3B0->methods->GetWorkspaceBounds(surface_14D40B3B0, left, top, wide, tall);
    int x, y, w, h;
    auto system = panels_14D40B358;
    system->methods->GetPos(system, self->methods->Handle(self), x, y);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->methods->Handle(self), w, h);
    bool center = false;
    if (self->flags & 2)
    {
        if (!FindKey_1404744E0(config, "xpos", false))
            center = true;
        x = GetInt(config, "xpos", x);
        y = GetInt(config, "ypos", y);
    }
    if (self->flags & 1)
    {
        w = GetInt(config, "wide", w);
        h = GetInt(config, "tall", h);
        if (w > wide) w = wide;
        if (h > tall) h = tall;
    }
    if (center && self->methods->GetDefaultBounds(self, x, y, w, h))
        center = false;
    int minW, minH;
    system = panels_14D40B358;
    system->methods->GetMinimumSize(system, self->methods->Handle(self), minW, minH);
    if (w < minW) w = minW;
    if (h < minH) h = minH;
    if (x + _mm_cvtsi128_si32(_mm_cvtsi32_si128(w)) > wide) x = left - w + wide;
    if (y + _mm_cvtsi128_si32(_mm_cvtsi32_si128(h)) > tall) y = top - h + tall;
    if (x < left) x = left;
    if (y < top) y = top;
    SetBounds_1404C3930(self, x, y, w, h);
    if (center)
        self->methods->MoveToCenter(self);
    BaseApplyConfig_14049F3D0(self, config);
}
} // namespace src_m2

// --- Merged from zqui_frame_key.cpp ---
namespace src_m3 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};


struct Input
{
    struct Table
    {
        void* pad[18];
        bool (*Down)(Input*, int);
        void* gap[2];
        void* (*Focus)(Input*);
        void* gap2[39];
        void (*Unhandled)(Input*, int);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* pad[9];
        void* (*Embedded)(Surface*);
        void* gap[68];
        bool (*Supports)(Surface*, int);
    }* methods;
};
struct Schemes
{
    struct Table
    {
        void* pad[2];
        void (*Reload)(Schemes*);
    }* methods;
};
struct Group
{
    struct Table
    {
        void* pad[4];
        void* (*Default)(Group*);
    }* methods;
};
struct Frame
{
    struct Table
    {
        void* (*Handle)(Frame*);
        void* pad[31];
        const char* (*Module)(Frame*);
        void* gap[6];
        bool (*Enabled)(Frame*);
        void* gap2[3];
        void (*Post)(Frame*, Frame*, KeyValues*, float);
        void (*PostHandle)(Frame*, void*, KeyValues*, float);
        void* gap3[27];
        void (*Reload)(Frame*, void*, bool);
        void* gap4[170];
        void (*BuildMode)(Frame*);
        void* gap5[15];
        Group* (*FocusGroup)(Frame*);
        void* gap6[9];
        void (*Close)(Frame*);
    }* methods;
    byte pad[0x358];
    Frame* closeButton;
    byte gap[0x35];
    byte flags;
};
struct Panels
{
    struct Table
    {
        void* pad[31];
        bool (*Visible)(Panels*, void*);
        void* gap[46];
        Frame* (*Resolve)(Panels*, void*, const char*);
        bool (*Enabled)(Panels*, void*);
    }* methods;
};
extern "C" Input* input_14D40B3B8;
extern "C" Surface* surface_14D40B3B0;
extern "C" Panels* panels_14D40B358;
extern "C" Schemes* schemes_14D40B3A8;
extern "C" void BaseKeyTyped_14049EA60(Frame*, int);
static FORCEINLINE bool Held(int key)
{
    return input_14D40B3B8->methods->Down(input_14D40B3B8, key);
}
}

// @decomp va=0x1404A7930 symbol=Frame_KeyTyped_1404A7930 status=cleaned name=vgui::Frame::OnKeyCodeTyped subsys=vgui_and_input
extern "C" void Frame_KeyTyped_1404A7930(Frame* self, int key)
{
    bool shift = Held(79) || Held(80);
    bool control = Held(83) || Held(84);
    bool alt = Held(81) || Held(82);
    if (control && shift)
    {
        if (alt && key == 12)
        {
            self->methods->BuildMode(self);
            return;
        }
    }
    if (control && shift)
    {
        if (alt && key == 28)
        {
            auto root = surface_14D40B3B0->methods->Embedded(surface_14D40B3B0);
            if (root)
            {
                schemes_14D40B3A8->methods->Reload(schemes_14D40B3A8);
                auto panels = panels_14D40B358;
                auto panel = panels->methods->Resolve(panels, root, self->methods->Module(self));
                if (panel)
                    panel->methods->Reload(panel, nullptr, true);
            }
            return;
        }
    }
    if (alt && key == 95)
    {
        if (self->closeButton->methods->Enabled(self->closeButton))
        {
            auto message = new KeyValues("CloseFrameButtonPressed");
            self->methods->Post(self, self, message, 0.0f);
            return;
        }
    }
    else if (key == 64)
    {
        auto group = self->methods->FocusGroup(self);
        auto button = group->methods->Default(group);
        if (button && panels_14D40B358->methods->Visible(panels_14D40B358, button) &&
            panels_14D40B358->methods->Enabled(panels_14D40B358, button))
        {
            auto message = new KeyValues("Hotkey");
            self->methods->PostHandle(self, button, message, 0.0f);
        }
        return;
    }
    else if (key == 70 && surface_14D40B3B0->methods->Supports(surface_14D40B3B0, 3) &&
             ([&]() { auto focus = input_14D40B3B8->methods->Focus(input_14D40B3B8); return focus == self->methods->Handle(self); })())
    {
        self->methods->Close(self);
        return;
    }
    if (self->flags & 16)
        BaseKeyTyped_14049EA60(self, key);
    else
        input_14D40B3B8->methods->Unhandled(input_14D40B3B8, key);
}
} // namespace src_m3

// --- Merged from zqui_globals_dtor_cleanup.cpp ---
namespace src_m4 {
// Clears and releases the global VGUI registry data, index/name trees, and value lists.

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

using Tree = ContainerPurge::Tree<u16>;
struct Registry
{
    Tree names;
    byte pad[8];
    List values;
    byte reserved[8];
    Tree indices;
    byte gap[8];
    BufferCleanup::Buffer data;
    s64 size;
};

extern "C" Registry Registry_141F0BF20;
extern "C" void ClearRegistry_140535F60();
extern "C" void ClearIndices_140537DF0(Tree*);
extern "C" void ClearNames_140537D30(Tree*);

static FORCEINLINE void ReleaseTree(Tree& tree)
{
    tree.freeHead = 0xffff;
    BufferCleanup::Purge(tree.memory);
    tree.lastAllocated = 0xffff;
    BufferCleanup::Purge(tree.memory);
}
}

// @decomp va=0x140535ce0 symbol=ReleaseRegistry_140535CE0 status=cleaned name=ReleaseRegistry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ReleaseRegistry_140535CE0()
{
    ClearRegistry_140535F60();
    auto& registry = Registry_141F0BF20;
    registry.size = 0;
    BufferCleanup::Purge(registry.data);
    ClearIndices_140537DF0(&registry.indices);
    ReleaseTree(registry.indices);
    registry.values.Destroy();
    ClearNames_140537D30(&registry.names);
    ReleaseTree(registry.names);
}
} // namespace src_m4

// --- Merged from zqui_group_cleanup.cpp ---
namespace src_m5 {
// Destroys a VGUI BuildGroup, disposing its dialog handle and owned name/storage allocations.

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[37];
        void (*Destroy)(Panel*, int);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[31];
        bool (*Visible)(Panels*, void*);
        void* slots1[7];
        void* (*Parent)(Panels*, void*);
        void* slots2[38];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" char Module_167F4FAF0[];
static FORCEINLINE Panel* Resolve(s64 handle)
{
    if (handle == -1)
        return nullptr;
    auto root = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, handle);
    return root ? g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, root, Module_167F4FAF0) : nullptr;
}

struct BuildGroup
{
    void** methods;
    unsigned handle;
    byte pad[0x4c];
    List panels;
    void* name;
    void* path;
    s64 dialog;
    byte extra[16];
    List values[3];
    Panel* borders[4];
    void* owner;
    List groups;
};
extern "C" void* Methods_14136E140[];
struct Entry
{
    unsigned serial : 31;
    unsigned free : 1;
    BuildGroup* value;
};
extern "C" Entry* g_Entries_1641E4F28;
extern "C" unsigned g_Count_1641E4F40;
extern "C" int g_Live_1641E4F20;
extern "C" List g_Free_1641E4F48;
extern "C" void Grow_1401E9C50(List*, s64);
static FORCEINLINE void Free(void* pointer)
{
    using namespace BufferCleanup;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    g_pMemAlloc->Free(pointer);
}
}

// @decomp va=0x14048b8f0 symbol=BuildGroup_Destroy_14048B8F0 status=cleaned name=BuildGroup_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_Destroy_14048B8F0(BuildGroup* self)
{
    self->methods = Methods_14136E140;
    _ReadBarrier();
    if (Resolve(self->dialog))
    {
        auto panel = Resolve(self->dialog);
        if (panel)
            panel->methods->Destroy(panel, 1);
    }
    using namespace BufferCleanup;
    auto allocator = g_pMemAlloc;
    self->dialog = -1;
    _ReadBarrier();
    auto name = self->name;
    if (!allocator)
        g_pMemAlloc = allocator = CreateGlobalMemAlloc();
    allocator->Free(name);
    Free(self->path);
    for (int i = 0; i < 4; ++i)
    {
        auto panel = self->borders[i];
        if (panel)
        {
            panel->methods->Destroy(panel, 1);
            self->borders[i] = nullptr;
        }
    }

    unsigned index = self->handle & 0xfffff;
    if (index < g_Count_1641E4F40)
    {
        auto& entry = g_Entries_1641E4F28[index];
        ++entry.serial;
        if (!entry.free)
        {
            entry.free = 1;
            --g_Live_1641E4F20;
        }
        entry.value = nullptr;
        if (entry.serial < 0x7ff)
        {
            int slot = g_Free_1641E4F48.count;
            s64 additional = s64(slot + 1) - g_Free_1641E4F48.storage.allocationCount;
            if (additional > 0)
                Grow_1401E9C50(&g_Free_1641E4F48, additional);
            ++g_Free_1641E4F48.count;
            static_cast<unsigned*>(g_Free_1641E4F48.storage.data)[slot] = index;
        }
    }
    self->handle = -1;
    self->groups.Destroy();
    self->values[2].Destroy();
    self->values[1].Destroy();
    self->values[0].Destroy();
    self->panels.Destroy();
}
} // namespace src_m5

// --- Merged from zqui_handle_alloc.cpp ---
namespace src_m6 {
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
struct Handle {
    u32 flags;
    void* value;
};
extern "C" int live_1641E4F20;
extern "C" int* free_1641E4F48;
extern "C" int available_1641E4F60;
extern "C" int last_1641E4F68;
extern "C" Handle* data_1641E4F28;
extern "C" s64 capacity_1641E4F30;
extern "C" s64 grow_1641E4F38;
extern "C" int count_1641E4F40;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            unsigned __int64 val;
            _addcarry_u64(0, prior - prior % nGrowSize, nGrowSize, &val);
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

    static FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow_1641E4F38 < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity_1641E4F30, grow_1641E4F38, nAllocationRequested);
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
        capacity_1641E4F30 = nNew;
        if (data_1641E4F28)
            data_1641E4F28 = static_cast<Handle*>(Memory()->Reallocate(data_1641E4F28, capacity_1641E4F30 * sizeof(Handle)));
        else
        {
            size_t bytes = nNew * sizeof(Handle);
            data_1641E4F28 = static_cast<Handle*>(Memory()->Allocate(bytes));
        }
    }
}

// @decomp va=0x14048fe40 symbol=Handle_Alloc_14048FE40 status=cleaned name=vgui::HandleTable::Allocate subsys=vgui_and_input
extern "C" u32 Handle_Alloc_14048FE40()
{
    int index;
    if (available_1641E4F60 > 0)
    {
        last_1641E4F68 = free_1641E4F48[0];
        s64 move = available_1641E4F60 - 1;
        if (move > 0)
            memmove(free_1641E4F48, free_1641E4F48 + 1, move * sizeof(int));
        --available_1641E4F60;
        index = last_1641E4F68;
    }
    else
    {
        index = count_1641E4F40;
        s64 needed = index + 1;
        if (needed - capacity_1641E4F30 > 0)
            EnsureCapacity(needed);
        ++count_1641E4F40;
        auto& entry = data_1641E4F28[index];
        entry.flags = 0;
        entry.value = nullptr;
    }
    _ReadWriteBarrier();
    auto& entry = data_1641E4F28[index];
    entry.flags &= 0x7fffffff;
    entry.value = nullptr;
    ++live_1641E4F20;
    return (entry.flags << 20) | (index & 0xfffff);
}
} // namespace src_m6

// --- Merged from zqui_image_border.cpp ---
namespace src_m7 {
// Source Engine vgui: vgui::ImageBorder::ApplySchemeSettings implementation.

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
    }* methods;
};

struct ImageBorder
{
    byte reserved[0x20];
    int backgroundType;
    int texture;
    bool tiled;
    char* image;
    bool paintFirst;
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


// @decomp va=0x14051af00 symbol=ImageBorder_ApplyScheme_14051AF00 status=cleaned name=ImageBorder::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImageBorder_ApplyScheme_14051AF00(ImageBorder* self, void*, KeyValues* settings)
{
    KeyValues* value = FindKey_1404744E0(settings, "backgroundtype", false);
    self->backgroundType = value ? ReadInt(value) : 0;
    value = FindKey_1404744E0(settings, "tiled", false);
    self->tiled = (value ? ReadInt(value) : 0) != 0;
    const char* name = GetString_140474AE0(settings, "image", "");
    char* old = self->image;
    if (old)
    {
        Memory()->Free(old);
        self->image = nullptr;
        old = nullptr;
    }
    if (*name)
    {
        int size = static_cast<int>(strlen(name)) + 1;
        Memory()->Free(old);
        self->image = static_cast<char*>(Memory()->Alloc(size));
        Format_14047CBE0(self->image, size, "%s", name);
        g_Surface_14D410958->methods->SetTextureFile(g_Surface_14D410958, self->texture, self->image, 1, false);
    }
    value = FindKey_1404744E0(settings, "paintfirst", false);
    self->paintFirst = (value ? ReadInt(value) : 1) != 0;
}
} // namespace src_m7

// --- Merged from zqui_input_connection.cpp ---
namespace src_m8 {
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
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Client {
    struct Methods {
        void* slots[14];
        bool (*RequestInfo)(Client*, KeyValues*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    byte pad2[0x18];
    Panel* modal;
    byte pad3[0xa0];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerPair_140473140(void*, const char*, const char*, int, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" void Destroy_140473210(KeyValues*);
}

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)focus)))->methods->HasParent(focus, modal);
}

// @decomp va=0x14051e470 symbol=Input_ControllerConnectionChanged_14051E470 status=cleaned name=vgui::Input::InternalControllerConnectionChanged subsys=vgui_and_input
extern "C" bool Input_ControllerConnectionChanged_14051E470(Input* self, bool connected, int controllerId)
{
    InputContext* context = self->Current();
    Panel* focus = context->focus;
    if (focus && CanReceive(self, focus) && IsAllowed_14051D8A0(self, focus))
    {
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerPair_140473140(memory, "ControllerConnectionChanged", "connected", connected, "controllerId", controllerId) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        bool handled = true;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
        return handled;
    }
    return false;
}
} // namespace src_m8

// --- Merged from zqui_input_double.cpp ---
namespace src_m9 {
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
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Client {
    struct Methods {
        void* slots[14];
        bool (*RequestInfo)(Client*, KeyValues*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x98];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerKey_140472FB0(void*, const char*, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" bool CanSend_14051D930(Input*, Panel*, bool);
extern "C" void Destroy_140473210(KeyValues*);
}

struct Surface {
    struct Methods {
        void* slots[84];
        void (*SetTopLevelFocus)(Surface*, Panel*);
    }* methods;
};
extern "C" Surface* surface_14D410958;
extern "C" void UpdateMouse_14051D3C0(Input*, int, int);

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

// @decomp va=0x14051ed50 symbol=Input_MouseDoublePressed_14051ED50 status=cleaned name=vgui::Input::InternalMouseDoublePressed subsys=vgui_and_input
extern "C" bool Input_MouseDoublePressed_14051ED50(Input* self, int code)
{
    bool handled = false;
    bool update = false;
    InputContext* context = self->Current();
    UpdateMouse_14051D3C0(self, context->mouseX, context->mouseY);
    Panel* target = context->over;
    Panel* capture = context->capture;
    if (capture && CanReceive(self, capture) && IsAllowed_14051D8A0(self, capture))
    {
        if (code == 113 || code == 114)
            return true;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MouseDoublePressed", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->capture, message, nullptr, 0.0f);
        handled = true;
        target = context->capture;
        update = true;
    }
    else if (context->focus && CanSend_14051D930(self, context->focus, true))
    {
        if (code == 113 || code == 114)
            return true;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MouseDoublePressed", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        handled = true;
        target = context->focus;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        update = true;
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
    }
    if (CanSend_14051D930(self, target, true))
        surface_14D410958->methods->SetTopLevelFocus(surface_14D410958, target);
    if (update)
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    return handled;
}
} // namespace src_m9

// --- Merged from zqui_input_joystick.cpp ---
namespace src_m10 {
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
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Client {
    struct Methods {
        void* slots[14];
        bool (*RequestInfo)(Client*, KeyValues*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    byte pad2[0x18];
    Panel* modal;
    byte pad3[0xa0];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerPair_140473140(void*, const char*, const char*, int, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" void Destroy_140473210(KeyValues*);
}

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)focus)))->methods->HasParent(focus, modal);
}

// @decomp va=0x14051e240 symbol=Input_JoystickMoved_14051E240 status=cleaned name=vgui::Input::InternalJoystickMoved subsys=vgui_and_input
extern "C" bool Input_JoystickMoved_14051E240(Input* self, int axis, int value)
{
    InputContext* context = self->Current();
    Panel* focus = context->focus;
    if (focus && CanReceive(self, focus) && IsAllowed_14051D8A0(self, focus))
    {
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerPair_140473140(memory, "JoystickMoved", "axis", axis, "value", value) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        bool handled = true;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
        return handled;
    }
    return false;
}
} // namespace src_m10

// --- Merged from zqui_input_keyfocus.cpp ---
namespace src_m11 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots[7];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Client {
    struct Methods {
        void* slots[5];
        void (*Repaint)(Client*);
        void* slots6[7];
        void (*InternalFocusChanged)(Client*, bool);
        void* slots14[4];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[6];
        bool (*IsPopup)(Panel*);
        void* slots7[38];
        Panel* (*GetParent)(Panel*);
        void* slots46[2];
        bool (*HasParent)(Panel*, Panel*);
        const char* (*Name)(Panel*);
        void* slots50[2];
        void (*SendMessage)(Panel*, KeyValues*, Panel*);
        void* slots53[3];
        bool (*IsMouseInputEnabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x500];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x98];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x40];
    int debug;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[16];
        void (*DPrintf)(VGui*, const char*, ...);
        void* slots17[6];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

extern "C" Panel* CalculateFocus_14051C630(Input*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void Destroy_140473210(KeyValues*);
extern "C" void (*OnFocusChanged_14D410968)(Panel*, Panel*);

static FORCEINLINE void Send(Panel* panel, KeyValues* message)
{
    panel->methods->SendMessage(panel, message, nullptr);
    if (message)
    {
        Destroy_140473210(message);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, message);
    }
}

static FORCEINLINE void RepaintPopup(Panel* panel)
{
    while (panel)
    {
        if (panel->methods->IsPopup(panel))
        {
            panel->client->methods->Repaint(panel->client);
            break;
        }
        panel = panel->methods->GetParent(panel);
    }
}

// @decomp va=0x14051c2c0 symbol=Input_UpdateFocus_14051C2C0 status=cleaned name=vgui::Input::UpdateKeyFocus subsys=vgui_and_input
extern "C" void Input_UpdateFocus_14051C2C0(Input* self)
{
    InputContext* context = self->Current();
    Panel* next = CalculateFocus_14051C630(self);
    Panel* previous = context->keyFocus;
    if (previous == next)
        return;
    if (previous)
    {
        previous->client->methods->InternalFocusChanged(previous->client, true);
        auto message = new KeyValues("KillFocus");
        if (auto key = FindKey_1404744E0(message, "newPanel", true))
        {
            key->data = next;
            reinterpret_cast<byte*>(&key->type)[0] = 4;
        }
        Send(context->keyFocus, message);
        Panel* old = context->keyFocus;
        if (old)
        {
            old->client->methods->CursorExited(old->client);
            context->keyFocus->client->methods->Repaint(context->keyFocus->client);
            old = context->keyFocus;
        }
        RepaintPopup(old);
    }
    if (next)
    {
        next->client->methods->InternalFocusChanged(next->client, false);
        auto message = new KeyValues("SetFocus");
        Send(next, message);
        next->client->methods->Repaint(next->client);
        RepaintPopup(next);
    }
    if (self->debug > 0)
    {
        vgui_1641E5740.methods->DPrintf(&vgui_1641E5740, "changing kb focus from %s to %s\n",
            context->keyFocus ? context->keyFocus->methods->Name(context->keyFocus) : "(no name)",
            next ? next->methods->Name(next) : "(no name)");
    }
    context->keyFocus = next;
    if (next)
        next->client->methods->CursorEntered(next->client);
    if (OnFocusChanged_14D410968)
        OnFocusChanged_14D410968(previous, next);
}
} // namespace src_m11

// --- Merged from zqui_input_mouse.cpp ---
namespace src_m12 {
namespace {
struct KeyValues;
struct Panel;
struct Client {
    struct Methods {
        void* slots[5];
        void (*Repaint)(Client*);
        Panel* (*Hit)(Client*, int, int, bool);
        void* slots7[6];
        void (*InternalFocusChanged)(Client*, bool);
        void* slots14[4];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[6];
        bool (*IsPopup)(Panel*);
        void* slots7[31];
        bool (*Visible)(Panel*);
        void* slots39[6];
        Panel* (*GetParent)(Panel*);
        void* slots46[2];
        bool (*HasParent)(Panel*, Panel*);
        const char* (*Name)(Panel*);
        void* slots50[2];
        void (*SendMessage)(Panel*, KeyValues*, Panel*);
        void* slots53[3];
        bool (*IsMouseInputEnabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    Panel* root;
    byte pad[0x4f8];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x1a];
    bool restrictToSubtree, flags;
    int reserved;
    Panel* subtree;
    Panel* listener;
    Panel** listeners;
    s64 capacity, grow;
    int count;
    byte pad4a[0x4c];
    int current;
    int next;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x10];
    int first;
    byte gap[0x2c];
    int debug;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct Surface {
    struct Methods {
        void* slots[9];
        Panel* (*Embedded)(Surface*);
        void* slots10[50];
        bool (*Minimized)(Surface*, Panel*);
        void* slots61[7];
        bool (*CursorVisible)(Surface*);
        void* slots69[2];
        bool (*Contains)(Surface*, int, int);
        void* slots72[32];
        int (*Count)(Surface*);
        Panel* (*Popup)(Surface*, int);
    }* methods;
};
extern "C" Surface* surface_14D410958;
static FORCEINLINE Panel* Hit(Panel* panel, int x, int y)
{
    auto client = panel->client;
    return client->methods->Hit(client, x, y, false);
}
}

extern "C" bool Allowed_14051D8A0(Input*, Panel*);
extern "C" void MouseFocus_14051CC30(Input*, Panel*);

static FORCEINLINE bool Valid(Input* self, Panel* panel)
{
    if (!panel)
        return true;
    auto modal = self->Current()->modal;
    if (modal && !panel->methods->HasParent(panel, modal))
        return false;
    auto ctx = self->Current();
    if (!ctx->subtree)
        return true;
    bool child = panel->methods->HasParent(panel, ctx->subtree);
    return child ? ctx->restrictToSubtree : !ctx->restrictToSubtree;
}

// @decomp va=0x14051d3c0 symbol=Input_Mouse_14051D3C0 status=cleaned name=vgui::Input::UpdateMouseFocus subsys=vgui_and_input
extern "C" void Input_Mouse_14051D3C0(Input* self, int x, int y)
{
    Panel* target = nullptr;
    auto ctx = self->Current();
    if (self->fallback.current != -1)
    {
        auto root = ctx->root;
        bool enabled = root->methods->IsMouseInputEnabled(root);
        bool visible = root->methods->Visible(root);
        if (enabled && visible)
            target = Hit(root, x, y);
    }
    else if (surface_14D410958->methods->CursorVisible(surface_14D410958)
        && surface_14D410958->methods->Contains(surface_14D410958, x, y))
    {
        for (int i = surface_14D410958->methods->Count(surface_14D410958) - 1; i >= 0; --i)
        {
            auto popup = surface_14D410958->methods->Popup(surface_14D410958, i);
            auto parent = popup;
            if (ctx->root && !popup->methods->HasParent(popup, ctx->root))
                continue;
            if (!popup->methods->IsMouseInputEnabled(popup) || !Allowed_14051D8A0(self, popup))
                continue;
            bool visible = !surface_14D410958->methods->Minimized(surface_14D410958, popup);
            if (visible)
            {
                while (visible && parent && parent->methods->GetParent(parent))
                {
                    visible = parent->methods->Visible(parent);
                    parent = parent->methods->GetParent(parent);
                }
                if (visible)
                {
                    target = Hit(popup, x, y);
                    if (target)
                        break;
                }
            }
        }
        if (!target)
            target = Hit(surface_14D410958->methods->Embedded(surface_14D410958), x, y);
    }
    MouseFocus_14051CC30(self, Valid(self, target) ? target : nullptr);
}
} // namespace src_m12

// --- Merged from zqui_input_move.cpp ---
namespace src_m13 {
namespace {
struct KeyValues;
struct Client;
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[8];
    int lastX, lastY;
    int pendingX, pendingY;
    bool pending;
    byte pad4a[0x7f];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerPair_140473140(void*, const char*, const char*, int, const char*, int);
}
static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

// @decomp va=0x14051e740 symbol=Input_CursorMoved_14051E740 status=cleaned name=vgui::Input::PostCursorMessage subsys=vgui_and_input
extern "C" void Input_CursorMoved_14051E740(Input* self)
{
    auto context = self->Current();
    if (context->pending)
    {
        context->mouseX = context->pendingX;
        context->mouseY = context->pendingY;
    }
    if (context->lastX == context->mouseX && context->lastY == context->mouseY)
        return;
    context->lastX = context->mouseX;
    context->lastY = context->mouseY;
    Panel* capture = context->capture;
    if (capture)
    {
        if (!CanReceive(self, capture) || !IsAllowed_14051D8A0(self, capture))
            return;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerPair_140473140(memory, "CursorMoved", "xpos", context->mouseX, "ypos", context->mouseY) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->capture, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
    else if (context->focus)
    {
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerPair_140473140(memory, "CursorMoved", "xpos", context->mouseX, "ypos", context->mouseY) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
}
} // namespace src_m13

// --- Merged from zqui_input_press.cpp ---
namespace src_m14 {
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
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Client {
    struct Methods {
        void* slots[14];
        bool (*RequestInfo)(Client*, KeyValues*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x1a];
    bool restrictSubtree;
    byte pad4a[5];
    Panel* subtree;
    Panel* listener;
    byte pad4b[0x68];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerKey_140472FB0(void*, const char*, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" bool CanSend_14051D930(Input*, Panel*, bool);
extern "C" void Destroy_140473210(KeyValues*);
}

struct Surface {
    struct Methods {
        void* slots[84];
        void (*SetTopLevelFocus)(Surface*, Panel*);
    }* methods;
};
extern "C" Surface* surface_14D410958;
extern "C" void UpdateMouse_14051D3C0(Input*, int, int);

extern "C" void SetMouseCapture_14051D730(Input*, Panel*);
extern "C" Panel* GetMouseOver_14051CFA0(Input*);

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

// @decomp va=0x14051e940 symbol=Input_MousePressed_14051E940 status=cleaned name=vgui::Input::InternalMousePressed subsys=vgui_and_input
extern "C" bool Input_MousePressed_14051E940(Input* self, int code)
{
    bool handled = false;
    bool update = false;
    InputContext* context = self->Current();
    UpdateMouse_14051D3C0(self, context->mouseX, context->mouseY);
    Panel* target = context->over;
    Panel* capture = context->capture;
    if (capture && CanReceive(self, capture) && IsAllowed_14051D8A0(self, capture))
    {
        if (code == 113 || code == 114)
            return true;
        handled = true;
        const bool release = code == context->captureCode || context->captureCode == -1;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MousePressed", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->capture, message, nullptr, 0.0f);
        target = context->capture;
        if (release)
            SetMouseCapture_14051D730(self, nullptr);
        update = true;
    }
    else if (context->focus && CanSend_14051D930(self, context->focus, true))
    {
        if (code == 113 || code == 114)
            return true;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MousePressed", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        handled = true;
        target = context->focus;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        update = true;
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
    }
    else if (context->subtree && context->listener)
    {
        Panel* over = GetMouseOver_14051CFA0(self);
        if (over && static_cast<bool>(!context->restrictSubtree) != IsAllowed_14051D8A0(self, over))
        {
            if (code == 113 || code == 114)
                return true;
            void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
            auto message = memory ? IntegerKey_140472FB0(memory, "UnhandledMouseClick", "code", code) : nullptr;
            vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->listener, message, nullptr, 0.0f);
            handled = true;
            target = context->listener;
            update = true;
        }
    }
    if (CanSend_14051D930(self, target, true))
        surface_14D410958->methods->SetTopLevelFocus(surface_14D410958, target);
    if (update)
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    return handled;
}
} // namespace src_m14

// --- Merged from zqui_input_refresh.cpp ---
namespace src_m15 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        reinterpret_cast<u16*>(&type)[0] = 0;
        reinterpret_cast<u16*>(&type)[1] = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Client {
    struct Methods {
        void* slots[18];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x98];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

// @decomp va=0x14051d1b0 symbol=Input_Refresh_14051D1B0 status=cleaned name=vgui::Input::RefreshMouseFocus subsys=vgui_and_input
extern "C" void Input_Refresh_14051D1B0(Input* self)
{
    Panel* focus = self->Current()->focus;
    if (focus)
    {
        auto exitMessage = new KeyValues("CursorExited");
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, focus, exitMessage, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
        focus->client->methods->CursorExited(focus->client);
        focus->client->methods->CursorEntered(focus->client);
        auto enterMessage = new KeyValues("CursorEntered");
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, focus, enterMessage, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
}
} // namespace src_m15

// --- Merged from zqui_input_release.cpp ---
namespace src_m16 {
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
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Client {
    struct Methods {
        void* slots[14];
        bool (*RequestInfo)(Client*, KeyValues*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x98];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerKey_140472FB0(void*, const char*, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" bool CanSend_14051D930(Input*, Panel*, bool);
extern "C" void Destroy_140473210(KeyValues*);
}

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

// @decomp va=0x14051f070 symbol=Input_MouseReleased_14051F070 status=cleaned name=vgui::Input::InternalMouseReleased subsys=vgui_and_input
extern "C" bool Input_MouseReleased_14051F070(Input* self, int code)
{
    bool handled = false;
    InputContext* context = self->Current();
    Panel* capture = context->capture;
    if (capture && CanReceive(self, capture) && IsAllowed_14051D8A0(self, capture))
    {
        if (code == 113 || code == 114)
            return true;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MouseReleased", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->capture, message, nullptr, 0.0f);
        handled = true;
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
    else if (context->focus && CanSend_14051D930(self, context->focus, true))
    {
        if (code == 113 || code == 114)
            return true;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MouseReleased", "code", code) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        handled = true;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
    }
    return handled;
}
} // namespace src_m16

// --- Merged from zqui_input_runframe.cpp ---
namespace src_m17 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Client {
    struct Methods {
        void* slots[18];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[8];
    bool mousePressed[7];
    bool mouseDouble[7];
    bool mouseDown[7];
    bool mouseReleased[7];
    bool pressed[310];
    bool typed[310];
    bool down[310];
    bool released[310];
    byte reserved[4];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x50];
    bool held[4][12];
    float nextRepeat[4];
    bool repeat;
    byte reserved2[7];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x40];
    int debug;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
extern "C"
{
    __declspec(dllimport) int QueryPerformanceCounter(s64*);
    __declspec(dllimport) int QueryPerformanceFrequency(s64*);
    extern bool g_TimeReady_16721506D;
    extern s64 g_Frequency_167EDD938;
    extern s64 g_TicksPerMs_167EDD930;
    extern s64 g_BaseCounter_167F4F4C0;
    extern bool g_FixedStep_14D40BAD6;
    extern double g_Time_14D40BAE8;
}

struct CommandLine {
    struct Methods {
        void* slots[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[67];
        void (*SetCursor)(Surface*, int);
    }* methods;
};
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" Surface* surface_14D410958;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" bool CanSend_14051D930(Input*, Panel*, bool);
extern "C" void UpdateFocus_14051C2C0(Input*);
extern "C" int MapButton_140229970(int, int);
extern "C" int g_RepeatCodes_141314A68[12];
extern "C" void KeyTyped_14051F750(Input*, int);

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

FORCEINLINE double Seconds()
{
    if (!g_TimeReady_16721506D)
    {
        g_TimeReady_16721506D = true;
        QueryPerformanceFrequency(&g_Frequency_167EDD938);
        g_TicksPerMs_167EDD930 = g_Frequency_167EDD938 / 1000;
        QueryPerformanceCounter(&g_BaseCounter_167F4F4C0);
    }
    if (g_FixedStep_14D40BAD6)
    {
        g_Time_14D40BAE8 += 1.0 / 66.0;
        return g_Time_14D40BAE8;
    }
    s64 counter;
    QueryPerformanceCounter(&counter);
    return (counter - g_BaseCounter_167F4F4C0) / double(g_Frequency_167EDD938);
}
}

// @decomp va=0x14051be70 symbol=Input_RunFrame_14051BE70 status=cleaned name=vgui::Input::RunFrame subsys=vgui_and_input
extern "C" void Input_RunFrame_14051BE70(Input* self)
{
    if (self->debug == -1)
    {
        auto command = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        self->debug = command->methods->FindParm(command, "-vguifocus") != 0;
    }
    auto context = self->Current();
    Panel* focus = context->keyFocus;
    if (focus && CanReceive(self, focus) && IsAllowed_14051D8A0(self, focus))
    {
        auto message = new KeyValues("KeyFocusTicked");
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->keyFocus, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
    if (context->focus)
    {
        if (CanSend_14051D930(self, context->focus, true))
        {
            auto message = new KeyValues("MouseFocusTicked");
            vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
            vgui_1641E5740.methods->Update(&vgui_1641E5740);
        }
    }
    else if (context->modal)
        surface_14D410958->methods->SetCursor(surface_14D410958, 2);

    for (int i = 0; i < 7; ++i)
    {
        context->mousePressed[i] = false;
        context->mouseDouble[i] = false;
        context->mouseReleased[i] = false;
    }
    for (int i = 0; i < 310; ++i)
    {
        context->pressed[i] = false;
        context->typed[i] = false;
        context->released[i] = false;
    }
    UpdateFocus_14051C2C0(self);
    if (context->repeat)
    {
        float now = static_cast<float>(Seconds());
        for (int pad = 0; pad < 4; ++pad)
        {
            if (now > context->nextRepeat[pad])
            {
                for (int key = 0; key < 12; ++key)
                {
                    if (context->held[pad][key])
                    {
                        context->nextRepeat[pad] = now + 0.1f;
                        int code = MapButton_140229970(g_RepeatCodes_141314A68[key], pad);
                        if (code)
                            KeyTyped_14051F750(self, code);
                        return;
                    }
                }
            }
        }
    }
}
} // namespace src_m17

// --- Merged from zqui_input_shutdown.cpp ---
namespace src_m18 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, int code)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = flags = 0;
        symbolHigh = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto key = FindKey_1404744E0(this, "id", true))
        {
            *reinterpret_cast<int*>(&key->data) = code;
            key->type = 2;
        }
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[42];
        int (*GetChildCount)(Panel*);
        Panel* (*GetChild)(Panel*, int);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[9];
        Panel* (*GetEmbeddedPanel)(Surface*);
    }* methods;
};
extern "C" Surface* surface_14D410958;
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

// @decomp va=0x140529550 symbol=VGui_Shutdown_140529550 status=cleaned name=vgui::CVGui::ShutdownMessage subsys=vgui_and_input
extern "C" void VGui_Shutdown_140529550(VGui*, int id)
{
    auto root = surface_14D410958->methods->GetEmbeddedPanel(surface_14D410958);
    for (int i = 0; i < root->methods->GetChildCount(root); ++i)
    {
        auto message = new KeyValues("ShutdownRequest", id);
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, root->methods->GetChild(root, i), message, nullptr, 0.0f);
    }
    auto message = new KeyValues("ShutdownRequest", id);
    vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, root, message, nullptr, 0.0f);
}
} // namespace src_m18

// --- Merged from zqui_input_unhandled.cpp ---
namespace src_m19 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, int code)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = flags = 0;
        symbolHigh = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto key = FindKey_1404744E0(this, "code", true))
        {
            *reinterpret_cast<int*>(&key->data) = code;
            key->type = 2;
        }
    }
};

struct Client {
    struct Methods {
        void* slots[18];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x30];
    Panel** listeners;
    byte storage[16];
    int count;
    byte pad5[0x4c];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

// @decomp va=0x140521900 symbol=Input_Unhandled_140521900 status=cleaned name=vgui::Input::OnKeyCodeUnhandled subsys=vgui_and_input
extern "C" void Input_Unhandled_140521900(Input* self, int code)
{
    InputContext* context = self->Current();
    if (!context)
        return;
    const int count = context->count;
    for (int i = 0; i < count; ++i)
    {
        Panel* listener = context->listeners[i];
        auto message = new KeyValues("KeyCodeUnhandled", code);
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, listener, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
}
} // namespace src_m19

// --- Merged from zqui_input_wheel.cpp ---
namespace src_m20 {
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
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Client {
    struct Methods {
        void* slots[14];
        bool (*RequestInfo)(Client*, KeyValues*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    byte pad2[0x18];
    Panel* modal;
    byte pad3[0xa0];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerKey_140472FB0(void*, const char*, const char*, int);
extern "C" KeyValues* StringKey_140472DC0(void*, const char*, const char*, const char*);
extern "C" void Destroy_140473210(KeyValues*);
}

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)focus)))->methods->HasParent(focus, modal);
}

// @decomp va=0x14051f340 symbol=Input_Wheel_14051F340 status=cleaned name=vgui::Input::InternalMouseWheeled subsys=vgui_and_input
extern "C" bool Input_Wheel_14051F340(Input* self, int delta)
{
    InputContext* context = self->Current();
    Panel* focus = context->focus;
    if (focus && CanReceive(self, focus) && IsAllowed_14051D8A0(self, focus))
    {
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerKey_140472FB0(memory, "MouseWheeled", "delta", delta) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        bool handled = true;
        memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto info = memory ? StringKey_140472DC0(memory, "InputControlState", "event", "mousepressed") : nullptr;
        auto client = context->focus->client;
        if (client->methods->RequestInfo(client, info))
            handled = !GetInt(info, "passthrough");
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
        if (info)
        {
            Destroy_140473210(info);
            keys_141F105C0.methods->Free(&keys_141F105C0, info);
        }
        return handled;
    }
    return false;
}
} // namespace src_m20

// --- Merged from zqui_item_background.cpp ---
namespace src_m21 {
namespace
{
struct Item;
struct Menu
{
    struct Table
    {
        void* pad[258];
        int (*Count)(Menu*, int);
        void* gap[2];
        int (*Flags)(Menu*, int, int);
        int (*Width)(Menu*, int, int);
        void* gap2[3];
        Item* (*Selected)(Menu*);
        void* gap3[15];
        bool (*Disabled)(Menu*);
    }* methods;
    byte pad[0x274];
    int spacing;
    byte gap[0x100];
    bool columns;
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
    int unused, id;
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
        width = 0;
        x = 0;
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
struct Panels
{
    struct Table
    {
        void* pad[12];
        void (*Size)(Panels*, void*, int&, int&);
        void* gap[29];
        bool (*Child)(Panels*, void*, void*);
    }* methods;
};
struct Input
{
    struct Table
    {
        void* pad[4];
        void* (*Focus)(Input*);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* pad[13];
        void (*Color)(Surface*, u32);
        void* gap[2];
        void (*Fill)(Surface*, int, int, int, int);
        void* gap2[86];
        void (*Sound)(Surface*, const char*);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;
extern "C" int Current_1404E7BC0(Item*);
}

// @decomp va=0x1404E74A0 symbol=Item_Background_1404E74A0 status=cleaned name=vgui::MenuItem::PaintBackground subsys=vgui_and_input
extern "C" void Item_Background_1404E74A0(Item* self)
{
    int width, height;
    auto panels = panels_14D40B358;
    panels->methods->Size(panels, self->methods->Handle(self), width, height);
    if (self->menu->columns)
    {
        int count = self->menu->methods->Count(self->menu, self->id);
        bool active = false;
        for (int i = 0; i < count; ++i)
        {
            int x, w;
            self->Bounds(i, x, w);
            if (self->menu->methods->Flags(self->menu, self->id, i) & 64)
                continue;
            u32 color;
            if (Current_1404E7BC0(self) == i && !self->menu->methods->Disabled(self->menu))
            {
                active = true;
                if (i >= 0 && self->play && (self->mask & 1u << (i & 31)) && self->last != i)
                    surface_14D40B3B0->methods->Sound(surface_14D40B3B0, "UI_Menu_Focus");
                color = self->selected;
                self->last = i;
            }
            else
                color = self->inactive;
            surface_14D40B3B0->methods->Color(surface_14D40B3B0, color);
            surface_14D40B3B0->methods->Fill(surface_14D40B3B0, x, 0, x + w, height);
        }
        if (!active)
            self->last = -1;
    }
    else
    {
        u32 color;
        if (self->armed && !self->menu->methods->Disabled(self->menu))
        {
            auto focus = input_14D40B3B8->methods->Focus(input_14D40B3B8);
            bool selected = self->methods->Focused(self);
            if (!selected && focus)
            {
                auto panels = panels_14D40B358;
                selected = panels->methods->Child(panels, focus, self->methods->Parent(self));
            }
            color = selected ? self->focus : self->normal;
        }
        else if (self->menu->methods->Selected(self->menu) == self && !self->menu->methods->Disabled(self->menu))
            color = self->selected;
        else
            color = self->background;
        surface_14D40B3B0->methods->Color(surface_14D40B3B0, color);
        surface_14D40B3B0->methods->Fill(surface_14D40B3B0, 0, 0, width, height);
    }
}
} // namespace src_m21

// --- Merged from zqui_label_narrow.cpp ---
namespace src_m22 {
// VGUI: constructs a vgui::Label control and registers its default handlers (narrow-string text).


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
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), bool key = false)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 7 : 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Color { byte r,g,b,a; };
struct Image
{
    struct Table
    {
        void* slots[5];
        void (*SetColor)(Image*, unsigned);
    }* methods;
};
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
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void Prepare_1404AB2C0(Label*);
extern "C" Image* Image_Init_1404FE4C0(void*, const char*);
extern "C" void SetText_1404FEE10(Image*, const char*, bool, bool);
extern "C" int AddImage_1404AC660(Label*, Image*, int);
extern "C" void Panel_Init_1404C1920(Label*, void*, const char*);
extern "C" Methods g_Methods_14137B380;
extern "C" const char* ClassName_1404AA9A0();
static bool g_MessagesRegistered_1696CC800;
static bool g_AnimationsRegistered_1696CC7F0;
static bool g_VariablesRegistered_1696CC7F4;
static bool g_Text_1696CC7F1, g_Hotkey_1696CC7F2, g_Vars_1696CC7F3;
extern "C" void Text_1404AE3C4();
extern "C" void Hotkey_1404AE3D0();
extern "C" void Vars_1404AE3DC();
}

// @decomp va=0x1404aaa00 symbol=Label_Init_1404AAA00 status=cleaned name=Label::Label subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Label* Label_Init_1404AAA00(Label* self, void* parent, const char* name, const char* text)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14137B380;
    if (!g_MessagesRegistered_1696CC800)
    {
        g_MessagesRegistered_1696CC800 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC7F0)
    {
        g_AnimationsRegistered_1696CC7F0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC7F4)
    {
        g_VariablesRegistered_1696CC7F4 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Text_1696CC7F1, "Label", "SetText", Text_1404AE3C4, true);
    Install(g_Hotkey_1696CC7F2, "Label", "Hotkey", Hotkey_1404AE3D0);
    Install(g_Vars_1696CC7F3, "Label", "DialogVariables", Vars_1404AE3DC, true);
    self->images = nullptr;
    _WriteBarrier();
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->font = nullptr;
    self->style = 0;
    self->target = -1;
    Prepare_1404AB2C0(self);
    void* memory = Memory()->Allocate(0x3c0);
    auto image = memory ? Image_Init_1404FE4C0(memory, text) : nullptr;
    self->text = image;
    Color color;
    color.r = 0; color.g = 0; color.b = 0; color.a = 0;
    image->methods->SetColor(image, *reinterpret_cast<unsigned*>(&color));
    SetText_1404FEE10(self->text, text, false, false);
    auto methods = self->methods;
    u16 hotkey;
    if (*text == '#')
        hotkey = methods->FindWide(self, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text));
    else
        hotkey = methods->FindNarrow(self, text);
    methods->SetHotkey(self, hotkey);
    self->currentWrap = self->wrap;
    self->currentCenter = self->center;
    self->methods->Layout(self, false, false);
    self->methods->Repaint(self);
    self->index = AddImage_1404AC660(self, self->text, 0);
    return self;
}
} // namespace src_m22

// --- Merged from zqui_label_settings.cpp ---
namespace src_m23 {
namespace
{

struct Color { byte r,g,b,a; };
struct KeyValues
{
    byte pad[24];
    union
    {
        int value;
        Color color;
    };
    byte gap[12];
    byte type;
};
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void SetBool(KeyValues* keys, const char* name, bool number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number ? 1 : 0;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, int number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, const char* text)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
        SetString_140474FD0(key, text);
}
struct Manager
{
    struct Table
    {
        void* pad[15];
        void* slot;
        int (*Scale)(Manager*, int, int);
    }* methods;
};
extern "C" Manager* manager_14D40B3A8;
struct Panel
{
    struct Table
    {
        void* pad[24];
        const char* (*Name)(Panel*);
        void* gap;
        int (*Scheme)(Panel*);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* pad[2];
        void (*SetPos)(Panels*, void*, int, int);
        void* gap[75];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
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

struct Image
{
    struct Table
    {
        void* pad[36];
        void (*Get)(Image*, char*, int);
    }* methods;
};
struct Label : Panel
{
    byte pad[0x278];
    int alignment;
    Image* image;
    byte gap[0x20];
    int x, y;
    byte gap2[0x10];
    int style;
    s64 associate;
    byte gap3[8];
    const char* font;
    const char* xboxFont;
    byte gap4[6];
    bool wrap, center, unused, wide, unused2, tall, unused3, noShortcut, proportional;
};
extern "C" void Panel_GetSettings_1404CBD80(Panel*, KeyValues*);
static FORCEINLINE int Compare(const char* a, const char* b, size_t length)
{
    size_t i = 0;
    while (length--)
    {
        int x = a[i];
        int y = b[i];
        ++i;
        if (x != y)
        {
            if (x >= 'a' && x <= 'z')
                x -= 32;
            if (y >= 'a' && y <= 'z')
                y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            break;
    }
    return 0;
}
}

// @decomp va=0x1404ACF90 symbol=Label_Settings_1404ACF90 status=cleaned name=vgui::Label::GetSettings subsys=vgui_and_input
extern "C" void Label_Settings_1404ACF90(Label* self, KeyValues* keys)
{
    Panel_GetSettings_1404CBD80(self, keys);
    char text[256];
    self->image->methods->Get(self->image, text, 255);
    if (Compare(text, "#var_", 5) == 0)
        Set(keys, "labelText", text + 5);
    else
        Set(keys, "labelText", text);
    const char* alignment;
    switch (self->alignment)
    {
    case 0: alignment = "north-west"; break;
    case 1: alignment = "north"; break;
    case 2: alignment = "north-east"; break;
    case 4: alignment = "center"; break;
    case 5: alignment = "east"; break;
    case 6: alignment = "south-west"; break;
    case 7: alignment = "south"; break;
    case 8: alignment = "south-east"; break;
    default: alignment = "west"; break;
    }
    Set(keys, "textAlignment", alignment);
    if (Resolve(self->associate))
    {
        auto associate = Resolve(self->associate);
        Set(keys, "associate", associate->methods->Name(associate));
    }
    Set(keys, "dulltext", self->style == 1);
    Set(keys, "brighttext", self->style == 2);
    if (self->font)
        Set(keys, "font", self->font);
    if (self->xboxFont)
        Set(keys, "xboxfont", self->xboxFont);
    SetBool(keys, "wrap", self->wrap);
    SetBool(keys, "centerwrap", self->center);
    int x;
    if (self->proportional)
    {
        auto manager = manager_14D40B3A8;
        x = manager->methods->Scale(manager, self->methods->Scheme(self), self->x);
    }
    else
        x = self->x;
    Set(keys, "textinsetx", x);
    int y = self->y;
    if (auto key = FindKey_1404744E0(keys, "textinsety", true))
    {
        key->type = 2;
        key->value = y;
    }
    SetBool(keys, "noshortcutsyntax", self->noShortcut);
    SetBool(keys, "auto_tall_tocontents", self->tall);
    SetBool(keys, "auto_wide_tocontents", self->wide);
    SetBool(keys, "use_proportional_insets", self->proportional);
}
} // namespace src_m23
