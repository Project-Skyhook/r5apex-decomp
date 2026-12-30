// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <float.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqsp_treemouse.cpp ---
namespace src_m0 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Tree
{
    void** methods;
    byte pad[0x27c - 8];
    byte flags;
};
struct Node
{
    void** methods;
    byte pad[0x27c - 8];
    int id;
    byte gap[0x2b0 - 0x280];
    bool expanded;
    byte spare[0x2e0 - 0x2b1];
    Tree* tree;
    int pending;
};
extern "C" Object* Input_14D40B3B8;
extern "C" Object* Manager_14D40B358;
extern "C" void SetExpanded_140505A20(Node*, bool);

static FORCEINLINE bool Down(int code)
{
    return Call<0x90, bool>(Input_14D40B3B8, code);
}
}

// @decomp va=0x140506f60 symbol=TreeMouse_140506F60 status=cleaned name=TreeViewItem::OnMousePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeMouse_140506F60(Node* self, int key)
{
    self->pending = 0;
    bool ctrl = Down(83) || Down(84);
    bool shift = Down(79) || Down(80);
    int x, y;
    Call<0x40, void>(Input_14D40B3B8, &x, &y);
    byte flags = self->tree->flags;
    if (key == 108)
    {
        int left, top;
        Object* manager = Manager_14D40B358;
        auto** methods = manager->methods;
        using GetPos = void (*)(Object*, void*, int*, int*);
        reinterpret_cast<GetPos>(methods[0x98 / 8])(manager, Call<0, void*>(self), &left, &top);
        x -= left;
        y -= top;
        if (x < 20)
        {
            if (flags & 8)
                SetExpanded_140505A20(self, !self->expanded);
        }
        else if (shift)
            Call<0x800, void>(self->tree, self->id);
        else if (Call<0x7f8, bool>(self->tree, self->id))
            self->pending = ctrl ? 1 : 2;
        else
            Call<0x7e0, void>(self->tree, self->id, !ctrl, true, true);
    }
    else if (key == 109)
    {
        Call<0x948, void>(self->tree, self->id);
        Call<0x940, void>(self->tree, self->id, x, y);
    }
}
} // namespace src_m0

// --- Merged from zqsp_treenode.cpp ---
namespace src_m1 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
        byte rest[0xf0 - 0x68];
        void (*SetVisible)(Manager*, void*, bool);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;

struct Tree
{
    struct Methods
    {
        byte pad[0x8d8];
        int (*RowHeight)(Tree*, int);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte pad[0x27c - 8];
    int id;
    byte pad2[0x10];
    Panel** children;
    byte pad3[0x10];
    int count;
    int reserved;
    bool expanded;
    byte pad4[0x2e0 - 0x2b1];
    Tree* tree;
    int data;
    unsigned flags;
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void SetVisible(bool shown)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetVisible(m, methods->GetHandle(this), shown);
    }
};
extern "C" void ShowNode_140505F00(Panel*, bool);
}

// @decomp va=0x140507290 symbol=LayoutNode_140507290 status=cleaned name=TreeViewItem::LayoutNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LayoutNode_140507290(Panel* self, int& skip, int& remaining, int x, int& y)
{
    auto* manager = Manager_14D40B358;
    auto* methods = manager->methods;
    if (self->flags & 2)
    {
        methods->SetVisible(manager, self->methods->GetHandle(self), false);
        self->SetPos(x, y);
        --remaining;
    }
    else
    {
        if (!skip)
        {
            methods->SetVisible(manager, self->methods->GetHandle(self), true);
            self->SetPos(x, y);
            y += self->tree->methods->RowHeight(self->tree, self->id);
            --remaining;
        }
        else
        {
            --skip;
            methods->SetVisible(manager, self->methods->GetHandle(self), false);
        }
        x += 20;
    }

    for (int i = 0; i < self->count; ++i)
    {
        if (remaining > 0 && self->expanded)
            LayoutNode_140507290(self->children[i], skip, remaining, x, y);
        else
        {
            auto* child = self->children[i];
            child->SetVisible(false);
            for (int j = 0; j < child->count; ++j)
            {
                u64 base;
                _addcarry_u64(0, reinterpret_cast<u64>(child->children), 0, &base);
                ShowNode_140505F00(reinterpret_cast<Panel**>(base)[j], false);
            }
        }
    }
}
} // namespace src_m1

// --- Merged from zqsp_uievent.cpp ---
namespace src_m2 {
namespace
{
struct Event
{
    int type, tick;
    int data, data2, data3;
};
struct Surface
{
    byte pad[0x118];
    void* window;
};
struct Input { void** methods; };
extern "C" Input* Input_14D4109E8;
extern "C" Input* System_14D40B350;
extern "C" bool Enabled_14171BC8F;
extern "C" void* Context_14D4109E0;

template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Input* self, Args... args)
{
    using Fn = Ret (*)(Input*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}

static FORCEINLINE bool IsKey(int code)
{
    return (code >= 0 && code <= 107) || (code >= 115 && code <= 308);
}
static FORCEINLINE bool IsMouse(int code)
{
    return code >= 108 && code <= 114;
}
}

// @decomp va=0x14053c6d0 symbol=DispatchUIEvent_14053C6D0 status=cleaned name=DispatchUIEvent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool DispatchUIEvent_14053C6D0(Surface* self, const Event& event)
{
    switch (event.type)
    {
    case 0:
        if (IsKey(event.data2))
            return Call<0x298, bool>(Input_14D4109E8, event.data2);
        if (IsMouse(event.data2))
            return Call<0x278, bool>(Input_14D4109E8, event.data2);
        return false;
    case 1:
        if (IsKey(event.data2))
            return Call<0x2b0, bool>(Input_14D4109E8, event.data2);
        if (IsMouse(event.data2))
            return Call<0x288, bool>(Input_14D4109E8, event.data2);
        return false;
    case 2:
        if (IsMouse(event.data2))
            return Call<0x280, bool>(Input_14D4109E8, event.data2);
        return false;
    case 3:
        if (event.data == 1)
            return Call<0x290, bool>(Input_14D4109E8, event.data3);
        if (event.data == 0)
            return Call<0x270, bool>(Input_14D4109E8, event.data2, event.data3, false);
        if (event.data >= 2)
            return Call<0x2c0, bool>(Input_14D4109E8, event.data - 2, event.data2);
        return false;
    case 102:
        return Call<0x2c8, bool>(Input_14D4109E8, 0, event.data);
    case 203:
        Call<0x2a0, void>(Input_14D4109E8, event.data);
        return true;
    case 202:
        Call<0x2a8, void>(Input_14D4109E8, u16(event.data));
        return true;
    case 201:
        if (!self->window)
            return false;
        if (Enabled_14171BC8F)
            Call<0x60, void>(System_14D40B350, self->window, Context_14D4109E0);
        else
            Call<0x60, void>(System_14D40B350, self->window, static_cast<void*>(nullptr));
        return true;
    case 205:
        Call<0xc8, void>(Input_14D4109E8, s64(event.data));
        return true;
    case 200:
        Call<0x270, bool>(Input_14D4109E8, event.data, event.data2, false);
        return true;
    case 204:
        Call<0x130, void>(Input_14D4109E8);
        return true;
    case 206:
        Call<0x138, void>(Input_14D4109E8);
        return true;
    case 207:
        Call<0x178, void>(Input_14D4109E8);
        return true;
    case 208:
        Call<0x148, void>(Input_14D4109E8);
        return true;
    case 209:
        Call<0x150, void>(Input_14D4109E8);
        return true;
    case 210:
        Call<0x158, void>(Input_14D4109E8);
        return true;
    case 211:
        Call<0x160, void>(Input_14D4109E8);
        return true;
    case 212:
        Call<0x168, void>(Input_14D4109E8);
        return true;
    case 213:
        Call<0x170, void>(Input_14D4109E8);
        return true;
    case 214:
        Call<0x180, void>(Input_14D4109E8);
        return true;
    case 100:
    case 103:
        return true;
    default:
        return false;
    }
}
} // namespace src_m2

