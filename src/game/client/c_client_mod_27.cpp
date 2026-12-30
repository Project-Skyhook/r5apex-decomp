// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from zqsp_visibility_queries.cpp ---
namespace src_m0 {
namespace
{
struct Head
{
    u16 first, last, count, previous, next;
};

template<int Size> struct Data;
template<> struct Data<20> { byte prefix[12]; u16 group, generation; int value; };
template<> struct Data<24> { byte prefix[12]; int pending; int value; u16 flags, spare; };

template<int Size>
struct List
{
    struct Node : Data<Size>
    {
        u16 prev, next;
    };

    Node* nodes;
    s64 capacity, growSize;
    Head* heads;
    byte reserved[0x28];
    u16* owners;
    u16 firstFree, count;
    int total;
    byte tail[8];

    FORCEINLINE void LinkAfter(u16 list, u16 prev, u16 index)
    {
        Node& node = nodes[index];
        node.prev = prev;
        if (prev == 0xFFFF)
        {
            node.next = heads[list].first;
            heads[list].first = index;
        }
        else
        {
            node.next = nodes[prev].next;
            nodes[prev].next = index;
        }
        if (node.next == 0xFFFF)
            heads[list].last = index;
        else
            nodes[node.next].prev = index;
        ++heads[list].count;
        if (owners)
            owners[index] = list;
    }
};

struct Visibility
{
    List<20> sets;
    List<24> queries;
    u16 freeQueries;
    u16 active;
    u16 freeSets;
    byte gap[10];
    u16 counts[8];
};
extern "C" Visibility g_Visibility_1422B7DC0;
extern "C" void Unlink_14069B720(List<24>*, u16, u16);
extern "C" void Visibility_FreeSet(u16);
}

// @decomp va=0x1406498c0 symbol=VisibilityReleaseQueries_1406498C0 status=cleaned name=VisibilityReleaseQueries subsys=client_entities
extern "C" DECOMP_NOINLINE void VisibilityReleaseQueries_1406498C0(bool force)
{
    auto& manager = g_Visibility_1422B7DC0;
    auto& sets = manager.sets;
    auto& queries = manager.queries;
    for (u16 index = sets.heads[manager.active].first; index != 0xffff; )
    {
        auto& set = sets.nodes[index];
        u16 next = set.next;
        for (u16 query = queries.heads[set.group].first; query != 0xffff; )
        {
            auto& node = queries.nodes[query];
            u16 following = node.next;
            if (!force && (node.flags & 0x400))
                node.flags -= 0x400;
            else if (force || !node.pending)
            {
                --manager.counts[node.flags & 7];
                Unlink_14069B720(&queries, set.group, query);
                u16 freeList = manager.freeQueries;
                Unlink_14069B720(&queries, freeList, query);
                queries.LinkAfter(freeList, 0xffff, query);
            }
            query = following;
        }
        if (queries.heads[set.group].first == 0xffff)
            Visibility_FreeSet(index);
        index = next;
    }
}
} // namespace src_m0