// --- Merged from zqsp_vgui.cpp ---
namespace src_m3 {
// VGUI: constructs and initializes the global VGUI system state.

namespace VGuiState
{
struct Vector
{
    void* data;
    u64 capacity;
    u64 growth;
    int count;
    FORCEINLINE void Init()
    {
        data = nullptr;
        capacity = 0;
        growth = 0;
        count = 0;
    }
};
struct Tree
{
    void (*compare)();
    void* data;
    u64 capacity, growth;
    int root, count, freeHead, last;
    void* nodes;
    FORCEINLINE void Init(void (*fn)())
    {
        compare = fn;
        data = nullptr;
        capacity = 0;
        growth = 0;
        root = -1;
        count = 0;
        freeHead = -1;
        last = -1;
        nodes = nullptr;
    }
};
struct SmallTree
{
    void (*compare)();
    u64 buffer[3];
    u16 root, count, freeHead, last;
    FORCEINLINE void Init(void (*fn)())
    {
        compare = fn;
        buffer[0] = 0;
        buffer[1] = 0;
        buffer[2] = 0;
        root = 0xffff;
        count = 0;
        freeHead = 0xffff;
        last = 0xffff;
    }
};
struct __declspec(align(16)) System
{
    const void* tables[3];
    byte gap[12];
    float time;
    byte gap2[36];
    bool active;
    u64 handle;
    byte gap3[8];
    void* buffer;
    u64 size;
    byte gap4[8];
    void* owner;
    byte gap5[8];
    u64 token;
    int flags[8];
    bool valid;
    int mode;
    bool enabled;
    void* panel;
    byte gap6[8];
    int eventData[4];
    u64 eventGrowth;
    int eventCount;
    Vector pendingEvents;
    int state;
    void* client;
    int reserved, index;
    byte storage[0x10000];
    int count;
    byte gap7[16];
    int offset;
    bool dirty;
    byte gap8[87];
    void* current;
    int values[4];
    Vector queues[3];
    Tree registry;
    byte gap9[8];
    SmallTree panels;
    void* nodes;
    bool visible;
    int pos[2];
    bool pending;
    void* next;
    SmallTree controls;
    int slots[8];
    int status;
};
static_assert(offsetof(System, status) == 0x102e0, "VGUI state");
extern "C" System System_1641EE770;
extern "C" char* Name_141F0BFA8;
extern "C" const char Table_14139AA18[], Table_14139A188[], Table_14139A288[];
extern "C" void Compare_1401B3420();
extern "C" void Compare_140206820();
extern "C" void AssignText_14047FA30(char**, const char*, size_t);
}
using namespace VGuiState;

// @decomp va=0x14053cda0 symbol=ConstructVGuiSystem status=cleaned name=ConstructVGuiSystem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE System* ConstructVGuiSystem()
{
    auto& s = System_1641EE770;
    s.active = false;
    s.handle = 0;
    s.buffer = nullptr;
    s.size = 0;
    s.owner = nullptr;
    s.tables[0] = Table_14139AA18;
    s.tables[1] = Table_14139A188;
    s.tables[2] = Table_14139A288;
    _mm_store_si128(reinterpret_cast<__m128i*>(s.flags), _mm_setzero_si128());
    s.flags[4] = 0;
    s.flags[5] = 0;
    s.flags[6] = 0;
    s.flags[7] = 0;
    s.panel = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(s.eventData), _mm_setzero_si128());
    s.eventGrowth = 0;
    s.eventCount = 0;
    s.pendingEvents.Init();
    s.queues[0].Init();
    s.queues[1].Init();
    s.queues[2].Init();
    s.registry.Init(Compare_1401B3420);
    s.panels.Init(Compare_1401B3420);
    s.nodes = nullptr;
    s.visible = false;
    s.pos[0] = s.pos[1] = 0;
    s.pending = false;
    s.next = nullptr;
    s.controls.Init(Compare_140206820);
    s.slots[0] = 0;
    s.slots[1] = 0;
    s.slots[2] = 0;
    s.slots[3] = 0;
    s.slots[4] = 0;
    s.slots[5] = 0;
    s.slots[6] = 0;
    s.slots[7] = 0;
    s.status = 0;
    s.offset = 0;
    s.current = nullptr;
    s.state = 0;
    s.dirty = false;
    s.valid = false;
    s.client = nullptr;
    s.mode = 0;
    s.count = 0;
    memset(s.values, 0, sizeof(s.values));
    s.time = 0.f;
    s.index = -1;
    s.token = ~0ull;
    s.enabled = true;
    AssignText_14047FA30(&Name_141F0BFA8, "vgui", 5);
    return &s;
}
} // namespace src_m3

// --- Merged from zqui_bitmap.cpp ---
namespace src_m4 {
// VGUI: paints a vgui::Bitmap via the surface interface.

namespace
{
struct Vertex
{
    float x, y, u, v;
};
struct Surface
{
    struct Methods
    {
        void* slots[14];
        void (*SetColor)(Surface*, int, int, int, int);
        void* pad[28];
        void (*SetTexture)(Surface*, int);
        void (*TextureSize)(Surface*, int, int*, int*);
        void (*DrawTexture)(Surface*, int, int, int, int);
        void* pad2[6];
        int (*CreateTexture)(Surface*, bool);
        void* pad3[76];
        void (*DrawPolygon)(Surface*, int, Vertex*);
    }* methods;
};
struct Bitmap
{
    struct Methods
    {
        void* slots[3];
        void (*GetSize)(Bitmap*, int*, int*);
    }* methods;
    int texture;
    bool loaded, visible;
    byte reserved[10];
    int x, y;
    byte r, g, b, a;
    int reserved2;
    int width, height;
    int pad[2];
    int rotation;
};
extern "C" Surface* g_Surface_14D410958;
extern "C" void Load_14052A150(Bitmap*);
}

// @decomp va=0x140529e30 symbol=Bitmap_Paint_140529E30 status=cleaned name=vgui::Bitmap::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Bitmap_Paint_140529E30(Bitmap* self)
{
    if (!self->visible)
        return;
    if (self->texture == -1)
        self->texture = g_Surface_14D410958->methods->CreateTexture(g_Surface_14D410958, false);
    if (!self->loaded)
        Load_14052A150(self);
    g_Surface_14D410958->methods->SetColor(g_Surface_14D410958, self->r, self->g, self->b, self->a);
    g_Surface_14D410958->methods->SetTexture(g_Surface_14D410958, self->texture);
    if (!self->width)
        self->methods->GetSize(self, &self->width, &self->height);
    int h = self->height;
    if (!self->rotation)
        g_Surface_14D410958->methods->DrawTexture(g_Surface_14D410958, self->x, self->y, self->x + self->width, self->y + h);
    else
    {
        Vertex quad[4];
        quad[0].x = 0;
        quad[0].y = 0;
        quad[1].x = static_cast<float>(self->width);
        quad[1].y = 0;
        quad[2].x = static_cast<float>(self->width);
        quad[2].y = static_cast<float>(h);
        quad[3].x = 0;
        quad[3].y = static_cast<float>(h);
        switch (self->rotation)
        {
        case 1:
            quad[0].u = 1; quad[0].v = 0;
            quad[1].u = 1; quad[1].v = 1;
            quad[2].u = 0; quad[2].v = 1;
            quad[3].u = 0; quad[3].v = 0;
            break;
        case 2:
            quad[0].u = 0; quad[0].v = 1;
            quad[1].u = 0; quad[1].v = 0;
            quad[2].u = 1; quad[2].v = 0;
            quad[3].u = 1; quad[3].v = 1;
            break;
        case 3:
            quad[0].u = 1; quad[0].v = 1;
            quad[1].u = 0; quad[1].v = 1;
            quad[2].u = 0; quad[2].v = 0;
            quad[3].u = 1; quad[3].v = 0;
            break;
        }
        g_Surface_14D410958->methods->DrawPolygon(g_Surface_14D410958, 4, quad);
    }
}
} // namespace src_m4

// --- Merged from zqui_border.cpp ---
namespace src_m5 {
// Source Engine vgui: vgui::Border::ApplySchemeSettings implementation.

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


struct Scheme;
struct Border
{
    struct Methods
    {
        void* slots[4];
        void (*SetInset)(Border*, int, int, int, int);
        void (*GetInset)(Border*, int&, int&, int&, int&);
    }* methods;
    byte reserved[0x58];
    int backgroundType;
};
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void SetSide_14051A920(Border*, int, KeyValues*, Scheme*);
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



// @decomp va=0x14051a740 symbol=Border_ApplyScheme_14051A740 status=cleaned name=vgui::Border::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Border_ApplyScheme_14051A740(Border* self, Scheme* scheme, KeyValues* settings)
{
    const char* inset = GetString_140474AE0(settings, "inset", "0 0 0 0");
    int left, top, right, bottom;
    self->methods->GetInset(self, left, top, right, bottom);
    Scan_1401DBD60(inset, "%d %d %d %d", &left, &top, &right, &bottom);
    self->methods->SetInset(self, left, top, right, bottom);
    SetSide_14051A920(self, 0, FindKey_1404744E0(settings, "Left", false), scheme);
    SetSide_14051A920(self, 1, FindKey_1404744E0(settings, "Top", false), scheme);
    SetSide_14051A920(self, 2, FindKey_1404744E0(settings, "Right", false), scheme);
    SetSide_14051A920(self, 3, FindKey_1404744E0(settings, "Bottom", false), scheme);
    KeyValues* value = FindKey_1404744E0(settings, "backgroundtype", false);
    self->backgroundType = value ? ReadInt(value) : 0;
}
} // namespace src_m5

// --- Merged from zqui_build_menu.cpp ---
namespace src_m6 {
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


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" KeyValues* CreateText_140472DC0(void*, const char*, const char*, const char*);
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[14];
        bool (*Visible)(Panel*);
        void* slots3[6];
        Panel* (*Parent)(Panel*);
        void* slots4[195];
        void (*AddItem)(Panel*, const char*, KeyValues*, Panel*, KeyValues*);
        void* reserved;
        void* (*BuildGroup)(Panel*);
    }* methods;
    byte pad[0x78b];
    bool parents;
    s64 target;
};
struct Panels
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Panels*, void*);
        void* (*Child)(Panels*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
static FORCEINLINE int ChildCount(Panel* parent)
{
    auto panels = g_Panels_14D40B358;
    if (panels)
    {
        auto methods = panels->methods;
        return methods->Count(panels, parent->methods->Handle(parent));
    }
    return 0;
}
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, id);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
extern "C" byte panelType_1428825B0[], editableType_1428825D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" void Clear_14050CB80(Panel*);
static FORCEINLINE Panel* Editable(Panel* panel)
{
    return DynamicCast_14119FA5C(panel, 0, panelType_1428825B0, editableType_1428825D8, false);
}
static FORCEINLINE void Add(Panel* self, Panel* menu, Panel* panel, Panel* ptr)
{
    auto item = new KeyValues("Panel");
    if (auto key = FindKey_1404744E0(item, "ptr", true))
    {
        key->data = ptr;
        reinterpret_cast<byte*>(&key->type)[0] = 4;
    }
    const char* name = panel->methods->Name(panel) ? panel->methods->Name(panel) : "unnamed";
    auto mem = KeyValues::operator new(sizeof(KeyValues));
    auto message = mem ? CreateText_140472DC0(mem, "SetText", "text", name) : nullptr;
    menu->methods->AddItem(menu, name, message, self->methods->Parent(self), item);
}
}

// @decomp va=0x1404913A0 symbol=Build_Menu_1404913A0 status=cleaned name=vgui::BuildDialog::PopulatePanelMenu subsys=vgui_and_input
extern "C" void Build_Menu_1404913A0(Panel* self, Panel* menu)
{
    Clear_14050CB80(menu);
    if (!Resolve(self->target))
        return;
    if (self->parents)
    {
        Panel* target = Resolve(self->target);
        for (Panel* parent = target->methods->Parent(target); parent; parent = parent->methods->Parent(parent))
        {
            auto panel = Editable(parent);
            if (panel && panel->methods->BuildGroup(panel))
                Add(self, menu, panel, parent);
        }
    }
    else
    {
        int count = ChildCount(Resolve(self->target));
        for (int i = 0; i < count; ++i)
        {
            auto target = Resolve(self->target);
            auto panels = g_Panels_14D40B358;
            auto methods = panels->methods;
            auto handle = methods->Child(panels, target->methods->Handle(target), i);
            auto panel = Editable(methods->Resolve(panels, handle, g_Module_167F4FAF0));
            if (panel && panel->methods->Visible(panel) && panel->methods->BuildGroup(panel))
                Add(self, menu, panel, panel);
        }
    }
}
} // namespace src_m6

// --- Merged from zqui_build_read.cpp ---
namespace src_m7 {
namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[176];
    void (*Size)(Label*, bool);
    void* slots250[6];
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
        void* unused;
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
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
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    SetText_1404FEE10(label->text, token, args, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct KeyValues;
struct Panel {
    struct Methods {
        void* a[24];
        const char* (*Name)(Panel*);
        const char* (*Class)(Panel*);
        void* b[70];
        void (*Settings)(Panel*, KeyValues*);
    }* methods;
};
struct Entry {
    struct Methods {
        void* a[240];
        void (*Text)(Entry*, const wchar_t*);
    }* methods;
};
struct Check {
    struct Methods {
        void* a[280];
        void (*Set)(Check*, int);
    }* methods;
};
struct Toggle {
    byte pad[0x770];
    Check* control;
};
struct Field {
    void* panel;
    Entry* entry;
    Toggle* toggle;
    Label* label;
    char key[64];
    int type;
};
struct Fields {
    Field* data;
    s64 capacity, grow;
    int size;
    int reserved;
    KeyValues* config;
};
struct Dialog {
    byte pad[0x3d8];
    Label* title;
    byte gap[16];
    Fields* fields;
};
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* Get_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Integer_1411ADD80(const char*);
}

// @decomp va=0x1404946e0 symbol=Build_Read_1404946E0 status=cleaned name=vgui::BuildModeDialog::ReadPanel subsys=vgui_and_input
extern "C" void Build_Read_1404946E0(Dialog* self, Panel* panel)
{
    auto settings = Find_1404744E0(self->fields->config, panel->methods->Name(panel), true);
    panel->methods->Settings(panel, settings);
    for (int i = 0; i < self->fields->size; ++i)
    {
        auto value = Get_140474AE0(settings, self->fields->data[i].key, "");
        auto& field = self->fields->data[i];
        switch (field.type)
        {
        case 4:
        case 5:
        {
            int state = Integer_1411ADD80(value);
            auto check = field.toggle->control;
            check->methods->Set(check, state);
            break;
        }
        case 6:
            Update(field.label, value, nullptr, 0);
            break;
        default:
        {
            wchar_t wide[512];
            g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, value, wide, sizeof(wide));
            field.entry->methods->Text(field.entry, wide);
            break;
        }
        }
    }
    char title[512];
    Format_14047CBE0(title, sizeof(title), "%s: '%s'", panel->methods->Class(panel), panel->methods->Name(panel));
    Update(self->title, title, nullptr, 0);
    self->title->methods->Size(self->title, false);
}
} // namespace src_m7

// --- Merged from zqui_button_fire.cpp ---
namespace src_m8 {
// VGUI: fires action signals and handles URL commands for vgui::Button.

namespace
{
struct KeyValues
{
    byte reserved[3], low;
    byte pad[0x14];
    int integer;
    byte pad2[12];
    byte type, flags;
    u16 high;
};
struct Keys
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Name)(Keys*, int);
    }* methods;
};
struct Button
{
    struct Methods
    {
        void* slots[56];
        void (*PostAction)(Button*, KeyValues*);
    }* methods;
    byte reserved[0x320];
    KeyValues* command;
};
extern "C" Keys g_KeySystem_141F105C0;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

struct System
{
    struct Methods
    {
        void* slots[3];
        void (*Execute)(System*, const char*, const char*);
    }* methods;
};
extern "C" System* g_System_14D40B370;
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" KeyValues* CopyAction_140475760(KeyValues*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void* _alloca(size_t);

static FORCEINLINE bool UrlPrefix(const char* text, size_t left = 4)
{
    const char* prefix = "url ";
    size_t offset = size_t(text) - size_t(prefix);
    do
    {
        int a = *reinterpret_cast<const char*>(size_t(prefix) + offset);
        --left;
        int b = *prefix++;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    } while (left);
    return true;
}
}