// --- Merged from zqui_clear_bindings.cpp ---
namespace src_m1 {
// Client UI: clears and optionally unbinds entries in KeyboardBindingsPanel.

namespace
{
struct KeyValues;
struct BindingList
{
    struct Methods
    {
        void* slots[72];
        void (*Invalidate)(BindingList*, bool, bool);
        void* reserved[196];
        KeyValues* (*GetItem)(BindingList*, int);
        void* unused;
        void (*ApplyChanges)(BindingList*, int);
        void* pad[2];
        int (*Count)(BindingList*);
        int (*ItemId)(BindingList*, int);
    }* methods;
};
struct Bindings
{
    byte reserved[0x3f0];
    BindingList* list;
};
extern "C" const char* g_Columns_14131AB00[2];
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

struct Engine
{
    struct Methods
    {
        void* slots[23];
        void (*Execute)(Engine*, const char*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" size_t Start_14029A840(char*, const char*);
extern "C" __declspec(noalias) void Append_1409B48F0(char*, size_t*, const char*, ...);

static FORCEINLINE void Escape(char* buffer, const char* key)
{
    char* out = buffer;
    for (; *key; ++key)
    {
        char c = *key;
        if (c == '\\' || c == '"')
        {
            if (out >= buffer + 254)
                break;
            *out++ = '\\';
        }
        else if (c == '\r')
        {
            if (out >= buffer + 254)
                break;
            out[0] = '\\';
            out[1] = 'r';
            out += 2;
            continue;
        }
        else if (c == '\n')
        {
            if (out >= buffer + 254)
                break;
            out[0] = '\\';
            out[1] = 'n';
            out += 2;
            continue;
        }
        else
        {
            if (out == buffer + 255)
                break;
        }
        *out++ = c;
    }
    *out = 0;
}
}

// @decomp va=0x1409a0d50 symbol=ClearBindings_1409A0D50 status=cleaned name=KeyboardBindingsPanel::ClearBindings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ClearBindings_1409A0D50(Bindings* self, bool unbind)
{
    char command[256];
    size_t length = Start_14029A840(command, "unbind_batch");
    for (int row = 0; row < self->list->methods->Count(self->list); ++row)
    {
        KeyValues* item = self->list->methods->GetItem(self->list, self->list->methods->ItemId(self->list, row));
        if (!item)
            continue;
        auto* column = g_Columns_14131AB00;
        for (size_t i = 0; i < 2; ++i, ++column)
        {
            if (unbind)
            {
                const char* key = GetString_140474AE0(item, *column, "");
                if (key && *key)
                {
                    char escaped[256];
                    Escape(escaped, key);
                    if (strlen(escaped) + 3 + length > sizeof(command))
                    {
                        command[length] = '\n';
                        command[length + 1] = 0;
                        g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
                        length = Start_14029A840(command, "unbind_batch");
                    }
                    Append_1409B48F0(command, &length, " %s", escaped);
                }
            }
            if (auto field = FindKey_1404744E0(item, *column, true))
                SetString_140474FD0(field, "");
        }
        self->list->methods->ApplyChanges(self->list, row);
    }
    if (unbind)
    {
        Append_1409B48F0(command, &length, "\n");
        command[length] = 0;
        g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
    }
    self->list->methods->Invalidate(self->list, false, false);
}
} // namespace src_m1

// --- Merged from zqui_dialog.cpp ---
namespace src_m2 {
// Client UI: activates a modal dialog and updates input capture state.

namespace
{
struct Dialog
{
    struct Methods
    {
        void* (*Handle)(Dialog*);
        void* slots[140];
        void (*SetVisible)(Dialog*, bool);
        void (*SetEnabled)(Dialog*, bool);
        void* slots2[127];
        void (*SetActive)(Dialog*, bool);
    }* methods;