// @decomp va=0x140498f70 symbol=Button_FireActionSignal_140498F70 status=cleaned name=vgui::Button::FireActionSignal subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_FireActionSignal_140498F70(Button* self)
{
    auto kv = self->command;
    if (!kv)
        return;
    auto name = g_KeySystem_141F105C0.methods->Name(&g_KeySystem_141F105C0, (kv->high << 8) | kv->low);
    if (!Compare_140466D30(name, "command"))
    {
        auto text = GetString_140474AE0(self->command, "command", "");
        if (UrlPrefix(text) && Find_14119E548(text, "://"))
        {
            auto system = g_System_14D40B370;
            auto methods = system->methods;
            methods->Execute(system, "open", GetString_140474AE0(self->command, "command", "      ") + 4);
        }
        if (text[0] == '#' && text[1] == '#')
        {
            text += 2;
            if (auto end = Find_14119E548(text, "##"))
            {
                auto copy = CopyAction_140475760(self->command);
                size_t len = end - text;
                char* command = (char*)_alloca((len + 16) & ~size_t(15));
                Format_14047CBE0(command, len + 1, "%.*s", len, text);
                if (auto field = FindKey_1404744E0(copy, "command", true))
                    SetString_140474FD0(field, command);
                self->methods->PostAction(self, copy);
                return;
            }
        }
    }
    self->methods->PostAction(self, CopyAction_140475760(self->command));
}

// @decomp va=0x140925cc0 symbol=FireClientButtonAction_140925CC0 status=cleaned name=FireClientButtonAction subsys=client_entities
extern "C" DECOMP_NOINLINE void FireClientButtonAction_140925CC0(Button* self)
{
    auto kv = self->command;
    if (!kv)
        return;
    auto name = g_KeySystem_141F105C0.methods->Name(&g_KeySystem_141F105C0, (kv->high << 8) | kv->low);
    if (!Compare_140466D30(name, "command"))
    {
        size_t limit = 4;
        if (UrlPrefix(GetString_140474AE0(self->command, "command", ""), limit) &&
            Find_14119E548(GetString_140474AE0(self->command, "command", ""), "://"))
        {
            auto system = g_System_14D40B370;
            auto methods = system->methods;
            methods->Execute(system, "open", GetString_140474AE0(self->command, "command", "      ") + 4);
        }
    }
    self->methods->PostAction(self, CopyAction_140475760(self->command));
}
} // namespace src_m8

// --- Merged from zqui_button_request.cpp ---
namespace src_m9 {
// VGUI: responds to RequestInfo queries such as CanBeDefaultButton for vgui::Button.

namespace
{
struct KeyValues
{
    byte reserved[3], low;
    byte pad[0x14];
    int integer;
    byte pad2[12];
    byte type, flags;
    u16 high;
};
struct Keys
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Name)(Keys*, int);
    }* methods;
};
struct Button
{
    struct Methods
    {
        void* slots[287];
        bool (*State)(Button*);
        void* unused[13];
        bool (*CanDefault)(Button*);
    }* methods;
    byte reserved[0x320];
    KeyValues* command;
};
extern "C" Keys g_KeySystem_141F105C0;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" bool LabelRequest_1404AC490(Button*, KeyValues*);

static FORCEINLINE const char* Name(KeyValues* kv)
{
    return kv ? g_KeySystem_141F105C0.methods->Name(&g_KeySystem_141F105C0, (kv->high << 8) | kv->low) : "";
}

static FORCEINLINE void SetInt(KeyValues* kv, const char* name, int n)
{
    if (auto field = FindKey_1404744E0(kv, name, true))
    {
        field->integer = n;
        field->type = 2;
    }
}
}

// @decomp va=0x140499190 symbol=Button_RequestInfo_140499190 status=cleaned name=Button_RequestInfo subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Button_RequestInfo_140499190(Button* self, KeyValues* kv)
{
    if (!Compare_140466D30(Name(kv), "CanBeDefaultButton"))
    {
        SetInt(kv, "result", self->methods->CanDefault(self) ? 1 : 0);
        return true;
    }
    if (!Compare_140466D30(Name(kv), "GetState"))
    {
        SetInt(kv, "state", self->methods->State(self));
        return true;
    }
    if (!Compare_140466D30(Name(kv), "GetCommand"))
    {
        if (self->command)
        {
            const char* text = GetString_140474AE0(self->command, "command", "");
            if (auto field = FindKey_1404744E0(kv, "command", true))
                SetString_140474FD0(field, text);
        }
        else if (auto field = FindKey_1404744E0(kv, "command", true))
            SetString_140474FD0(field, "");
        return true;
    }
    return LabelRequest_1404AC490(self, kv);
}
} // namespace src_m9

// --- Merged from zqui_button_settings.cpp ---
namespace src_m10 {
// Source Engine vgui: vgui::Button::ApplySettings implementation.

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


struct Button
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(Button*);
        void* slots27[259];
        void (*SetSelected)(Button*, bool);
        void* slots287[10];
        void (*SetClickEnabled)(Button*, int, bool);
        void* slot298;
        void (*SetActivationType)(Button*, int);
        void* slot300;
        bool (*CanBeDefault)(Button*);
        void (*SetDefault)(Button*, int);
        void* slots303[13];
        void (*SetCommand)(Button*, const char*);
    }* methods;
    byte reserved[0x108 - 8];
    byte flags;
    byte reserved2[0x370 - 0x109];
    u16 armed, depressed, released;
    bool hasSelection, pad, rightClick, middleClick, doubleClick;
};

struct Scheme;
struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
    }* methods;
};
struct SymbolTable;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" SymbolTable g_Symbols_1641E4FB0;
extern "C" void LabelApplySettings_1404AD440(Button*, KeyValues*);
extern "C" u16* AddSymbol_140480280(SymbolTable*, u16*, const char*);
extern "C" void ApplyChildGroup_1404998C0(Button*, KeyValues*, Scheme*, const char*, int);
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



// @decomp va=0x140499450 symbol=Button_ApplySettings_140499450 status=cleaned name=vgui::Button::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_ApplySettings_140499450(Button* self, KeyValues* settings)
{
    LabelApplySettings_1404AD440(self, settings);
    const char* text = GetString_140474AE0(settings, "command", "");
    if (*text)
        self->methods->SetCommand(self, text);
    KeyValues* value = FindKey_1404744E0(settings, "default", false);
    if (value && ReadInt(value) && self->methods->CanBeDefault(self))
        self->methods->SetDefault(self, 1);
    value = FindKey_1404744E0(settings, "selected", false);
    if (value)
    {
        int selected = ReadInt(value);
        if (selected != -1)
        {
            self->methods->SetSelected(self, selected != 0);
            self->hasSelection = true;
        }
    }
    u16 symbol;
    text = GetString_140474AE0(settings, "sound_armed", "");
    if (*text)
        self->armed = *AddSymbol_140480280(&g_Symbols_1641E4FB0, &symbol, text);
    text = GetString_140474AE0(settings, "sound_depressed", "");
    if (*text)
        self->depressed = *AddSymbol_140480280(&g_Symbols_1641E4FB0, &symbol, text);
    text = GetString_140474AE0(settings, "sound_released", "");
    if (*text)
        self->released = *AddSymbol_140480280(&g_Symbols_1641E4FB0, &symbol, text);

    text = GetString_140474AE0(settings, "consoleStyle", "");
    if (*text)
    {
        self->flags |= 8;
        self->methods->SetActivationType(self, 1);
    }
    auto* manager = g_SchemeManager_14D40B3A8;
    Scheme* scheme = manager->methods->GetScheme(manager, self->methods->GetScheme(self));
    if (!scheme)
        return;
    value = FindKey_1404744E0(settings, "rightClickEvents", false);
    self->rightClick = (value ? ReadInt(value) : 0) != 0;
    if (self->rightClick)
        self->methods->SetClickEnabled(self, 109, true);
    value = FindKey_1404744E0(settings, "middleClickEvents", false);
    self->middleClick = (value ? ReadInt(value) : 0) != 0;
    if (self->middleClick)
        self->methods->SetClickEnabled(self, 110, true);
    value = FindKey_1404744E0(settings, "doubleClickEvents", false);
    self->doubleClick = (value ? ReadInt(value) : 0) != 0;
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupAlways", 0);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupNormal", 1);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupDisabled", 2);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupFocused", 3);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupSelected", 4);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupLocked", 5);
    ApplyChildGroup_1404998C0(self, settings, scheme, "childGroupNew", 6);
}
} // namespace src_m10