    template<class T> FORCEINLINE T& Field(unsigned offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);
    }
};

struct Surface
{
    struct Methods
    {
        void* slots[64];
        void (*CreatePopup)(Surface*, void*, bool, bool, bool, bool, bool);
        void* slots2[9];
        void (*SetCursorVisible)(Surface*, bool);
    }* methods;
};

struct DialogBuffer { byte data[0x408]; };
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" bool g_RestoreInput_14D4D975E;
extern "C" Dialog* g_Dialog_14D4DCFE8;
extern "C" int g_BufferIndex_14D4DCFB8;
extern "C" DialogBuffer g_Buffers_1693BE1B0[];
extern "C" DialogBuffer *g_WriteBuffer_14D4DCFC0, *g_ReadBuffer_14D4DCFD0;
extern "C" void ResetDialog_14094AFE0(Dialog*);
extern "C" void RefreshDialog_140949A90();
}

// @decomp va=0x14094ac10 symbol=ActivateDialog_14094AC10 status=cleaned name=ActivateDialog subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ActivateDialog_14094AC10(Dialog* __restrict self)
{
    auto surface = g_Surface_14D40B3B0;
    surface->methods->CreatePopup(surface, self->methods->Handle(self), false, false, false, true, true);
    self->methods->SetActive(self, true);
    self->methods->SetVisible(self, true);
    self->Field<bool>(0x713) = false;
    self->Field<u64>(0x778) = 0;
    self->Field<u64>(0x770) = 0;
    self->Field<u64>(0x758) = 0;
    self->Field<int>(0x768) = -1;
    self->Field<u16>(0x76c) = 0;
    self->Field<byte>(0x76e) = 0;
    self->Field<byte>(0x7a1) = 0;
    self->Field<u64>(0x7a4) = 0;
    self->Field<u64>(0x7ac) = 0;
    self->Field<u64>(0x7b4) = 0;
    self->Field<u64>(0x7c0) = 0;
    self->Field<u64>(0x7c8) = 0;
    self->Field<u64>(0x7d0) = 0;
    self->Field<u64>(0x7d8) = 0;
    self->Field<u64>(0x7e0) = 0;
    self->Field<u16>(0x7e8) = 0;
    self->Field<u32>(0x7ec) = 0;
    self->Field<u64>(0x7f0) = 0;
    if (g_RestoreInput_14D4D975E)
    {
        g_RestoreInput_14D4D975E = false;
        self->methods->SetEnabled(self, true);
        g_Surface_14D40B3B0->methods->SetCursorVisible(g_Surface_14D40B3B0, true);
        g_Dialog_14D4DCFE8->methods->SetEnabled(g_Dialog_14D4DCFE8, true);
    }
    self->Field<bool>(0x764) = false;
    ResetDialog_14094AFE0(self);
    g_BufferIndex_14D4DCFB8 = !g_BufferIndex_14D4DCFB8;
    g_WriteBuffer_14D4DCFC0 = &g_Buffers_1693BE1B0[g_BufferIndex_14D4DCFB8];
    g_ReadBuffer_14D4DCFD0 = &g_Buffers_1693BE1B0[g_BufferIndex_14D4DCFB8 ^ 1];
    RefreshDialog_140949A90();
}
} // namespace src_m2

// --- Merged from zqui_generic_list.cpp ---
namespace src_m3 {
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
    message.count = key ? 1 : 0;
    message.type1 = key ? 1 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct PanelList;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, PanelList*);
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
extern "C" ScrollBar* ScrollBar_Init_1404E39A0(void*, PanelList*, const char*, bool);
extern "C" void OnItemSelected_1404AE3D0();
static bool registered_1696E98CE;
extern "C" void OnItemAdded_1406BD854();
static bool registered_1696E98BD;
extern "C" void OnItemRemoved_1404AE3DC();
static bool registered_1696E9B78;
extern "C" void ScrollBarSliderMoved_1404E1C9C();
static bool registered_1696E98B4;
extern "C" void ChildResized_1404E1C84();
static bool registered_1696E97DC;
extern "C" const char* ClassName_140927020();
static bool g_MessagesRegistered_1696E9B73;
static bool g_AnimationsRegistered_1696E9B0F;
static bool g_VariablesRegistered_1696E9B79;
extern "C" const char* ClassName_140940940();
static bool g_MessagesRegistered_1696E9B5C;
static bool g_AnimationsRegistered_1696E9898;
static bool g_VariablesRegistered_1696E9B0D;

struct Schemes
{
    struct Table
    {
        void* reserved[4];
        int (*Default)(Schemes*);
        void* gap[10];
        int (*Scale)(Schemes*, int, int);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* reserved[48];
        int (*Scheme)(Panels*, void*);
    }* methods;
};
struct Methods
{
    void* reserved[47];
    void* (*Parent)(PanelList*);
};
struct EditablePanel { Methods* methods; };
struct PanelList
{
    Methods* methods;
    byte base[0xfc];
    int scheme;
    byte flags;
    byte pad[0x1cf];
    int selection;
    byte gap[12];
    void* items;
    s64 capacity, grow;
    int count;
    int extra;
    byte state;
    byte info[0x7f];
    EditablePanel* region;
    void* selected;
    ScrollBar* vertical;
    void* down;
    void* up;
    void* progress;
    int spacing, columns;
    bool wrap, skip, dragging;
    void* focus;
};
extern "C" Methods list_14148B940, region_14148DE50;
extern "C" Schemes* schemes_14D40B3A8;
extern "C" Panels* panels_14D40B358;
extern "C" void InitEditable_14049E5B0(void*, PanelList*, const char*);
extern "C" void* InitLabel_1404AAA00(void*, PanelList*, const char*, const char*);
}

// @decomp va=0x140940A00 symbol=GenericPanelList_Init_140940A00 status=cleaned name=GenericPanelList::GenericPanelList subsys=hud_and_rui
extern "C" PanelList* GenericPanelList_Init_140940A00(PanelList* self)
{
    InitEditable_14049E5B0(self, nullptr, nullptr);
    self->methods = &list_14148B940;
    if (!g_MessagesRegistered_1696E9B73)
    {
        g_MessagesRegistered_1696E9B73 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GenericPanelList");
        entry->className = ClassName_140927020;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
    }

    if (!g_AnimationsRegistered_1696E9B0F)
    {
        g_AnimationsRegistered_1696E9B0F = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GenericPanelList");
        entry->className = ClassName_140927020;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
    }

    if (!g_VariablesRegistered_1696E9B79)
    {
        g_VariablesRegistered_1696E9B79 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GenericPanelList");
        entry->className = ClassName_140927020;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
    }

    Install(registered_1696E98CE, "GenericPanelList", "OnItemSelected", OnItemSelected_1404AE3D0, "panelName");
    Install(registered_1696E98BD, "GenericPanelList", "OnItemAdded", OnItemAdded_1406BD854, "panelName");
    Install(registered_1696E9B78, "GenericPanelList", "OnItemRemoved", OnItemRemoved_1404AE3DC, "panelName");
    Install(registered_1696E98B4, "GenericPanelList", "ScrollBarSliderMoved", ScrollBarSliderMoved_1404E1C9C);
    Install(registered_1696E97DC, "GenericPanelList", "ChildResized", ChildResized_1404E1C84);

    auto schemes = schemes_14D40B3A8;
    self->items = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->columns = 1;
    self->wrap = false;
    self->skip = false;
    self->state = 0;
    _ReadWriteBarrier();
    self->selected = nullptr;
    int scheme = self->scheme;
    if (!scheme)
    {
        if (self->methods->Parent(self))
        {
            auto panels = panels_14D40B358;
            scheme = panels->methods->Scheme(panels, self->methods->Parent(self));
        }
        else
            scheme = schemes_14D40B3A8->methods->Default(schemes_14D40B3A8);
    }
    self->spacing = schemes->methods->Scale(schemes, scheme, 4);
    auto allocator = g_MemAlloc_14D40B538;
    self->dragging = false;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    auto region = static_cast<EditablePanel*>(allocator->Allocate(0x2d8));
    if (region)
    {
        InitEditable_14049E5B0(region, self, "ListItemRegion");
        region->methods = &region_14148DE50;
        if (!g_MessagesRegistered_1696E9B5C)
        {
            g_MessagesRegistered_1696E9B5C = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel_PassNavigationToParent");
            entry->className = ClassName_140940940;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
        }

        if (!g_AnimationsRegistered_1696E9898)
        {
            g_AnimationsRegistered_1696E9898 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel_PassNavigationToParent");
            entry->className = ClassName_140940940;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
        }

        if (!g_VariablesRegistered_1696E9B0D)
        {
            g_VariablesRegistered_1696E9B0D = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel_PassNavigationToParent");
            entry->className = ClassName_140940940;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
        }

    }
    else
        region = nullptr;
    auto scrollMemory = g_MemAlloc_14D40B538;
    self->region = region;
    if (!scrollMemory)
        g_MemAlloc_14D40B538 = scrollMemory = CreateGlobalMemAlloc_140462930();
    auto memory = scrollMemory->Allocate(0x2c8);
    auto scroll = memory ? ScrollBar_Init_1404E39A0(memory, self, "ScrVerticalScroll", true) : nullptr;
    self->vertical = scroll;
    scroll->methods->SetTarget(scroll, self);
    self->vertical->methods->Visible(self->vertical, false);
    memory = Memory()->Allocate(0x318);
    self->down = memory ? InitLabel_1404AAA00(memory, self, "LblDownArrow", "#GameUI_Icons_DOWN_ARROW") : nullptr;
    memory = Memory()->Allocate(0x318);
    self->up = memory ? InitLabel_1404AAA00(memory, self, "LblUpArrow", "#GameUI_Icons_UP_ARROW") : nullptr;
    memory = Memory()->Allocate(0x318);
    self->progress = memory ? InitLabel_1404AAA00(memory, self, "LblScrollProgress", "") : nullptr;
    self->flags |= 8;
    self->focus = nullptr;
    self->selection = 0;
    return self;
}
} // namespace src_m3