// --- Merged from zqui_button_states.cpp ---
namespace src_m11 {
// VGui: panel sizing/layout and button state update helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[62];
        bool (*Enabled)(Panel*);
        void* slots1[188];
        void (*Layout)(Panel*);
        void* slots2[56];
        void (*SetState)(Panel*, int, bool);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(Manager*, void*, int, int);
    }* methods;
};
extern "C" Manager* g_PanelManager_14D40B358;
}

// @decomp va=0x1404e53b0 symbol=Panel_SizeAndLayout_1404E53B0 status=cleaned name=Panel_SizeAndLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SizeAndLayout_1404E53B0(Panel* self, int wide, int tall)
{
    auto manager = g_PanelManager_14D40B358;
    manager->methods->SetSize(manager, self->methods->Handle(self), wide, tall);
    self->methods->Layout(self);
}

// @decomp va=0x140497fc0 symbol=Button_UpdateStates_140497FC0 status=cleaned name=Button_UpdateStates subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_UpdateStates_140497FC0(Panel* panel)
{
    if (panel->methods->Enabled(panel))
    {
        panel->methods->SetState(panel, 1, true);
        panel->methods->SetState(panel, 3, false);
        panel->methods->SetState(panel, 2, false);
    }
    else
    {
        panel->methods->SetState(panel, 1, false);
        panel->methods->SetState(panel, 3, false);
        panel->methods->SetState(panel, 2, true);
    }
}
} // namespace src_m11

// --- Merged from zqui_cancel_animation.cpp ---
namespace src_m12 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[23];
        const char* (*Name)(Panel*);
    }* methods;
};
struct VGui {
    struct Methods {
        void* slots[19];
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct Command {
    int type;
    u16 event;
    byte pad[10];
    s64 target;
};
struct Animation {
    s64 target;
    u16 event;
    byte pad[62];
};
template<class T> struct Vector {
    T* data;
    byte pad[16];
    int count;
    FORCEINLINE void Remove(int index)
    {
        ptrdiff_t remaining = count - index - 1;
        if (remaining > 0)
            memmove(&data[index], &data[index + 1], remaining * sizeof(T));
        --count;
    }
};
struct Controller {
    byte pad[0x2a0];
    Vector<Animation> animations;
    Vector<Command> commands;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" Panel* FindChild_1404C4D30(Panel*, const char*, bool);
struct PanelSystem {
    struct Methods {
        void* slots[33];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE Panel* Find(Panel* menu, const char* name)
{
    for (int i = 0; i < Count(menu); ++i)
    {
        Panel* child = Child(menu, i);
        if (child)
        {
            if (!Compare_140466D30(child->methods->Name(child), name))
                return child;
            if (auto nested = FindChild_1404C4D30(child, name, true))
                return nested;
        }
    }
    return nullptr;
}
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

// @decomp va=0x1404879a0 symbol=Animation_Cancel_1404879A0 status=cleaned name=vgui::AnimationController::StopAnimationSequence subsys=vgui_and_input
extern "C" void Animation_Cancel_1404879A0(Controller* self, u16 event, Panel* owner)
{
    for (int i = 0; i < self->commands.count; ++i)
    {
        auto& command = self->commands.data[i];
        if (command.event == event && (!owner || Resolve(command.target) == owner))
        {
            self->commands.Remove(i);
            --i;
        }
    }
    for (int i = 0; i < self->animations.count; ++i)
    {
        auto& animation = self->animations.data[i];
        if (animation.event != event)
            continue;
        if (owner)
        {
            auto panel = Resolve(animation.target);
            if (!panel || Find(owner, panel->methods->Name(panel)) != panel)
                continue;
        }
        self->animations.Remove(i);
        --i;
    }
}
} // namespace src_m12

// --- Merged from zqui_check_init.cpp ---
namespace src_m13 {
// VGUI: constructs a vgui::CheckButton control and registers its default handlers.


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
    unsigned short index1, index2, index3, index4, flags, reserved;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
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
    message.type1 = key ? 5 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = message.index2 = 0;
    message.index3 = message.index4 = 0;
    message.flags = message.reserved = 0;
    AddMessage_1402227B0(map, &message);
}

struct Color
{
    byte r, g, b, a;
    Color(byte red=0, byte green=0, byte blue=0, byte alpha=0) : r(red), g(green), b(blue), a(alpha) {}

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Toggle;
struct Image;
struct Methods
{
    void* pad[5];
    void (*update)(Toggle*);
    void* pad1[0x42];
    void (*layout)(Toggle*, bool, bool);
    void* pad2[0xcd];
    void (*ensure)(Toggle*, int);
};
struct ImageSlot
{
    Image* image;
    short spacing;
    byte pad[6];
};
struct Toggle
{
    Methods* methods;
    byte pad[0x278];
    int alignment;
    int unused;
    Image* text;
    ImageSlot* images;
    byte pad1[0x2c];
    int textIndex;
    byte pad2[0x68];
    int activation;
    byte pad3[0x140];
    bool checkable;
    byte pad4[3];
    Image* mark;
    Color colors[4];
};
struct Memory
{
    virtual void unused() = 0;
    virtual void* alloc(size_t) = 0;
};
extern "C" Memory* g_Allocator_14D40B538;
extern "C" Memory* GetAllocator_140462930();
extern "C" void ToggleButton_Init_140501920(Toggle*, void*, const char*, const char*);
struct Image
{
    void* methods;
    byte pad[8];
    int width, height;
    byte pad2[0x1c];
    int maxWidth;
    byte pad3[0x18];
    byte flags;
    byte pad4[0x36f];
    unsigned colors[5];
    Toggle* owner;
};
extern "C" void InitImage_1404FE4C0(Image*, const wchar_t*);
extern "C" void* g_Image_141371A10;
extern "C" Methods g_Methods_141371B60;
extern "C" const char* ClassName_140281BA0();
static bool g_MessagesRegistered_1696CC6F9;
static bool g_AnimationsRegistered_1696CC6FB;
static bool g_VariablesRegistered_1696CC6FA;
extern "C" void Checked_140496C60();
static bool g_Checked_1696CC6F8;
}

// @decomp va=0x14049a740 symbol=CheckButton_Init_14049A740 status=cleaned name=CheckButton::CheckButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Toggle* CheckButton_Init_14049A740(Toggle* self, void* parent, const char* name, const char* text)
{
    ToggleButton_Init_140501920(self, parent, name, text);
    self->methods = &g_Methods_141371B60;
    if (!g_MessagesRegistered_1696CC6F9)
    {
        g_MessagesRegistered_1696CC6F9 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CheckButton");
        entry->className = ClassName_140281BA0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ToggleButton");
    }

    if (!g_AnimationsRegistered_1696CC6FB)
    {
        g_AnimationsRegistered_1696CC6FB = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CheckButton");
        entry->className = ClassName_140281BA0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ToggleButton");
    }

    if (!g_VariablesRegistered_1696CC6FA)
    {
        g_VariablesRegistered_1696CC6FA = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CheckButton");
        entry->className = ClassName_140281BA0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ToggleButton");
    }

    Install(g_Checked_1696CC6F8, "CheckButton", "CheckButtonChecked", Checked_140496C60, "panel");
    *reinterpret_cast<unsigned*>(&self->colors[0]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[1]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[2]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[3]) = 0;
    self->alignment = 3;
    self->methods->update(self);
    Memory* memory = g_Allocator_14D40B538;
    self->checkable = true;
    if (!memory)
        g_Allocator_14D40B538 = memory = GetAllocator_140462930();
    Image* mark = (Image*)memory->alloc(sizeof(Image));
    if (mark)
    {
        InitImage_1404FE4C0(mark, L"g");
        mark->methods = &g_Image_141371A10;
        mark->colors[0] = 0;
        mark->colors[1] = 0;
        mark->colors[2] = 0;
        mark->colors[3] = 0;
        mark->owner = self;
        mark->colors[4] = 0;
        mark->width = 20;
        mark->height = 13;
        _WriteBarrier();
        mark->flags |= 1;
        mark->maxWidth = 20;
    }
    else
        mark = nullptr;
    self->mark = mark;
    if (self->textIndex != 1)
    {
        self->methods->ensure(self, 1);
        if (self->textIndex >= 0)
            self->images[self->textIndex].image = nullptr;
        self->images[1].image = self->text;
        self->textIndex = 1;
    }
    mark = self->mark;
    self->methods->ensure(self, 0);
    if (self->images[0].image != mark || self->images[0].spacing != 6)
    {
        self->images[0].image = mark;
        self->images[0].spacing = 6;
        self->methods->layout(self, false, false);
    }
    self->colors[0] = Color(196, 181, 80, 255);
    self->colors[1] = Color(130, 130, 130, 255);
    self->colors[2] = Color(62, 70, 55, 255);
    return self;
}
} // namespace src_m13

// --- Merged from zqui_checkbox.cpp ---
namespace src_m14 {
// Source Engine vgui: vgui::CheckButton::ApplySchemeSettings implementation.

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slots[3];
        int (*GetFont)(Scheme*, const char*, bool);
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
struct Image
{
    struct Methods
    {
        void* slots[2];
        void (*GetSize)(Image*, int&, int&);
        void* unused;
        void (*SetSize)(Image*, int, int);
        void* reserved[33];
        void (*SetFont)(Image*, int);
    }* methods;
    byte pad[0x3c0 - 8];
    Color border1, border2, check, background;
};
struct CheckButton
{
    struct Methods
    {
        void* slots0[27];
        bool (*IsProportional)(CheckButton*);
        void* slots28[39];
        void (*SetFgColor)(CheckButton*, Color);
        void* slots68[9];
        void (*SetPaintBackgroundEnabled)(CheckButton*, bool);
        void* slots78[14];
        Color* (*GetColorOrDefault)(CheckButton*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(CheckButton*, Color*, const char*, Scheme*);
        void* slots94[148];
        void (*SetAlignment)(CheckButton*, int);
        void* slots243[18];
        void (*SetImage)(CheckButton*, int, Image*, int);
        void* slots262[43];
        void (*SetDefaultColor)(CheckButton*, Color, Color);
        void (*SetArmedColor)(CheckButton*, Color, Color);
        void (*SetDepressedColor)(CheckButton*, Color, Color);
    }* methods;
    byte pad[0xe0 - 8];
    Color fg, bg;
    byte pad2[0x35c - 0xe8];
    Color armedBg;
    byte pad3[0x46b - 0x360];
    Color toggleText;
    byte pad4[0x478 - 0x46f];
    Image* image;
    Color selectedFg, disabledFg, disabledBg, highlightFg;
};
extern "C" void ApplyButtonScheme_1404986D0(CheckButton*, Scheme*);
}


// @decomp va=0x14049aac0 symbol=CheckButton_ApplyScheme_14049AAC0 status=cleaned name=vgui::CheckButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CheckButton_ApplyScheme_14049AAC0(CheckButton* button, Scheme* scheme)
{
    ApplyButtonScheme_1404986D0(button, scheme);
    union { Color color; int height; };
    Color armed;
    Color depressed;
    union { Color other; int width; u64 storage; };
    button->toggleText = *button->methods->GetColor(button, &color, "ToggleButton.SelectedTextColor", scheme);
    auto methods = button->methods;
    Color bg = button->bg;
    methods->SetDefaultColor(button, *methods->GetColor(button, &color, "CheckButton.TextColor", scheme), bg);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->image->background = *button->methods->GetColorOrDefault(button, &color, "CheckButton.BgColor", color, scheme);
    color.r = 20; color.g = 20; color.b = 20; color.a = 255;
    button->image->border1 = *button->methods->GetColorOrDefault(button, &color, "CheckButton.Border1", color, scheme);
    color.r = 90; color.g = 90; color.b = 90; color.a = 255;
    button->image->border2 = *button->methods->GetColorOrDefault(button, &color, "CheckButton.Border2", color, scheme);
    color.r = 20; color.g = 20; color.b = 20; color.a = 255;
    button->image->check = *button->methods->GetColorOrDefault(button, &color, "CheckButton.Check", color, scheme);
    button->selectedFg = *button->methods->GetColorOrDefault(button, &other, "CheckButton.SelectedTextColor",
        *button->methods->GetColor(button, &color, "ControlText", scheme), scheme);
    color.r = 130; color.g = 130; color.b = 130; color.a = 255;
    button->disabledFg = *button->methods->GetColorOrDefault(button, &color, "CheckButton.DisabledFgColor", color, scheme);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->disabledBg = *button->methods->GetColorOrDefault(button, &color, "CheckButton.DisabledBgColor", color, scheme);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->methods->GetColorOrDefault(button, &armed, "CheckButton.ArmedBgColor", color, scheme);
    button->methods->SetArmedColor(button, button->fg, armed);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->methods->GetColorOrDefault(button, &depressed, "CheckButton.DepressedBgColor", color, scheme);
    button->methods->SetDepressedColor(button, button->fg, depressed);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->highlightFg = *button->methods->GetColorOrDefault(button, &color, "CheckButton.HighlightFgColor", color, scheme);

    button->methods->SetAlignment(button, 3);
    auto* imageMethods = button->image->methods;
    int font = scheme->methods->GetFont(scheme, "Marlett", button->methods->IsProportional(button));
    imageMethods->SetFont(button->image, font);
    Image* image = button->image;
    image->methods->GetSize(image, width, height);
    image->methods->SetSize(image, width, height);
    button->methods->SetImage(button, 0, button->image, 6);
    button->methods->SetPaintBackgroundEnabled(button, false);
}
} // namespace src_m14

// --- Merged from zqui_clear_buffers.cpp ---
namespace src_m15 {
// VGui: clears panel backing buffers.

namespace
{
struct Vector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct PanelBuffer
{
    void* owner;
    Vector values;
};

struct PanelBuffers
{
    PanelBuffer* entries;
    s64 capacity;
    s64 growSize;
    int count;
};
}

// @decomp va=0x140489ff0 symbol=ClearPanelBuffers_140489ff0 status=cleaned name=ClearPanelBuffers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearPanelBuffers_140489ff0(PanelBuffers* buffers)
{
    for (int index = buffers->count - 1; index >= 0; --index)
        buffers->entries[index].values.Destroy();
    buffers->count = 0;
}
} // namespace src_m15

// --- Merged from zqui_combo_init.cpp ---
namespace src_m16 {
// VGUI: constructs a vgui::ComboBox control and registers its default handlers.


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

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr, int type = 2)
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
    message.type1 = key ? type : 0;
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
struct Methods;
struct ComboBox;
struct Menu
{
    struct Table
    {
        void* slots[54];
        void (*SetTarget)(Menu*, ComboBox*);
        void* other[221];
        void (*SetLines)(Menu*, int);
        void (*SetType)(Menu*, int);
    }* methods;
};
struct ArrowButton
{
    struct Table
    {
        void* slots[54];
        void (*SetTarget)(ArrowButton*, ComboBox*);
        void* other[261];
        void (*SetCommand)(ArrowButton*, const char*);
    }* methods;
    byte pad[0x328];
    int activation;
    byte other[0x134];
    int state;
};
struct ComboBox
{
    Methods* methods;
    byte pad[0x768];
    Menu* menu;
    ArrowButton* button;
    bool open;
    int direction, offset;
};
extern "C" ArrowButton::Table g_ArrowMethods_141372690;
extern "C" void TextEntry_Init_1404EF2C0(ComboBox*, void*, const char*);
extern "C" void Button_Init_140496FF0(ArrowButton*, ComboBox*, const char*, const char*, void*, const char*);
extern "C" Menu* Menu_Init_14050C1B0(void*, ComboBox*, const char*);
extern "C" void SetEditable_1404F5150(ComboBox*, bool);
extern "C" void SetMultiline_1404F8520(ComboBox*, bool);
extern "C" Methods g_Methods_1413730A0;
extern "C" const char* ClassName_14049B0A0();
static bool g_MessagesRegistered_1696CC708;
static bool g_AnimationsRegistered_1696CC6FC;
static bool g_VariablesRegistered_1696CC718;
static bool g_ActivateItem_1696CC6FD;
extern "C" void ActivateItem_14049CA34();
static bool g_MenuClose_1696CC70A;
extern "C" void MenuClose_14049CA1C();
static bool g_MenuItemSelected_1696CC709;
extern "C" void MenuItemSelected_14049CA28();
static bool g_SetText_1696CC70B;
extern "C" void SetText_140496BE8();
}

// @decomp va=0x14049b3c0 symbol=ComboBox_Init_14049B3C0 status=cleaned name=ComboBox::ComboBox subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ComboBox* ComboBox_Init_14049B3C0(ComboBox* self, void* parent, const char* name, int lines, bool editable)
{
    TextEntry_Init_1404EF2C0(self, parent, name);
    self->methods = &g_Methods_1413730A0;
    if (!g_MessagesRegistered_1696CC708)
    {
        g_MessagesRegistered_1696CC708 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ComboBox");
        entry->className = ClassName_14049B0A0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "TextEntry");
    }