// --- Merged from zqui_hud_apply.cpp ---
namespace src_m4 {
using namespace ScriptNumeric;

namespace {
extern "C" void Apply_140986330(void*, int, int, int, int, float, float, int);

static FORCEINLINE void Read(const Value& arg, int& value)
{
    if (arg.type & 0x4000000)
        value = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
}

static FORCEINLINE void Read(const Value& arg, float& value)
{
    if (arg.type & 0x4000000)
        value = arg.type == 0x5000002 ? float(arg.integer) : arg.number;
}

static FORCEINLINE void Pop(VM* vm)
{
    auto& value = vm->stack[--vm->top];
    auto type = value.type;
    value.tag = 0x1000001;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto old = value.object;
        value.object = nullptr;
        if (!--old->refs)
            old->Release();
    }
    else
        value.object = nullptr;
}
}

// @decomp va=0x140986150 symbol=Hud_Apply_140986150 status=cleaned name=HudWidget::ScriptApply subsys=hud_and_rui
extern "C" int Hud_Apply_140986150(void* self, VM* vm)
{
    // The binding takes four integers, two floats and an optional mode.
    int a, b, c, d;
    float x, y;
    int mode = 0;
    Read(vm->args[1], a);
    Read(vm->args[2], b);
    Read(vm->args[3], c);
    Read(vm->args[4], d);
    Read(vm->args[5], x);
    Read(vm->args[6], y);
    if (int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) >= 8)
    {
        Read(vm->args[7], mode);
        Pop(vm);
    }
    Apply_140986330(self, a, b, c, d, x, y, mode);
    return 0;
}