    if (!g_AnimationsRegistered_1696CC6FC)
    {
        g_AnimationsRegistered_1696CC6FC = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ComboBox");
        entry->className = ClassName_14049B0A0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "TextEntry");
    }

    if (!g_VariablesRegistered_1696CC718)
    {
        g_VariablesRegistered_1696CC718 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ComboBox");
        entry->className = ClassName_14049B0A0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "TextEntry");
    }

    Install(g_ActivateItem_1696CC6FD, "ComboBox", "ActivateItem", ActivateItem_14049CA34, "itemID", 2);
    Install(g_MenuClose_1696CC70A, "ComboBox", "MenuClose", MenuClose_14049CA1C);
    Install(g_MenuItemSelected_1696CC709, "ComboBox", "MenuItemSelected", MenuItemSelected_14049CA28);
    Install(g_SetText_1696CC70B, "ComboBox", "SetText", SetText_140496BE8, "text", 8);
    SetEditable_1404F5150(self, editable);
    SetMultiline_1404F8520(self, false);

    void* memory = Memory()->Allocate(0x598);
    auto menu = memory ? Menu_Init_14050C1B0(memory, self, nullptr) : nullptr;
    self->menu = menu;
    menu->methods->SetTarget(menu, self);
    self->menu->methods->SetType(self->menu, 2);

    auto button = static_cast<ArrowButton*>(Memory()->Allocate(0x470));
    if (button)
    {
        Button_Init_140496FF0(button, self, nullptr, "u", nullptr, nullptr);
        button->methods = &g_ArrowMethods_141372690;
        _ReadWriteBarrier();
        button->state = 0;
        button->activation = 1;
    }
    else
        button = nullptr;
    self->button = button;
    button->methods->SetCommand(button, "ButtonClicked");
    self->button->methods->SetTarget(self->button, self);
    self->menu->methods->SetLines(self->menu, lines);
    self->open = false;
    self->direction = 3;
    self->offset = 0;
    return self;
}
} // namespace src_m16

// --- Merged from zqui_controller_dtor.cpp ---
namespace src_m17 {
// Destroys a VGUI AnimationController, freeing its sequences, panel buffers, and base panel.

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

struct AnimationController
{
    struct Methods* methods;
    byte base[0x278];
    List lists[3];
    u16 names[8];
    List sequences;
};

extern "C" Methods Methods_14136D7F8;
extern "C" void ClearPanelBuffers_140489ff0(List*);
extern "C" void Panel_Destroy_1404C3050(AnimationController*);
}

// @decomp va=0x140484b60 symbol=DestroyObject_140484B60 status=cleaned name=AnimationController_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyObject_140484B60(AnimationController* self)
{
    self->methods = &Methods_14136D7F8;
    self->sequences.Destroy();
    self->lists[2].Destroy();
    self->lists[1].Destroy();
    auto& buffers = self->lists[0];
    ClearPanelBuffers_140489ff0(&buffers);
    buffers.Release();
    Panel_Destroy_1404C3050(self);
}
} // namespace src_m17

// --- Merged from zqui_controls.cpp ---
namespace src_m18 {
// VGui: mouse press handlers and AnalogBar/ProgressBar KeyValues settings readers.

namespace
{
struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* slots0[4];
        void (*Repaint)(Button*);
        void* slots1[57];
        bool (*IsEnabled)(Button*);
        void* slots2[222];
        void (*SetSelected)(Button*, bool);
        void* slots3[7];
        bool (*IsCaptureEnabled)(Button*);
        void* slots4[3];
        bool (*IsClickEnabled)(Button*, int);
    }* methods;
};

struct Input
{
    struct Methods
    {
        void* slots[2];
        void (*SetMouseCapture)(Input*, void*);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;

FORCEINLINE void MousePressed(Button* button, int code)
{
    if (button->methods->IsEnabled(button) && button->methods->IsClickEnabled(button, code)
        && button->methods->IsCaptureEnabled(button))
    {
        button->methods->SetSelected(button, true);
        button->methods->Repaint(button);
        auto input = g_Input_14D40B3B8;
        input->methods->SetMouseCapture(input, button->methods->Handle(button));
    }
}

struct Bar
{
    byte reserved[0x284];
    float value;
    byte pad[0x10];
    const char* variable;
};
struct KeyValues
{
    byte reserved[0x18];
    float value;
    byte pad[12];
    byte type;
};

extern "C" void Panel_GetSettings_1404CBD80(Bar*, KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

FORCEINLINE void GetBarSettings(Bar* bar, KeyValues* settings, const char* name)
{
    Panel_GetSettings_1404CBD80(bar, settings);
    const float value = bar->value;
    if (auto entry = FindKey_1404744E0(settings, name, true))
    {
        entry->value = value;
        entry->type = 3;
    }
    if (auto variable = bar->variable)
    {
        if (auto entry = FindKey_1404744E0(settings, "variable", true))
            SetString_140474FD0(entry, variable);
    }
}
}

// @decomp va=0x1404a3470 symbol=MousePressed_1404A3470 status=cleaned name=MousePressed_4A3470 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MousePressed_1404A3470(Button* button, int code)
{
    MousePressed(button, code);
}

// @decomp va=0x1404e3800 symbol=MousePressed_1404E3800 status=cleaned name=MousePressed_4E3800 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MousePressed_1404E3800(Button* button, int code)
{
    MousePressed(button, code);
}

// @decomp va=0x1404838b0 symbol=AnalogBar_GetSettings_1404838B0 status=cleaned name=AnalogBar_GetSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnalogBar_GetSettings_1404838B0(Bar* bar, KeyValues* settings)
{
    GetBarSettings(bar, settings, "analogValue");
}

// @decomp va=0x1404d8300 symbol=ProgressBar_GetSettings_1404D8300 status=cleaned name=ProgressBar_GetSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ProgressBar_GetSettings_1404D8300(Bar* bar, KeyValues* settings)
{
    GetBarSettings(bar, settings, "progress");
}
} // namespace src_m18

// --- Merged from zqui_drag_start.cpp ---
namespace src_m19 {
// VGUI: initiates panel drag tracking in vgui::Panel.

namespace
{
struct Drag
{
    bool enabled;
    byte reserved;
    bool dragging, moved;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[49];
        bool (*HasParent)(Panel*, void*);
        void* pad2[101];
        bool (*CanDrag)(Panel*);
        void* pad3[11];
        Drag* (*DragInfo)(Panel*);
        void* pad4[9];
        Panel* (*DragPanel)(Panel*);
        void* pad5[31];
        void (*Start)(Panel*);
        void* unused;
        void (*End)(Panel*, bool, int, bool);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[78];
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
extern "C" s64 g_DraggingSlider_1417386C8;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE Panel* Current()
{
    if (g_DraggingSlider_1417386C8 != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, g_DraggingSlider_1417386C8);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404d2db0 symbol=Panel_StartDrag_1404D2DB0 status=cleaned name=vgui::Panel::StartDrag subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_StartDrag_1404D2DB0(Panel* self)
{
    if (Current())
    {
        auto old = Current();
        auto parent = &self->methods->HasParent;
        if ((*parent)(self, old->methods->Handle(old)))
            return;
        old = Current();
        bool moved = old->methods->DragInfo(old)->moved;
        old = Current();
        old->methods->End(old, true, -1, false);
        if (moved)
            return;
    }
    if (auto panel = self->methods->DragPanel(self))
    {
        auto info = panel->methods->DragInfo(panel);
        if (info && panel->methods->CanDrag(panel) && !info->dragging)
            panel->methods->Start(panel);
    }
}
} // namespace src_m19

// --- Merged from zqui_drag_target.cpp ---
namespace src_m20 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[31];
        const char* (*Module)(Panel*);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[9];
        void* (*Root)(Surface*);
        void* slots10[58];
        bool (*CursorVisible)(Surface*);
        void* slots69[2];
        bool (*Within)(Surface*, int, int);
        void* slots72[32];
        int (*PopupCount)(Surface*);
        void* (*Popup)(Surface*, int);
    }* methods;
};
struct Input {
    struct Methods {
        void* slots[8];
        void (*Cursor)(Input*, int&, int&);
    }* methods;
};
struct Picks {
    BufferCleanup::Buffer storage;
    int count;
    FORCEINLINE ~Picks()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;
extern "C" s64 drag_141737C68;
extern "C" void HitTest_1404D2760(Panel*, Picks*, int, int, void*);
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[45];
        bool (*Visible)(PanelSystem*, void*);
        void* slots46[32];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" VGui* vgui_14D40B3C0;
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

// @decomp va=0x1404d2860 symbol=Drag_Target_1404D2860 status=cleaned name=vgui::Panel::GetDropTarget subsys=vgui_and_input
extern "C" Panel* Drag_Target_1404D2860(Panel* self)
{
    if (!Resolve(drag_141737C68))
        return nullptr;
    Picks picks;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage), _mm_setzero_si128());
    picks.storage.growSize = 0;
    picks.count = 0;
    int x, y;
    input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
    void* root = surface_14D40B3B0->methods->Root(surface_14D40B3B0);
    Panel* drag = Resolve(drag_141737C68);
    void* excluded = drag->methods->Handle(drag);
    if (surface_14D40B3B0->methods->CursorVisible(surface_14D40B3B0) &&
        surface_14D40B3B0->methods->Within(surface_14D40B3B0, x, y))
    {
        for (int i = surface_14D40B3B0->methods->PopupCount(surface_14D40B3B0) - 1; i >= 0 && !picks.count; --i)
        {
            void* popup = surface_14D40B3B0->methods->Popup(surface_14D40B3B0, i);
            if (popup != root && popup != excluded && panels_14D40B358->methods->Visible(panels_14D40B358, popup))
                HitTest_1404D2760(self, &picks, x, y, popup);
        }
        if (!picks.count)
            HitTest_1404D2760(self, &picks, x, y, root);
    }
    if (picks.count)
    {
        for (int i = picks.count - 1; i >= 0; --i)
        {
            auto panels = panels_14D40B358;
            auto& handle = static_cast<void**>(picks.storage.data)[i];
            auto panel = panels->methods->Lookup(panels, handle, self->methods->Module(self));
            if (panel)
                return panel;
        }
    }
    return nullptr;
}
} // namespace src_m20