extern "C" void ApplyVector_140985CB0(void*, float, float, float, int);

// @decomp va=0x140985b60 symbol=Hud_ApplyVector_140985B60 status=cleaned name=HudWidget::ScriptApplyVector subsys=hud_and_rui
extern "C" int Hud_ApplyVector_140985B60(void* self, VM* vm)
{
    float x, y, z;
    int mode = 0;
    Read(vm->args[1], x);
    Read(vm->args[2], y);
    Read(vm->args[3], z);
    if (int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) >= 5)
    {
        Read(vm->args[4], mode);
        Pop(vm);
    }
    ApplyVector_140985CB0(self, x, y, z, mode);
    return 0;
}

extern "C" void ApplyPair_140986540(void*, int, float, float, int);

// @decomp va=0x140986070 symbol=HudEntNative_Impl_140986070 status=cleaned name=HudWidget::Script_HideOverTime subsys=hud_and_rui
extern "C" int HudEntNative_Impl_140986070(void* self, VM* vm)
{
    // HideOverTime requires a numeric duration and accepts an optional interpolator.
    float duration;
    int interpolator = 0;
    Read(vm->args[1], duration);
    if (int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) >= 3)
    {
        Read(vm->args[2], interpolator);
        Pop(vm);
    }
    ApplyPair_140986540(self, 0, duration, 0.0f, interpolator);
    return 0;
}

// @decomp va=0x140986400 symbol=Hud_ApplyPair_140986400 status=cleaned name=HudWidget::ScriptApplyPair subsys=hud_and_rui
extern "C" int Hud_ApplyPair_140986400(void* self, VM* vm)
{
    int index;
    float x, y;
    int mode = 0;
    Read(vm->args[1], index);
    Read(vm->args[2], x);
    Read(vm->args[3], y);
    if (int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) >= 5)
    {
        Read(vm->args[4], mode);
        Pop(vm);
    }
    ApplyPair_140986540(self, index, x, y, mode);
    return 0;
}
} // namespace src_m4

// --- Merged from zqui_hud_bindings.cpp ---
namespace src_m5 {
namespace {
struct Scheme {
    struct Methods {
        void* slot;
        const char* (*String)(Scheme*, const char*);
        void* slot2;
        int (*Font)(Scheme*, const char*, bool);
    }* methods;
};
struct Scale {
    struct Methods {
        void* slots[11];
        int (*Proportional)(Scale*, int);
    }* methods;
};
struct Header {
    struct Methods {
        void* slots[254];
        void (*SetFont)(Header*, int);
    }* methods;
};
struct Column {
    byte pad[0xa4];
    int width;
    int unused;
};
struct Section {
    int id;
    int reserved;
    Header* header;
    Column* columns;
    byte pad[0x20];
};
struct List {
    struct Methods {
        void* slots[257];
        void (*SetFont)(List*, int, int);
        void* slots258[16];
        int (*Count)(List*);
        int (*ItemId)(List*, int);
    }* methods;
    byte pad[0x274];
    int indent;
    byte pad2[0x18];
    Section* sections;
    byte pad3[16];
    int count;
    byte pad4[0xc4];
    int headerFont;

    FORCEINLINE int Find(int id)
    {
        for (int i = 0; i < count; ++i)
            if (sections[i].id == id)
                return i;
        return -1;
    }
    FORCEINLINE void SetWidth(int id, int column, int width)
    {
        ptrdiff_t index = Find(id);
        Section& section = sections[index];
        if (index > 0)
            width -= indent;
        section.columns[column].width = width;
    }
    FORCEINLINE void SetHeaderFont(int font)
    {
        headerFont = font;
        for (int i = 0; i < count; ++i)
            sections[i].header->methods->SetFont(sections[i].header, font);
    }
};
struct Bindings {
    byte pad[0x3f0];
    List* list;
};
extern "C" Scale* scale_14D40B3A8;
extern "C" void BaseScheme_1404C98C0(Bindings*, Scheme*);
extern "C" int Parse_1411ADD80(const char*);

static FORCEINLINE int Width(Scheme* scheme, const char* name)
{
    auto scale = scale_14D40B3A8;
    return scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, name)));
}
}

// @decomp va=0x1409a26d0 symbol=Bindings_Scheme_1409A26D0 status=cleaned name=KeyboardBindingsPanel::ApplySchemeSettings subsys=hud_and_rui
extern "C" void Bindings_Scheme_1409A26D0(Bindings* self, Scheme* scheme)
{
    BaseScheme_1404C98C0(self, scheme);
    int actionWidth = Width(scheme, "KeyBindings.ActionColumnWidth");
    int keyWidth = Width(scheme, "KeyBindings.KeyColumnWidth");
    int count = self->list->count;
    for (int i = 0; i < count; ++i)
    {
        int id = self->list->sections[i].id;
        self->list->SetWidth(id, 0, actionWidth);
        self->list->SetWidth(id, 1, keyWidth);
        self->list->SetWidth(id, 2, keyWidth);
    }
    auto headerFont = scheme->methods->String(scheme, "KeyBindings.HeaderFont");
    if (headerFont && *headerFont)
    {
        int font = scheme->methods->Font(scheme, headerFont, true);
        self->list->SetHeaderFont(font);
    }
    auto keyFont = scheme->methods->String(scheme, "KeyBindings.KeyFont");
    if (keyFont && *keyFont)
    {
        int font = scheme->methods->Font(scheme, keyFont, true);
        for (int i = 0; i < self->list->methods->Count(self->list); ++i)
        {
            int id = self->list->methods->ItemId(self->list, i);
            self->list->methods->SetFont(self->list, id, font);
        }
    }
}
} // namespace src_m5