// --- Merged from zqui_drop_data.cpp ---
namespace src_m21 {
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
extern "C" void SetString_140474FD0(KeyValues*, const char*);
struct DropFormat {
    u16 format;
    void* target;
    int aspect;
    int index;
    int medium;
};
struct Medium {
    int type;
    void* handle;
    void* release;
};
struct DataObject {
    struct Methods {
        void* slots[3];
        int (*GetData)(DataObject*, DropFormat*, Medium*);
    }* methods;
};
extern "C" __declspec(dllimport) void* GlobalLock(void*);
extern "C" __declspec(dllimport) int GlobalUnlock(void*);
extern "C" __declspec(dllimport) void ReleaseStgMedium(Medium*);
extern "C" __declspec(dllimport) unsigned DragQueryFileA(void*, unsigned, char*, unsigned);
extern "C" KeyValues* CreatePair_140473060(void*, const char*, const char*, const char*, const char*, const char*);
extern "C" KeyValues* CreateText_140472DC0(void*, const char*, const char*, const char*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
}

// @decomp va=0x140513310 symbol=Drop_GetData_140513310 status=cleaned name=vgui::DropTarget::GetDragData subsys=vgui_and_input
extern "C" KeyValues* Drop_GetData_140513310(void*, DataObject* object)
{
    DropFormat format;
    format.format = 1;
    format.aspect = 1;
    format.index = -1;
    format.medium = 1;
    format.target = nullptr;
    Medium medium;
    KeyValues* result = nullptr;
    if (!object->methods->GetData(object, &format, &medium))
    {
        if (medium.type == 1)
        {
            auto text = static_cast<const char*>(GlobalLock(medium.handle));
            auto mem = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
            if (mem)
                result = CreatePair_140473060(mem, "DragDrop", "type", "text", "text", text);
            GlobalUnlock(medium.handle);
        }
        ReleaseStgMedium(&medium);
    }
    else
    {
        format.format = 15;
        if (!object->methods->GetData(object, &format, &medium) && medium.type == 1)
        {
            auto mem = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
            result = mem ? CreateText_140472DC0(mem, "DragDrop", "type", "files") : nullptr;
            auto list = FindKey_1404744E0(result, "list", true);
            auto drop = GlobalLock(medium.handle);
            char path[512];
            int count = DragQueryFileA(drop, -1, path, sizeof(path) - 1);
            for (int i = 0; i < count; ++i)
            {
                char index[32];
                Format_14047CBE0(index, sizeof(index), "%d", i);
                DragQueryFileA(drop, i, path, sizeof(path) - 1);
                if (auto key = FindKey_1404744E0(list, index, true))
                    SetString_140474FD0(key, path);
            }
            GlobalUnlock(medium.handle);
        }
    }
    return result;
}
} // namespace src_m21

// --- Merged from zqui_factories.cpp ---
namespace src_m22 {
// VGui: factory constructors for MenuItem and ComboBox controls plus memory init.

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* InitMenuItem_1404BC5D0(void*, void*, const char*, const char*, void*, bool);
extern "C" void* InitCombo_14049B3C0(void*, void*, const char*, int, bool);

FORCEINLINE void* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538->Alloc(size);
}

struct Memory
{
    void* data;
    size_t capacity;
    s64 growSize;
};
}

// @decomp va=0x1404bc570 symbol=CreateMenuItem_1404BC570 status=cleaned name=CreateMenuItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateMenuItem_1404BC570()
{
    void* storage = Allocate(0x4a8);
    return storage ? InitMenuItem_1404BC5D0(storage, nullptr, nullptr, "MenuItem", nullptr, false) : nullptr;
}

// @decomp va=0x14049b360 symbol=CreateCombo_14049B360 status=cleaned name=CreateCombo subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateCombo_14049B360()
{
    void* storage = Allocate(0x790);
    return storage ? InitCombo_14049B3C0(storage, nullptr, nullptr, 5, true) : nullptr;
}

// @decomp va=0x140480bf0 symbol=InitMemory_140480BF0 status=cleaned name=InitMemory subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Memory* InitMemory_140480BF0(Memory* buffer, int, size_t capacity)
{
    buffer->data = nullptr;
    buffer->capacity = capacity;
    buffer->growSize = 0;
    if (capacity)
        buffer->data = Allocate(capacity);
    return buffer;
}
} // namespace src_m22

// --- Merged from zqui_fill_outside.cpp ---
namespace src_m23 {
// VGUI: fills the region outside a child rectangle for vgui::Panel.

namespace
{
struct Color { byte r, g, b, a; };
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(Panels*, void*, int&, int&);
        void* slots2[6];
        void (*GetPosition)(Panels*, void*, int&, int&);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
struct Surface
{
    struct Methods
    {
        void* slots[13];
        void (*SetColor)(Surface*, Color);
        void* slots2[2];
        void (*Fill)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
static FORCEINLINE void Position(Panel* panel, int& x, int& y)
{
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->GetPosition(panels, panel->methods->Handle(panel), x, y);
}
static FORCEINLINE void Fill(int x, int y, int right, int bottom)
{
    g_Surface_14D40B3B0->methods->Fill(g_Surface_14D40B3B0, x, y, right, bottom);
}
}

// @decomp va=0x1404d3070 symbol=Panel_FillOutside_1404D3070 status=cleaned name=vgui::Panel::FillOutside subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_FillOutside_1404D3070(Panel* self, Color color, int x, int y, int wide, int tall, Panel* child)
{
    int width, height;
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->GetSize(panels, child->methods->Handle(child), width, height);
    int cx, cy;
    Position(child, cx, cy);
    int left = cx;
    int top = cy;
    int px, py;
    Position(self, px, py);
    left -= px;
    top -= py;
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
    int right = x + wide;
    int bottom = y + tall;
    int childRight = left + width;
    int childBottom = top + height;
    if (top > y)
    {
        Fill(x, y, right, top);
        y = top;
    }
    if (childBottom < bottom)
    {
        Fill(x, childBottom, right, bottom);
        bottom = childBottom;
    }
    if (left > x)
        Fill(x, y, left, bottom);
    if (childRight < right)
        Fill(childRight, y, right, bottom);
}
} // namespace src_m23
