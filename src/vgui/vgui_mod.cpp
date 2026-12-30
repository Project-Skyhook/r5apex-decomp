// Consolidated Source Engine decompilation unit.
#include <emmintrin.h>
#include <intrin.h>
#include "tier1/utl_tree_ops.h"
#include "tier0/platform.h"
#include <string.h>
#include "tier1/utl_buffer_purge.h"
#include <new>

// --- Merged from c99d_manager_tree.cpp ---
namespace src_m0 {
namespace {
using Tree = UtlTree::CUtlRBTree<int, 32>;
using Node = UtlTree::RBNode<int, 32>;

struct Entry
{
    const char* name;
    void* value;
};

DECOMP_FORCEINLINE Entry* Payload(Tree* tree, int index)
{
    return reinterpret_cast<Entry*>(
        reinterpret_cast<uint8*>(tree->m_pElements) + offsetof(Node, m_pad) + sizeof(Node) * index);
}
}

extern "C" void* GetManager_4CF280();
extern "C" Node* TreeLinks_1404D52E0(Tree*, int);
extern "C" int TreeAllocate_1402262F0(Tree*);
extern "C" void UtlTree_InsertRebalance_1404D5490(Tree*, int);
extern "C" char* CopyString_1401B3310(const char*);

// @decomp va=0x1404cf3b0 symbol=InsertManagerEntry_1404CF3B0 status=matched name=sub_1404cf3b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InsertManagerEntry_1404CF3B0(const char* name, void* value)
{
    auto* tree = static_cast<Tree*>(GetManager_4CF280());
    Entry entry;
    int index;
    if (name)
    {
        index = tree->m_Root;
        entry.name = name;
        while (index != -1)
        {
            if (tree->m_LessFunc(&entry, Payload(tree, index)))
            {
                index = TreeLinks_1404D52E0(tree, index)->m_Left;
            }
            else
            {
                if (!tree->m_LessFunc(Payload(tree, index), &entry))
                    break;
                index = TreeLinks_1404D52E0(tree, index)->m_Right;
            }
        }
    }
    else
        index = -1;
    GetManager_4CF280();
    if (index == -1)
    {
        tree = static_cast<Tree*>(GetManager_4CF280());
        char* copiedName = CopyString_1401B3310(name);
        int current = tree->m_Root;
        int parent = index;
        bool insertLeft = false;
        entry.name = copiedName;
        entry.value = value;
        while (current != -1)
        {
            parent = current;
            const bool less = tree->m_LessFunc(&entry, Payload(tree, current));
            const Node* links = TreeLinks_1404D52E0(tree, current);
            if (less)
            {
                current = links->m_Left;
                insertLeft = true;
            }
            else
            {
                current = links->m_Right;
                insertLeft = false;
            }
        }
        const int newIndex = TreeAllocate_1402262F0(tree);
        Node& node = tree->m_pElements[newIndex];
        node.m_Parent = parent;
        node.m_Left = node.m_Right = -1;
        node.m_Tag = 0;
        if (parent != -1)
        {
            Node* parentNode = &tree->m_pElements[parent];
            if (insertLeft)
                parentNode->m_Left = newIndex;
            else
                parentNode->m_Right = newIndex;
        }
        else
        {
            tree->m_Root = newIndex;
        }
        UtlTree_InsertRebalance_1404D5490(tree, newIndex);
        s64 off = sizeof(Node) * static_cast<ptrdiff_t>(newIndex);
        auto storedName = entry.name;
        _ReadWriteBarrier();
        Node* elements = tree->m_pElements;
        _ReadWriteBarrier();
        ++tree->m_NumElements;
        reinterpret_cast<Entry*>(off + (uintptr_t)elements + offsetof(Node, m_pad))->name = storedName;
        reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((uintptr_t)elements)) + off + offsetof(Node, m_pad))->value = entry.value;
    }
}
} // namespace src_m0

// --- Merged from c99d_treeselect.cpp ---
namespace src_m1 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Node;
struct Tree
{
    void** methods;
    byte pad[0x2b8 - 8];
    Object* horizontal;
    Object* vertical;
    byte gap[16];
    Node* root;
};
struct Node
{
    void** methods;
    byte pad[0x27c - 8];
    int id;
    byte gap[16];
    Node** children;
    byte data[16];
    int count, reserved;
    bool expanded;
    byte spare[0x2e0 - 0x2b1];
    Tree* tree;
};
extern "C" Object* Input_14D40B3B8;
extern "C" Object* Manager_14D40B358;
extern "C" Node* Hit_140507480(Node*, int*, int*, int, int*, int, int);

static DECOMP_NOINLINE int Visible_140505BF0(Node* node)
{
    int rows = 1;
    if (node->expanded)
    {
        for (int i = 0; i < node->count; ++i)
            rows += Visible_140505BF0(node->children[i]);
    }
    return rows;
}

static FORCEINLINE bool Down(int code)
{
    return Call<0x90, bool>(Input_14D40B3B8, code);
}
}

// @decomp va=0x140509420 symbol=TreeSelect_140509420 status=cleaned name=TreeView::OnMousePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeSelect_140509420(Tree* self, int key)
{
    bool ctrl = Down(83) || Down(84);
    bool shift = Down(79) || Down(80);
    if (key != 108 || !self->root)
        return;
    int x, y, left, top;
    Call<0x40, void>(Input_14D40B3B8, &x, &y);
    {
        Object* manager = Manager_14D40B358;
        auto** methods = manager->methods;
        using GetPos = void (*)(Object*, void*, int*, int*);
        reinterpret_cast<GetPos>(methods[0x98 / 8])(manager, Call<0, void*>(self), &left, &top);
        x -= left;
        y -= top;
    }
    if (x < 20)
        return;

    int dy = Call<0x138, bool>(self->vertical) ? Call<0x780, int>(self->vertical) : 0;
    int dx = Call<0x138, bool>(self->horizontal) ? Call<0x780, int>(self->horizontal) : 0;
    top = Visible_140505BF0(self->root);
    int first;
    left = -dy;
    first = 0;
    Node* item = Hit_140507480(self->root, &first, &top, -dx, &left, x, y);
    if (item)
    {
        if (!Call<0x7f8, bool>(item->tree, item->id))
            reinterpret_cast<void(*)(Tree*, int, bool, bool, bool)>(self->methods[0x7e0/8])(self, item->id, !ctrl && !shift, true, true);
    }
    else
        Call<0x7d8, void>(self);
}
} // namespace src_m1

// --- Merged from sc6_convar_checkbutton_toggle.cpp ---
namespace src_m2 {
// CConVarCheckButton::SetSelected posts a ButtonToggled KeyValues message with the new state.

namespace
{
struct KeyValues
{
    u32 m_iKeyName;
    u8 pad_04[0x14];
    union
    {
        s32 m_iValue;
        void* m_pValue;
        char* m_sValue;
    };
    u8 pad_20[0x08];
    u8 m_iDataType;
    u8 pad_29[0x27];
};

struct IKeyValuesSystem
{
    struct Methods
    {
        void* slot0;
        void* (*AllocKeyValuesMemory)(IKeyValuesSystem*, size_t);
        void* slots[8];
        int (*GetSymbolForStringCaseSensitive)(IKeyValuesSystem*, int*, const char*, bool);
    }* methods;
};

extern "C" IKeyValuesSystem g_Global_141F105C0;
extern "C" KeyValues* sub_1404744E0(KeyValues*, const char*, bool);

struct ToggleButton
{
    void** vtbl;

    void v284() { reinterpret_cast<void (*)(ToggleButton*)>(vtbl[284])(this); }
    void v286(bool b) { reinterpret_cast<void (*)(ToggleButton*, bool)>(vtbl[286])(this, b); }
    void v300() { reinterpret_cast<void (*)(ToggleButton*)>(vtbl[300])(this); }
    bool v287() { return reinterpret_cast<bool (*)(ToggleButton*)>(vtbl[287])(this); }
    void v56(KeyValues* kv) { reinterpret_cast<void (*)(ToggleButton*, KeyValues*)>(vtbl[56])(this, kv); }
    void v5() { reinterpret_cast<void (*)(ToggleButton*)>(vtbl[5])(this); }
};

static FORCEINLINE void KV_SetInt(KeyValues* kv, const char* key, s32 value)
{
    KeyValues* dat = sub_1404744E0(kv, key, true);
    if (dat)
    {
        dat->m_iValue = value;
        dat->m_iDataType = 2;
    }
}

static FORCEINLINE KeyValues* CreateKV(const char* name)
{
    KeyValues* kv = static_cast<KeyValues*>(
        g_Global_141F105C0.methods->AllocKeyValuesMemory(&g_Global_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->m_iKeyName &= 0xFF000000u;
        reinterpret_cast<u8*>(kv)[3] = 0;
        int sym2 = -1;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(kv) + 0x28) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x38) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x30) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x40) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x08) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x10) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x18) = 0;
        int sym = g_Global_141F105C0.methods->GetSymbolForStringCaseSensitive(&g_Global_141F105C0, &sym2, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xFF000000u) | (static_cast<u32>(sym2) & 0x00FFFFFFu);
        reinterpret_cast<u8*>(kv)[3] = static_cast<u8>(sym);
        *reinterpret_cast<u16*>(reinterpret_cast<u8*>(kv) + 0x2A) = static_cast<u16>(sym >> 8);
        return kv;
    }
    return nullptr;
}
}

// @decomp va=0x140501c30 symbol=CConVarCheckButton_vfunc_321_140501C30 status=cleaned name=CConVarCheckButton::vfunc_321 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CConVarCheckButton_vfunc_321_140501C30(ToggleButton* self, bool selected)
{
    self->v284();
    self->v286(selected);
    self->v300();
    KeyValues* msg = CreateKV("ButtonToggled");
    KV_SetInt(msg, "state", self->v287());
    self->v56(msg);
    self->v5();
}
} // namespace src_m2

// --- Merged from zq2e_analogbar.cpp ---
namespace src_m3 {
namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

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
    byte reserved[12];
};

extern "C" int UtlVec96_AddToTail(void*, PanelMessage*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* event, void (*handler)(), int type, const char* key)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "AnalogBar");
    message.name = event;
    message.method = raw;
    message.count = 1;
    message.type1 = type;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    UtlVec96_AddToTail(map, &message);
}

struct AnalogBar
{
    void** methods;
    byte panel[0xd8];
    u32 foreground;
    byte padding[0x19c];
    int segment;
    u32 progressBits;
    int gap;
    int segmentWidth;
    int inset;
    const char* variable;
    union { u64 style; struct { float multiple; u32 color; }; };
};
extern "C" void Panel_Init_1404C1920(AnalogBar*, void*, const char*);
extern "C" void SetAnalogValue_140483CA8();
extern "C" void DialogVariables_140483CB4();
extern "C" bool g_SetAnalogValueRegistered_1696CC60A;
extern "C" bool g_DialogVariablesRegistered_1696CC605;
extern "C" void* g_Methods_14136BF58[];
extern "C" void* Create_140482DF0();
static bool g_MessagesRegistered_1696CC609;
extern "C" bool g_AnimationsRegistered_1696CC607;
extern "C" bool g_VariablesRegistered_1696CC608;
}

// @decomp va=0x140482f60 symbol=InitAnalogBar_140482F60 status=cleaned name=AnalogBar::AnalogBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE AnalogBar* InitAnalogBar_140482F60(AnalogBar* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = g_Methods_14136BF58;
    if (!g_MessagesRegistered_1696CC609)
    {
        g_MessagesRegistered_1696CC609 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "AnalogBar");
        entry->factory = Create_140482DF0;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC607)
    {
        g_AnimationsRegistered_1696CC607 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnalogBar");
        entry->factory = Create_140482DF0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC608)
    {
        g_VariablesRegistered_1696CC608 = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "AnalogBar");
        entry->factory = Create_140482DF0;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_SetAnalogValueRegistered_1696CC60A, "SetAnalogValue", SetAnalogValue_140483CA8, 4, "analogValue");
    Install(message, g_DialogVariablesRegistered_1696CC605, "DialogVariables", DialogVariables_140483CB4, 7, nullptr);
    u32 color = self->foreground;
    static_cast<volatile AnalogBar*>(self)->progressBits = 0;
    self->variable = nullptr;
    self->segment = 0;
    static_cast<volatile AnalogBar*>(self)->style = 0x40000000;
    self->gap = 2;
    self->segmentWidth = 6;
    self->inset = 0;
    static_cast<volatile AnalogBar*>(self)->color = color;
    return self;
}
} // namespace src_m3

// --- Merged from zq2e_buildload.cpp ---
namespace src_m4 {
namespace {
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

struct Panel {
    struct Methods {
        void* a[5];
        void (*Repaint)(Panel*);
        void* b[66];
        void (*Layout)(Panel*, bool, bool);
    }* methods;
};
struct Group {
    struct Methods {
        void* a[6];
        void (*Apply)(Group*, KeyValues*);
    }* methods;
    byte pad[0x70];
    char* file;
    char* path;
    byte gap[16];
    Panel* panel;
};
struct CVar {
    struct Methods {
        void* slots[16];
        byte* (*Find)(CVar*, const char*);
    }* methods;
};
extern "C" void Begin_140923A40();
extern "C" void Register_14048ECF0(Group*, const char*);
extern "C" void Reset_14048F390(Group*);
extern "C" void Destroy_140473210(KeyValues*);
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" void Merge_140477E90(KeyValues*, const char*);
extern "C" void Conditions_14048EB60(Group*, KeyValues*, KeyValues*);
extern "C" byte* fs_14D40B390;
extern "C" CVar* vars_14D40B348;
extern "C" byte empty_141F0A360[];
extern "C" byte invalid_141F0A3A0[];
extern "C" bool warn_1427D7D3F;
static FORCEINLINE bool Minimal()
{
    auto var = vars_14D40B348 ? vars_14D40B348->methods->Find(vars_14D40B348, "cl_hud_minmode") : empty_141F0A360;
    byte* base = var ? var + 0x40 : nullptr;
    if (base && base != invalid_141F0A3A0)
    {
        const u64 address = u64(base) + 0x2c;
        const u64 fallback = 0x6c;
        const u64 test = u64(base);
        return *reinterpret_cast<int*>(!test ? fallback : address) != 0;
    }
    if (vars_14D40B348 || warn_1427D7D3F)
        warn_1427D7D3F = false;
    return false;
}
static FORCEINLINE void Replace(char*& dest, const char* src)
{
    auto old = dest;
    Memory()->Free(old);
    auto size = strlen(src) + 1;
    dest = static_cast<char*>(Memory()->Allocate(size));
    strcpy(dest, src);
}
}

// @decomp va=0x14048e840 symbol=Build_Load_14048E840 status=cleaned name=vgui::BuildGroup::LoadControlSettings subsys=vgui_and_input
extern "C" void Build_Load_14048E840(Group* self, const char* file, const char* path, KeyValues* input, KeyValues* conditions)
{
    Begin_140923A40();
    Register_14048ECF0(self, file);
    auto settings = input;
    if (!input && *file)
    {
        settings = new KeyValues(file);
        if (Load_140473670(settings, fs_14D40B390 ? fs_14D40B390 + 8 : nullptr, file, path, nullptr))
        {
            if (Minimal())
                Merge_140477E90(settings, "_minmode");
            if (conditions && conditions->sibling)
                Conditions_14048EB60(self, settings, conditions);
        }
    }
    Replace(self->file, file);
    if (path)
        Replace(self->path, path);
    Reset_14048F390(self);
    self->methods->Apply(self, settings);
    if (self->panel)
    {
        self->panel->methods->Layout(self->panel, false, false);
        self->panel->methods->Repaint(self->panel);
    }
    if (settings != input && settings)
    {
        Destroy_140473210(settings);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, settings);
    }
}

namespace {
struct Scheme {
    struct Methods {
        void* slots[10];
        void (*Reload)(Scheme*, int);
    }* methods;
    bool loaded;
};
struct Manager {
    void* methods;
    Scheme** schemes;
};
extern "C" int Find_140523100(Manager*, const char*);
extern "C" Scheme* Init_140523FE0(void*);
extern "C" int Add_1401B4AA0(Scheme***, Scheme**);
extern "C" void Setup_140524510(Scheme*, void*, const char*, const char*, KeyValues*);
}

// @decomp va=0x140523250 symbol=Scheme_Load_140523250 status=cleaned name=vgui::SchemeManager::LoadSchemeFromFileEx subsys=vgui_and_input
extern "C" int Scheme_Load_140523250(Manager* self, void* panel, const char* path, const char* tag)
{
    int id = Find_140523100(self, path);
    Scheme* scheme = nullptr;
    if (id)
    {
        scheme = self->schemes[id];
        if (scheme->loaded)
        {
            scheme->methods->Reload(scheme, -1);
            return id;
        }
    }
    auto data = new KeyValues("Scheme");
    reinterpret_cast<byte*>(&data->type)[1] = 1;
    if (!Load_140473670(data, fs_14D40B390 ? fs_14D40B390 + 8 : nullptr, path, "GAME", nullptr)
        && !Load_140473670(data, fs_14D40B390 ? fs_14D40B390 + 8 : nullptr, path, nullptr, nullptr))
    {
        Destroy_140473210(data);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, data);
        return 0;
    }
    if (!id)
    {
        auto memory = Memory()->Allocate(0x120);
        Scheme* entry = memory ? Init_140523FE0(memory) : nullptr;
        id = Add_1401B4AA0(&self->schemes, &entry);
        scheme = entry;
    }
    if (Minimal())
        Merge_140477E90(data, "_minmode");
    scheme->loaded = true;
    Setup_140524510(scheme, panel, path, tag, data);
    return id;
}
} // namespace src_m4

// --- Merged from zq2e_button_activation.cpp ---
namespace src_m5 {
namespace
{
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}

struct Button
{
    void** methods;
    byte reserved[0x148];
    void* images[2];
    byte reserved2[0x1c0];
    u16 flags;
    byte pad322[0x0e];
    int activationType;
    byte reserved3[0x3e];
    u16 sound;
    byte reserved4[4];
    bool activateOnPrimary;
    bool activateOnSecondary;
};
static_assert(offsetof(Button, flags) == 0x320, "button flags offset");
static_assert(offsetof(Button, activateOnPrimary) == 0x378, "primary activation offset");
static_assert(offsetof(Button, activationType) == 0x330, "activation type offset");
static_assert(offsetof(Button, sound) == 0x372, "sound offset");

struct Input
{
    struct Methods
    {
        void* slots[2];
        void (*Focus)(Input*, void*);
        void* pad18[15];
        bool (*IsMouseDown)(Input*, int);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[103];
        void (*PlaySound)(Surface*, const char*);
    }* methods;
};

struct SymbolRecord
{
    byte reserved[8];
    u16 chunk;
    u16 offset;
};
struct SymbolChunk
{
    byte header[0x12];
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Input* g_Input_14D40B3B8;
extern "C" SymbolRecord* g_ButtonSounds_1641E4FB8;
extern "C" SymbolChunk** g_ButtonSoundChunks_1641E4FF0;
extern "C" void ActivateButton_140497F40(Button*);
extern "C" int ButtonCode_RemapJoystick(int);
extern "C" void PanelKey_1404C72B0(Button*, int);
extern "C" void ActivateSecondary_140497E40(Button*);
}

// @decomp va=0x140499b10 symbol=Button_HandleActivation_140499B10 status=cleaned name=vgui::Button::HandleActivation subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_HandleActivation_140499B10(Button* button, int code)
{
    if (!Invoke<63, bool>(button) || !Invoke<298, bool>(button, code))
        return;

    if (button->activationType == 1)
    {
        if (Invoke<145, bool>(button))
            Invoke<15, void>(button, false);

        if (button->activateOnPrimary && code == 0x6d)
            return ActivateButton_140497F40(button);

        if (button->activateOnSecondary && code == 0x6e)
        {
            if (!Invoke<70, bool>(button))
                return;
            auto slot = button->images;
            size_t remaining = 2;
            do
            {
                auto image = *slot;
                if (image)
                    Invoke<1, void>(image, 6);
                ++slot;
            }
            while (--remaining);
            return ActivateSecondary_140497E40(button);
        }
        return Invoke<295, void>(button);
    }

    const u16 sound = button->sound;
    if (sound != 0xffff)
    {
        auto surface = g_Surface_14D40B3B0;
        const auto& symbol = g_ButtonSounds_1641E4FB8[sound];
        auto name = reinterpret_cast<const char*>(g_ButtonSoundChunks_1641E4FF0[symbol.chunk])
            + (sizeof(SymbolChunk) + symbol.offset);
        static_cast<volatile Surface*>(surface)->methods->PlaySound(surface, name);
    }
    if (!Invoke<294, bool>(button) || button->activationType != 0)
        return;
    if (Invoke<145, bool>(button))
        Invoke<15, void>(button, false);
    Invoke<286, void>(button, true);
    Invoke<5, void>(button);
    auto input = g_Input_14D40B3B8;
    const auto methods = input->methods;
    methods->Focus(input, Invoke<0, void*>(button));
}

// @decomp va=0x140499e40 symbol=Button_OnKeyCodePressed_140499E40 status=cleaned name=Button::OnKeyCodePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_OnKeyCodePressed_140499E40(Button* button, int code)
{
    const int mapped = ButtonCode_RemapJoystick(code);
    if (button->activateOnPrimary && mapped == 0x75)
    {
        if (Invoke<63, bool>(button))
        {
            if (button->activationType != 2)
                ActivateButton_140497F40(button);
            return;
        }
    }
    else if (mapped == 0x73)
    {
        if (Invoke<63, bool>(button))
        {
            Invoke<281, void>(button, true);
            button->flags |= 0x20;
            if (button->activationType != 2)
                Invoke<295, void>(button);
            return;
        }
    }

    if (unsigned(code) - 0x40 <= 1 &&
        !g_Input_14D40B3B8->methods->IsMouseDown(g_Input_14D40B3B8, 0x51) &&
        !g_Input_14D40B3B8->methods->IsMouseDown(g_Input_14D40B3B8, 0x52))
    {
        Invoke<281, void>(button, true);
        unsigned mouseCode;
        _addcarry_u32(0, 0x6c, 0, &mouseCode);
        button->flags |= 0x20;
        _ReadBarrier();
        Invoke<110, void>(button, int(mouseCode));
        if (Invoke<294, bool>(button))
            g_Input_14D40B3B8->methods->Focus(g_Input_14D40B3B8, nullptr);
        return;
    }

    button->flags &= ~0x20;
    PanelKey_1404C72B0(button, code);
}
} // namespace src_m5

// --- Merged from zq2e_control_state.cpp ---
namespace src_m6 {
namespace
{
struct KeyValues;
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[13];
        bool (*RequestInfo)(Panel*, KeyValues*);
        void* reserved[9];
        const char* (*Name)(Panel*);
    }* methods;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

struct KeySystem
{
    struct Methods
    {
        void* slot;
        KeyValues* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* reserved[7];
        int (*Symbol)(KeySystem*, int&, const char*, bool);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" KeySystem g_System_141F105C0;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}

struct KeyValues
{
    unsigned name : 24;
    unsigned nameLow : 8;
    void* text;
    void* wide;
    void* value;
    void* reserved;
    union
    {
        unsigned flags;
        struct { u16 type; u16 nameHigh; };
    };
    KeyValues *peer, *child, *chain;
    void* extra;
};
extern "C" void Destroy_140473210(KeyValues*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);

static FORCEINLINE KeyValues* Create(const char* name)
{
    auto kv = g_System_141F105C0.methods->Allocate(&g_System_141F105C0, 0x50);
    if (kv)
    {
        kv->name = 0;
        kv->nameLow = 0;
        kv->flags = 0;
        kv->child = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->text = nullptr;
        kv->wide = nullptr;
        kv->value = nullptr;
        int symbol = -1;
        int index = g_System_141F105C0.methods->Symbol(&g_System_141F105C0, symbol, name, true);
        kv->name = symbol;
        kv->nameLow = index;
        kv->nameHigh = index >> 8;
    }
    else
        kv = nullptr;
    return kv;
}

static FORCEINLINE void Release(KeyValues* kv)
{
    if (kv)
    {
        Destroy_140473210(kv);
        g_System_141F105C0.methods->Free(&g_System_141F105C0, kv);
    }
}
}

// @decomp va=0x1404a0190 symbol=GetState_1404A0190 status=cleaned name=vgui::EditablePanel::GetControlState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetState_1404A0190(Panel* panel, const char* name, int fallback)
{
    u64 address;
    _addcarry_u64(0, 0, u64(name), &address);
    auto item = Find(panel, reinterpret_cast<const char*>(address));
    if (!item)
        return fallback;
    auto kv = Create("GetState");
    if (!item->methods->RequestInfo(item, kv))
        return fallback;
    fallback = GetInt_1404748F0(kv, "state", fallback);
    Release(kv);
    return fallback;
}
} // namespace src_m6

// --- Merged from zq2e_control_text.cpp ---
namespace src_m7 {
namespace
{
struct KeyValues;
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[13];
        bool (*RequestInfo)(Panel*, KeyValues*);
        void* reserved[9];
        const char* (*Name)(Panel*);
    }* methods;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

struct KeySystem
{
    struct Methods
    {
        void* slot;
        KeyValues* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* reserved[7];
        int (*Symbol)(KeySystem*, int&, const char*, bool);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" KeySystem g_System_141F105C0;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
}

namespace
{
struct KeyValues
{
    unsigned name : 24;
    unsigned nameLow : 8;
    void* text;
    void* wide;
    void* value;
    void* reserved;
    union
    {
        unsigned flags;
        struct { u16 type; u16 nameHigh; };
    };
    KeyValues *peer, *child, *chain;
    void* extra;
};
extern "C" void Destroy_140473210(KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE KeyValues* Create(const char* name)
{
    auto kv = g_System_141F105C0.methods->Allocate(&g_System_141F105C0, 0x50);
    if (kv)
    {
        kv->name = 0;
        kv->nameLow = 0;
        kv->flags = 0;
        kv->child = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->text = nullptr;
        kv->wide = nullptr;
        kv->value = nullptr;
        int symbol = -1;
        int index = g_System_141F105C0.methods->Symbol(&g_System_141F105C0, symbol, name, true);
        kv->name = symbol;
        kv->nameLow = index;
        kv->nameHigh = index >> 8;
    }
    else
        kv = nullptr;
    return kv;
}

static FORCEINLINE void Release(KeyValues* kv)
{
    if (kv)
    {
        Destroy_140473210(kv);
        g_System_141F105C0.methods->Free(&g_System_141F105C0, kv);
    }
}
}

// @decomp va=0x1404a0370 symbol=GetText_1404A0370 status=cleaned name=vgui::EditablePanel::GetControlText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetText_1404A0370(Panel* panel, const char* name, char* output, int size, const char* fallback)
{
    auto item = Find(panel, name);
    auto kv = Create("GetText");
    const s64 capacity = size;
    u64 length;
    if (item && item->methods->RequestInfo(item, kv))
    {
        length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity));
        Copy_1411BD6D0(output, GetString_140474AE0(kv, "text", fallback), length);
        if (int(capacity) > 0)
            output[capacity - 1] = 0;
    }
    else
    {
        length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity));
        Copy_1411BD6D0(output, fallback, length);
        if (int(capacity) > 0)
            output[capacity - 1] = 0;
    }
    // The caller supplies space for at least the terminator.
    output[length - 1] = 0;
    Release(kv);
}
} // namespace src_m7

// --- Merged from zq2e_editable_init.cpp ---
namespace src_m8 {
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
    message.type1 = key ? 10 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct EditablePanel
{
    Methods* methods;
    byte reserved[0x280];
    Methods* focusMethods;
    long long current, defaultButton, active;
    EditablePanel* owner;
    bool enabled;
};
// Keep the focus manager's initial handle writes separate from its reset.
FORCEINLINE EditablePanel* Focus(EditablePanel* self)
{
    return reinterpret_cast<EditablePanel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(self))));
}

extern "C" Methods g_Methods_141376200;
extern "C" void Panel_Init_1404C1920(EditablePanel*, void*, const char*);
extern "C" void Setup_14049E8B0(EditablePanel*);
extern "C" void Default_1404A08E0();
extern "C" void Current_1404A08D4();
extern "C" void Find_1404A08EC();
static bool g_Default_1696CC753;
static bool g_Current_1696CC755;
static bool g_Find_1696CC752;
extern "C" Methods g_Methods_141375858;
extern "C" const char* ClassName_140281CC0();
static bool g_MessagesRegistered_1696CC754;
static bool g_AnimationsRegistered_1696CC751;
static bool g_VariablesRegistered_1696CC756;
}

// @decomp va=0x14049e5b0 symbol=EditablePanel_Init_14049E5B0 status=cleaned name=vgui::EditablePanel::EditablePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE EditablePanel* EditablePanel_Init_14049E5B0(EditablePanel* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_141375858;
    if (!g_MessagesRegistered_1696CC754)
    {
        g_MessagesRegistered_1696CC754 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "EditablePanel");
        entry->className = ClassName_140281CC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC751)
    {
        g_AnimationsRegistered_1696CC751 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "EditablePanel");
        entry->className = ClassName_140281CC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC756)
    {
        g_VariablesRegistered_1696CC756 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "EditablePanel");
        entry->className = ClassName_140281CC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Default_1696CC753, "EditablePanel", "DefaultButtonSet", Default_1404A08E0, "button");
    Install(g_Current_1696CC755, "EditablePanel", "CurrentDefaultButtonSet", Current_1404A08D4, "button");
    Install(g_Find_1696CC752, "EditablePanel", "FindDefaultButton", Find_1404A08EC);
    self->focusMethods = &g_Methods_141376200;
    Focus(self)->current = -1;
    Focus(self)->defaultButton = -1;
    self->active = -1;
    Focus(self)->owner = self;
    Focus(self)->active = -1;
    self->enabled = false;
    self->current = -1;
    self->defaultButton = -1;
    Setup_14049E8B0(self);
    return self;
}
} // namespace src_m8

// --- Merged from zq2e_focus.cpp ---
namespace src_m9 {
namespace
{
struct KeyValues;
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Allocate)(KeySystem*, size_t);
    }* methods;
};

struct VGui
{
    struct Methods
    {
        void* slots0[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*ResolveHandle)(VGui*, s64);
        void* slots1[3];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};

struct FocusNavGroup
{
    byte reserved[0x10];
    s64 currentDefault;
};

extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeySystem g_KeySystem_141F105C0;
extern "C" KeyValues* InitKeyValueInt_140472FB0(KeyValues*, const char*, const char*, int);

static FORCEINLINE void* Resolve(VGui* manager, s64 handle)
{
    if (handle == -1 || !manager)
        return nullptr;
    return manager->methods->ResolveHandle(manager, handle);
}

static FORCEINLINE void PostCurrentDefault(FocusNavGroup* group, int state)
{
    auto memory = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
    auto message = memory ? InitKeyValueInt_140472FB0(memory, "SetAsCurrentDefaultButton", "state", state) : nullptr;
    auto handle = group->currentDefault;
    auto manager = g_VGui_14D40B3C0;
    auto target = Resolve(manager, handle);
    manager->methods->PostMessage(manager, target, message, nullptr, 0.0f);
}
}

// @decomp va=0x1404a1a00 symbol=FocusNavGroup_SetCurrentDefault_1404A1A00 status=cleaned name=vgui::FocusNavGroup::SetCurrentDefaultButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FocusNavGroup_SetCurrentDefault_1404A1A00(FocusNavGroup* group, void* button, bool notify)
{
    auto handle = group->currentDefault;
    auto manager = g_VGui_14D40B3C0;
    void* current;
    if (handle != -1 && manager)
    {
        current = manager->methods->ResolveHandle(manager, handle);
        manager = g_VGui_14D40B3C0;
    }
    else
        current = nullptr;
    if (button == current)
        return;

    if (notify)
    {
        handle = group->currentDefault;
        if (handle != -1 && manager)
        {
            if (manager->methods->ResolveHandle(manager, handle))
                PostCurrentDefault(group, 0);
            manager = g_VGui_14D40B3C0;
        }
    }

    if (button)
    {
        handle = manager->methods->MakeHandle(manager, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(button)))));
        manager = g_VGui_14D40B3C0;
    }
    else
        handle = -1;
    reinterpret_cast<FocusNavGroup*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(group))))->currentDefault = handle;
    if (notify && Resolve(manager, handle))
        PostCurrentDefault(group, 1);
}
} // namespace src_m9

// --- Merged from zq2e_frame.cpp ---
namespace src_m10 {
namespace {
struct Button;
struct Menu;

template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}

struct Button
{
    void** methods;
    byte reserved[0x468];
    Menu* menu;
    int initialX;
    int initialY;
    byte flags;
    byte reserved2[7];
    void* image;
};

struct Input;
struct PanelManager;

extern "C" Input* g_Input_14D40B3B8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void ResetButton_140497E90(Button*);
extern "C" void SetSelected_140497C50(Button*, bool);

static FORCEINLINE void ScreenToLocal(Button* button, int& x, int& y)
{
    auto manager = g_PanelManager_14D40B358;
    auto managerMethods = *reinterpret_cast<void***>(manager);
    auto handle = Invoke<0, void*>(button);
    int panelX, panelY;
    reinterpret_cast<void (*)(PanelManager*, void*, int*, int*)>(managerMethods[19])(manager, handle, &panelX, &panelY);
    x -= panelX;
    y -= panelY;
}

static FORCEINLINE int Width(Button* button)
{
    int panelWidth, panelHeight;
    auto manager = g_PanelManager_14D40B358;
    auto managerMethods = *reinterpret_cast<void***>(manager);
    auto handle = Invoke<0, void*>(button);
    reinterpret_cast<void (*)(PanelManager*, void*, int*, int*)>(managerMethods[12])(manager, handle, &panelWidth, &panelHeight);
    return panelWidth;
}

static_assert(offsetof(Button, image) == 0x488, "button image offset");
}

// @decomp va=0x1404bbbc0 symbol=FrameSystemButton_Activate_1404BBBC0 status=cleaned name=vgui::FrameSystemButton::DoClick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameSystemButton_Activate_1404BBBC0(Button* button)
{
    if ((button->flags & 1) && button->image)
    {
        int x, y;
        Invoke<8, void>(g_Input_14D40B3B8, &x, &y);

        ScreenToLocal(button, x, y);
        auto image = button->image;
        int imageWidth;
        int imageHeight;
        Invoke<2, void>(image, &imageWidth, &imageHeight);
        int panelWidth = Width(button);
        if (x <= panelWidth - imageWidth - 2 || Invoke<323, int>(button) <= 1)
        {
            ResetButton_140497E90(button);
            return;
        }
    }
    auto menu = button->menu;
    if (!menu)
        return;
    if (Invoke<39, bool>(menu))
    {
        Invoke<325, void>(button);
        return;
    }
    if (!Invoke<63, bool>(button->menu))
        return;
    Invoke<139, void>(button->menu);
    Invoke<239, void>(button->menu, button, button->initialX, button->initialY, false);
    Invoke<65, void>(button);
    Invoke<321, void>(button, button->menu);
    SetSelected_140497C50(button, true);
    Invoke<38, void>(button->menu, true);
    Invoke<15, void>(button->menu, false);
}
} // namespace src_m10

// --- Merged from zq2e_graph_destroy.cpp ---
namespace src_m11 {
namespace
{
struct Link
{
    void* data;
    int previous;
    int next;
};

struct GraphPanel
{
    byte reserved[0x280];
    BufferCleanup::Buffer linkStorage;
    int head, tail, firstFree, linkCount;
    int reserved2, lastAllocated;
    byte reserved3[0x28];
    BufferCleanup::Buffer sampleStorage;
    int sampleCount;
    byte reserved4[0xc];
};
static_assert(sizeof(GraphPanel) == 0x300, "GraphPanel size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404a84e0 symbol=DeleteGraphPanel_1404A84E0 status=cleaned name=vgui::GraphPanel::DeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE GraphPanel* DeleteGraphPanel_1404A84E0(GraphPanel* panel, unsigned flags)
{
    panel->sampleCount = 0;
    BufferCleanup::Purge(panel->sampleStorage);
    BufferCleanup::Purge(panel->sampleStorage);
    if (panel->lastAllocated != -1)
    {
        int index = panel->head;
        if (index != -1)
        {
            do
            {
                auto& link = static_cast<Link*>(panel->linkStorage.data)[index];
                int next = static_cast<Link*>(panel->linkStorage.data)[index].next;
                link.previous = index;
                link.next = next == -1 ? panel->firstFree : next;
                index = next;
            } while (index != -1);
        }
        if (panel->head != -1)
            panel->firstFree = panel->head;
        panel->head = -1;
        panel->tail = -1;
        panel->linkCount = 0;
    }
    BufferCleanup::Purge(panel->linkStorage);
    DestroyPanel_1404C3050(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
} // namespace src_m11

// --- Merged from zq2e_key.cpp ---
namespace src_m12 {
namespace {
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct Panel
{
    void** methods;
    byte reserved[0xe0];
    u32 delegate;
};
struct VGui;
struct PanelManager;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" s64 g_DraggingSlider_1417386C8;
extern "C" bool IsInputTarget_1404C5740(void*);

static FORCEINLINE Panel* ResolveDraggedPanel(s64 handle)
{
    if (handle != -1)
    {
        auto resolved = Invoke<19, void*>(g_VGui_14D40B3C0, handle);
        if (resolved)
            return Invoke<78, Panel*>(g_PanelManager_14D40B358, resolved, g_Module_167F4FAF0);
    }
    return nullptr;
}
struct HandleEntry
{
    u32 serial;
    u32 reserved;
    Panel* panel;
};

extern "C" HandleEntry* g_GroupEntries_1641E4F28;
extern "C" u32 g_GroupCapacity_1641E4F40;

static FORCEINLINE Panel* ResolvePanel(u32 handle)
{
    if (handle != 0xffffffff)
    {
        const auto index = handle & 0xfffff;
        if (index < g_GroupCapacity_1641E4F40)
        {
            const auto& entry = g_GroupEntries_1641E4F28[index];
            const u32 serial = entry.serial;
            if ((serial & 0x7fffffff) == handle >> 20 && static_cast<int>(serial) >= 0)
                return entry.panel;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1404c5b30 symbol=Panel_OnKeyPressed_1404C5B30 status=cleaned name=vgui::Panel::OnKeyPressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_OnKeyPressed_1404C5B30(Panel* panel, int key)
{
    if (ResolveDraggedPanel(g_DraggingSlider_1417386C8))
    {
        auto dragging = ResolveDraggedPanel(g_DraggingSlider_1417386C8);
        const auto* state = Invoke<164, const byte*>(dragging);
        const bool active = state[3] != 0;
        dragging = ResolveDraggedPanel(g_DraggingSlider_1417386C8);
        Invoke<208, void>(dragging, true, key, false);
        if (active)
            return;
    }
    if (!IsInputTarget_1404C5740(Invoke<0, void*>(panel)) ||
        Invoke<84, bool>(panel) ||
        !Invoke<144, bool>(panel))
        return;
    if (Invoke<83, bool>(panel))
    {
        auto target = ResolvePanel(panel->delegate);
        if (Invoke<13, bool>(target, key, panel))
            return;
    }
    Invoke<112, void>(panel, key);
}
} // namespace src_m12

// --- Merged from zq2e_list_node.cpp ---
namespace src_m13 {
// VGUI: allocates and initializes a linked-list node, growing backing memory when needed.

namespace
{
using Index = int;
struct Node
{
    long long value;
    Index previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct List
{
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(List& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= (Index)-1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    Allocator* allocator = g_Allocator_14D40B538;
    Node* resized;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        resized = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        resized = allocator->Allocate(size);
    }
    list.memory = resized;
}

extern "C" int g_FailedGrowth_1696CC84C;
extern "C" int g_InvalidNode_1696CC81C;

// @decomp va=0x1404b7050 symbol=NewListNode_1404B7050 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1404B7050(List* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CC84C < 10)
                    ++g_FailedGrowth_1696CC84C;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CC81C < 10)
                ++g_InvalidNode_1696CC81C;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}

extern "C" int g_FailedGrowth_1696CC86C;
extern "C" int g_InvalidNode_1696CC85C;

// @decomp va=0x1404ba580 symbol=NewListNode_1404BA580 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1404BA580(List* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CC86C < 10)
                    ++g_FailedGrowth_1696CC86C;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CC85C < 10)
                ++g_InvalidNode_1696CC85C;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}

extern "C" int g_FailedGrowth_1696CCB84;
extern "C" int g_InvalidNode_1696CCB88;

// @decomp va=0x1404ec2d0 symbol=NewListNode_1404EC2D0 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1404EC2D0(List* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CCB84 < 10)
                    ++g_FailedGrowth_1696CCB84;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCB88 < 10)
                ++g_InvalidNode_1696CCB88;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}

extern "C" int g_FailedGrowth_1696CCC0C;
extern "C" int g_InvalidNode_1696CCC14;

// @decomp va=0x14050a470 symbol=NewListNode_14050A470 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_14050A470(List* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CCC0C < 10)
                    ++g_FailedGrowth_1696CCC0C;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCC14 < 10)
                ++g_InvalidNode_1696CCC14;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}

extern "C" int g_FailedGrowth_1696CCC94;
extern "C" int g_InvalidNode_1696CCC84;

// @decomp va=0x1405116f0 symbol=NewListNode_1405116F0 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1405116F0(List* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CCC94 < 10)
                    ++g_FailedGrowth_1696CCC94;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCC84 < 10)
                ++g_InvalidNode_1696CCC84;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}
} // namespace src_m13

// --- Merged from zq2e_menubar.cpp ---
namespace src_m14 {
namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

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
    byte reserved[12];
};

extern "C" int UtlVec96_AddToTail(void*, PanelMessage*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* event, void (*handler)(), int type, const char* key)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "MenuBar");
    message.name = event;
    message.method = raw;
    message.count = type ? 1 : 0;
    message.type1 = type;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    UtlVec96_AddToTail(map, &message);
}

struct MenuBar
{
    void** methods;
    byte panel[0x278];
    void* buttons;
    s64 capacity, growSize;
    int count, reserved, active;
};
extern "C" void Panel_Init_1404C1920(MenuBar*, void*, const char*);
extern "C" void MenuClose_1404BB480();
extern "C" void CursorEnteredMenuButton_1404BB48C();
extern "C" bool g_MenuCloseRegistered_1696CC8A8;
extern "C" bool g_CursorEnteredMenuButtonRegistered_1696CC8B1;
extern "C" void* g_Methods_14137EC10[];
extern "C" void* Create_1404BA870();
static bool g_MessagesRegistered_1696CC8B0;
extern "C" bool g_AnimationsRegistered_1696CC89D;
extern "C" bool g_VariablesRegistered_1696CC89C;
}

// @decomp va=0x1404ba8d0 symbol=InitMenuBar_1404BA8D0 status=cleaned name=MenuBar::MenuBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuBar* InitMenuBar_1404BA8D0(MenuBar* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = g_Methods_14137EC10;
    if (!g_MessagesRegistered_1696CC8B0)
    {
        g_MessagesRegistered_1696CC8B0 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "MenuBar");
        entry->factory = Create_1404BA870;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC89D)
    {
        g_AnimationsRegistered_1696CC89D = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "MenuBar");
        entry->factory = Create_1404BA870;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC89C)
    {
        g_VariablesRegistered_1696CC89C = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "MenuBar");
        entry->factory = Create_1404BA870;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_MenuCloseRegistered_1696CC8A8, "MenuClose", MenuClose_1404BB480, 0, nullptr);
    Install(message, g_CursorEnteredMenuButtonRegistered_1696CC8B1, "CursorEnteredMenuButton", CursorEnteredMenuButton_1404BB48C, 3, "VPanel");
    self->buttons = nullptr;
    static_cast<volatile MenuBar*>(self)->capacity = 0;
    self->growSize = 0;
    self->count = 0;
    self->active = 0;
    return self;
}
} // namespace src_m14

// --- Merged from zq2e_panel_cleanup.cpp ---
namespace src_m15 {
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
        void* other[48];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};
struct Item
{
    Panel* panel;
    Panel* label;
    int prev, next;
};

struct Items
{
    BufferCleanup::Buffer storage;
    int head, tail, firstFree, count, allocated, last;
    Item* elements;

    FORCEINLINE Item& operator[](int i)
    {
        return static_cast<Item*>(storage.data)[i];
    }

    FORCEINLINE void RemoveAll()
    {
        if (last == -1)
            return;
        for (int i = head; i != -1;)
        {
            auto& item = (*this)[i];
            int next = (*this)[i].next;
            (*this)[i].prev = i;
            item.next = next == -1 ? firstFree : next;
            i = next;
        }
        if (head != -1)
            firstFree = head;
        head = tail = -1;
        count = 0;
    }
};
struct PanelListPanel
{
    struct Methods
    {
        void* slots[72];
        void (*InvalidateLayout)(PanelListPanel*, int, int);
    }* methods;
    byte pad[0x278];
    Items items;
    List sorted;
};

extern "C" PanelListPanel::Methods Methods_141383758;
extern "C" void ClearItems_1404D76B0(Items*);
extern "C" void DestroyPanel_1404C3050(PanelListPanel*);
}

// @decomp va=0x1404d6900 symbol=PanelListPanel_Destroy_1404D6900 status=cleaned name=PanelListPanel_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PanelListPanel_Destroy_1404D6900(PanelListPanel* self)
{
    self->methods = &Methods_141383758;
    for (int i = self->items.head; i != -1; i = self->items[i].next)
    {
        auto panel = self->items[i].panel;
        if (panel)
            panel->methods->Destroy(panel, 1);
    }
    auto& items = self->items;
    items.RemoveAll();
    static_cast<volatile PanelListPanel*>(self)->sorted.count = 0;
    static_cast<volatile PanelListPanel*>(self)->methods->InvalidateLayout(self, false, false);
    self->sorted.Destroy();
    ClearItems_1404D76B0(&items);
    BufferCleanup::Purge(items.storage);
    DestroyPanel_1404C3050(self);
}
} // namespace src_m15

// --- Merged from zq2e_panel_tree.cpp ---
namespace src_m16 {
// Allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[18];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x14052dea0 symbol=NewTreeNode_14052DEA0 status=cleaned name=NewTreeNode subsys=vgui_and_input
extern "C" Index NewTreeNode_14052DEA0(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m16

// --- Merged from zq2e_progress_bar.cpp ---
namespace src_m17 {
namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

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
    byte reserved[12];
};

extern "C" int UtlVec96_AddToTail(void*, PanelMessage*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* event, void (*handler)(), int type, const char* key)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "ProgressBar");
    message.name = event;
    message.method = raw;
    message.count = 1;
    message.type1 = type;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    UtlVec96_AddToTail(map, &message);
}

struct ProgressBar
{
    void** methods;
    byte panel[0x278];
    int segment;
    u32 progressBits;
    int gap;
    int segmentWidth;
    s64 inset;
    const char* variable;
};
extern "C" void Panel_Init_1404C1920(ProgressBar*, void*, const char*);
extern "C" void SetProgress_140483CA8();
extern "C" void DialogVariables_140483CB4();
extern "C" bool g_SetProgressRegistered_1696CCA18;
extern "C" bool g_DialogVariablesRegistered_1696CC9E8;
extern "C" void* g_Methods_141384738[];
extern "C" void* Create_1404D7A90();
static bool g_MessagesRegistered_1696CC9E9;
extern "C" bool g_AnimationsRegistered_1696CCA08;
extern "C" bool g_VariablesRegistered_1696CCA30;
}

// @decomp va=0x1404d7c00 symbol=InitProgressBar_1404D7C00 status=cleaned name=ProgressBar::ProgressBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ProgressBar* InitProgressBar_1404D7C00(ProgressBar* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = g_Methods_141384738;
    if (!g_MessagesRegistered_1696CC9E9)
    {
        g_MessagesRegistered_1696CC9E9 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "ProgressBar");
        entry->factory = Create_1404D7A90;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCA08)
    {
        g_AnimationsRegistered_1696CCA08 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ProgressBar");
        entry->factory = Create_1404D7A90;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCA30)
    {
        g_VariablesRegistered_1696CCA30 = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "ProgressBar");
        entry->factory = Create_1404D7A90;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_SetProgressRegistered_1696CCA18, "SetProgress", SetProgress_140483CA8, 4, "progress");
    Install(message, g_DialogVariablesRegistered_1696CC9E8, "DialogVariables", DialogVariables_140483CB4, 7, nullptr);
    static_cast<volatile ProgressBar*>(self)->progressBits = 0;
    self->variable = nullptr;
    self->segment = 0;
    self->gap = 4;
    self->segmentWidth = 8;
    self->inset = 4;
    return self;
}
} // namespace src_m17

// --- Merged from zq2e_rich_text.cpp ---
namespace src_m18 {
namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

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
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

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
    byte reserved[12];
};

extern "C" int UtlVec96_AddToTail(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr, int type = 2)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), panel);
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
    UtlVec96_AddToTail(map, &message);
}

struct RichTextCommon;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, RichTextCommon*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}
extern "C" ScrollBar* ConstructScrollBar_1404E39A0(void*, RichTextCommon*, const char*, bool);
struct Surface
{
    struct Table
    {
        void* slots[53];
        void (*ScreenSize)(Surface*, int*, int*);
        void* other[64];
        void (*BaseSize)(Surface*, int*, int*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
struct Vector
{
    void* data;
    s64 capacity, grow;
    int size;
    FORCEINLINE void Init()
    {
        data = nullptr;
        capacity = 0;
        grow = 0;
        size = 0;
    }
};
struct Format
{
    unsigned color;
    int index;
    float start;
    float duration;
    void* data;
    int flags;
};
extern "C" void AddFormat_1404E1AF0(Vector*, Format*);
extern "C" void RichTextCommon_GotoTextEndScroll(RichTextCommon*);
extern "C" void RichTextCommon__vfunc_299_w5g(RichTextCommon*);
struct RichTextCommon
{
    Methods* methods;
    byte unused[0x90];
    unsigned flags;
    byte pad[0x58];
    int cursor;
    byte rest[0x188];
    ScrollBar* bar;
    bool dirty, recalc, scroll, hide, drawing;
    Vector text, lines, formats;
    bool selectable;
    byte gap[11];
    int selection;
    bool selecting, dragging;
    int first, last, position, maxChars;
    int start, end;
    u16 mode, state;
    int fontSize;
    int font;
    char material[32];
    void* other;
    void* target;
    Vector panels;
    int offset;
    unsigned color;
    int insetX, insetY;
    void* handle;
    int left, top, width, height;
    bool scrollbarVisible;
    byte extra[11];
    int count;
};
extern "C" const volatile float g_FadeTime_1415BC4B8;
static FORCEINLINE void InitialFormat(RichTextCommon* self)
{
    Format format;
    format.start = 0.0f;
    format.duration = g_FadeTime_1415BC4B8;
    static_cast<volatile Format&>(format).color = self->color;
    format.index = 0;
    format.flags = 0;
    AddFormat_1404E1AF0(&self->formats, &format);
}
extern "C" void Panel_Init_1404C1920(RichTextCommon*, void*, const char*);
extern "C" Methods g_Methods_141387828;
extern "C" const char* ClassName_1404D9D10();
static bool g_MessagesRegistered_1696CCA86;
static bool g_AnimationsRegistered_1696CCAD0;
static bool g_VariablesRegistered_1696CCAA0;
static bool g_DoCutSelected_1696CCAA3;
extern "C" void DoCutSelected_1404E1C90();
static bool g_DoCopySelected_1696CCAC0;
extern "C" void DoCopySelected_1404E1C78();
static bool g_SetText_1696CCAC1;
extern "C" void SetText_1404E1C9C();
static bool g_ScrollBarSliderMoved_1696CCAB4;
extern "C" void ScrollBarSliderMoved_1404E1C84();
static bool g_ClickPanel_1696CCA87;
extern "C" void ClickPanel_1404E1CA8();
}

// @decomp va=0x1404da2f0 symbol=RichTextCommon_Init_1404DA2F0 status=cleaned name=RichTextCommon::RichTextCommon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE RichTextCommon* RichTextCommon_Init_1404DA2F0(RichTextCommon* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_141387828;
    if (!g_MessagesRegistered_1696CCA86)
    {
        g_MessagesRegistered_1696CCA86 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "RichTextCommon");
        entry->className = ClassName_1404D9D10;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCAD0)
    {
        g_AnimationsRegistered_1696CCAD0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RichTextCommon");
        entry->className = ClassName_1404D9D10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCAA0)
    {
        g_VariablesRegistered_1696CCAA0 = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "RichTextCommon");
        entry->className = ClassName_1404D9D10;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_DoCutSelected_1696CCAA3, "RichTextCommon", "DoCutSelected", DoCutSelected_1404E1C90);
    Install(message, g_DoCopySelected_1696CCAC0, "RichTextCommon", "DoCopySelected", DoCopySelected_1404E1C78);
    Install(message, g_SetText_1696CCAC1, "RichTextCommon", "SetText", SetText_1404E1C9C, "text", 8);
    Install(message, g_ScrollBarSliderMoved_1696CCAB4, "RichTextCommon", "ScrollBarSliderMoved", ScrollBarSliderMoved_1404E1C84);
    Install(message, g_ClickPanel_1696CCA87, "RichTextCommon", "ClickPanel", ClickPanel_1404E1CA8, "index", 2);
    self->text.Init();
    self->lines.Init();
    self->formats.Init();
    self->other = nullptr;
    self->panels.Init();
    self->color = 0;
    self->count = 0;
    self->drawing = false;
    self->start = 0;
    self->end = 0;
    self->mode = 0;
    memcpy(self->material, "drawtext_vgui_outlined", 23);
    auto allocator = g_MemAlloc_14D40B538;
    self->fontSize = 16;
    self->selectable = true;
    self->width = 0;
    self->height = 0;
    self->selection = 0;
    self->selecting = false;
    self->dragging = false;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    void* memory = allocator->Allocate(0x2c8);
    auto bar = memory ? ConstructScrollBar_1404E39A0(memory, self, "ScrollBar", true) : nullptr;
    self->bar = bar;
    bar->methods->SetTarget(bar, self);
    self->scrollbarVisible = true;
    self->maxChars = 65536;
    AddActionSignalTarget_1404C8680(self, self);
    self->first = -1;
    self->last = -1;
    static_cast<volatile RichTextCommon*>(self)->cursor = 3;
    self->left = 0;
    self->top = 0;
    self->mode = 0;
    self->state = 0;
    RichTextCommon_GotoTextEndScroll(self);
    union
    {
        byte rgba[4];
        unsigned color;
        int width;
    } temp;
    temp.rgba[0] = temp.rgba[1] = temp.rgba[2] = temp.rgba[3] = 0;
    self->color = temp.color;
    RichTextCommon__vfunc_299_w5g(self);
    int x, y;
    if (byte(self->flags >> 12) & 1)
    {
        int baseWidth, baseHeight, height;
        g_Surface_14D40B3B0->methods->BaseSize(g_Surface_14D40B3B0, &baseWidth, &baseHeight);
        g_Surface_14D40B3B0->methods->ScreenSize(g_Surface_14D40B3B0, &temp.width, &height);
        float scale = float(temp.width) / float(baseWidth);
        y = int(scale);
        x = int(3.0f * scale);
    }
    else { x = 3; y = 1; }
    self->insetX = x;
    self->insetY = y;
    InitialFormat(self);
    self->dirty = false;
    self->recalc = true;
    self->scroll = true;
    self->hide = false;
    return self;
}
} // namespace src_m18

// --- Merged from zq2e_surface_make_current.cpp ---
namespace src_m19 {
extern "C" __declspec(dllimport) int __stdcall SetRectRgn(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetViewportOrgEx(void*, int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void*, void*);

namespace
{
struct Context
{
    byte reserved[8];
    void* dc;
    byte pad[0x18];
    void* clip;
};
struct Client
{
    struct Methods
    {
        void* slots[8];
        void (*GetInsets)(Client*, int*, int*, int*, int*);
        void (*GetClip)(Client*, int*, int*, int*, int*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* slots[2];
        Context* (*GetContext)(Panel*);
        void* gap[15];
        void (*GetSize)(Panel*, int*, int*);
        void* gap2[6];
        void (*GetPos)(Panel*, int*, int*);
        void* gap3[19];
        Panel* (*Parent)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct Surface
{
    struct Methods
    {
        void* slots[189];
        void (*SetPanel)(Surface*, Panel*);
    }* methods;
    byte reserved[0x50];
    Panel* current;
    byte pad[0xf0];
    void* texture;
};
struct Rect
{
    int x, y, right, bottom;
};
}

// @decomp va=0x140514e60 symbol=WinSurface_Push_140514E60 status=cleaned name=CWin32Surface::PushMakeCurrent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void WinSurface_Push_140514E60(Surface* self, Panel* panel, bool useInsets)
{
    Panel* root = panel;
    while (root && !root->methods->GetContext(root))
        root = root->methods->Parent(root);
    self->methods->SetPanel(self, root);
    self->texture = nullptr;
    Rect insets;
    panel->client->methods->GetInsets(panel->client, &insets.x, &insets.y, &insets.right, &insets.bottom);
    if (!useInsets)
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&insets), _mm_setzero_si128());
    Rect base, bounds, clip;
    self->current->methods->GetPos(self->current, &base.x, &base.y);
    self->current->methods->GetSize(self->current, &base.right, &base.bottom);
    base.right += base.x;
    base.bottom += base.y;
    panel->methods->GetPos(panel, &bounds.x, &bounds.y);
    panel->methods->GetSize(panel, &bounds.right, &bounds.bottom);
    bounds.right += bounds.x;
    bounds.bottom += bounds.y;
    panel->client->methods->GetClip(panel->client, &clip.x, &clip.y, &clip.right, &clip.bottom);
    if (self->current == panel)
        SetViewportOrgEx(self->current->methods->GetContext(self->current)->dc, insets.x, insets.y, nullptr);
    else
        SetViewportOrgEx(self->current->methods->GetContext(self->current)->dc,
            bounds.x - base.x + insets.x, bounds.y - base.y + insets.y, nullptr);
    int left = clip.x - base.x;
    int top = clip.y - base.y;
    int right = clip.right - insets.right - base.x;
    int bottom = clip.bottom - insets.bottom - base.y;
    SetRectRgn(self->current->methods->GetContext(self->current)->clip, left, top, right, bottom);
    union { u64 address; Panel* ptr; };
    _addcarry_u64(0, u64(self->current), 0, &address);
    Panel* current = reinterpret_cast<Panel*>(address);
    Context* ctx = self->current->methods->GetContext(reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(current)))));
    auto dc = current->methods->GetContext(current)->dc;
    SelectObject(dc, static_cast<volatile Context*>(ctx)->clip);
}
} // namespace src_m19

// --- Merged from zq2e_tree_select_range.cpp ---
namespace src_m20 {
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


struct Node;
struct Entry {
    Node* node;
    int prev, next;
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
struct Node
{
    byte pad[0x27c];
    int id;
    byte gap[0x10];
    Node** children;
    byte gap2[0x10];
    int count, reserved;
    bool expanded;
};
struct Tree
{
    struct Methods {
        void* slots[56];
        void (*Post)(Tree*, KeyValues*);
        void* more[195];
        void (*Select)(Tree*, int, bool, bool, bool);
    }* methods;
    byte pad[0x278];
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
    byte unused[0x28];
    Node* root;
    byte pad2[0x28];
    int selected;
    byte pad3[0xc];
    int anchor;
};
extern "C" void Append_14029F440(Picks*);
extern "C" void Range_140507180(Node*, Picks*, bool&, bool&, int, int);
}

// @decomp va=0x140509750 symbol=Tree_Range_140509750 status=cleaned name=vgui::TreeView::SelectRange subsys=vgui_and_input
extern "C" void Tree_Range_140509750(Tree* tree, int target)
{
    int start = tree->anchor;
    if (unsigned(start) >= tree->limit || start > tree->last ||
        (tree->entries[start].prev == start && tree->entries[start].next != start)) {
        tree->methods->Select(tree, target, true, true, true);
        return;
    }
    auto root = tree->root;
    if (!root)
        return;
    Picks picks;
    {
        bool done, finished, started;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage.data), _mm_setzero_si128());
        done = false;
        finished = done;
        picks.storage.growSize = 0;
        picks.count = 0;
        started = false;
        if (root->id == start || root->id == target) {
            started = true;
            Append_14029F440(&picks);
            *static_cast<Node**>(picks.storage.data) = root;
            if (start == target)
                goto select;
        }
        if (root->expanded) {
            int count = root->count;
            for (int i = 0; i < count; ++i) {
                if (!done) {
                    Range_140507180(root->children[i], &picks, finished, started, start, target);
                    done = finished;
                }
            }
        }
    }
select:
    tree->methods->Post(
        reinterpret_cast<Tree*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree)))),
        new KeyValues("TreeViewStartRangeSelection"));
    tree->selected = 0;
    int count = picks.count;
    for (int i = 0; i < count; ++i)
        tree->methods->Select(tree, static_cast<Node**>(picks.storage.data)[i]->id, false, true, true);
    tree->methods->Post(
        reinterpret_cast<Tree*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree)))),
        new KeyValues("TreeViewFinishRangeSelection"));
}
} // namespace src_m20

// --- Merged from zq2r_image_panel.cpp ---
namespace src_m21 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Color
{
    byte value[4];
    Color(unsigned rgba)
    {
        value[0] = byte(rgba);
        value[1] = byte(rgba >> 8);
        value[2] = byte(rgba >> 16);
        value[3] = byte(rgba >> 24);
    }
    Color& operator=(const Color& rhs)
    {
        *reinterpret_cast<unsigned*>(value) = *reinterpret_cast<const unsigned*>(rhs.value);
        return *this;
    }
};
struct ImagePanel : Panel
{
    void* image;
    const char* name;
    size_t imageWidth, imageHeight;
    size_t reserved0;
    union
    {
        u64 colors;
        struct { Color fillColor, drawColor; };
    };
    int imageFlags;
    bool tiled;
    int alignment;
    int x, y, w, h;
    float scale;
    int frame;
};
extern "C" void ApplyColor_140496CA0(Panel*, Color*, const char*);
extern "C" Panel::Methods g_ImagePanelMethods_14137A100;
extern "C" void* CreateImagePanel_1404A90B0();
static bool g_MessagesRegistered_1696CC7D8;
static bool g_AnimationsRegistered_1696CC7BA;
static bool g_VariablesRegistered_1696CC7D9;
}

// @decomp va=0x1404a9110 symbol=ImagePanel_Init_1404A9110 status=cleaned name=vgui::ImagePanel::ImagePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ImagePanel* ImagePanel_Init_1404A9110(ImagePanel* self, Panel* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_ImagePanelMethods_14137A100;

    if (!g_MessagesRegistered_1696CC7D8)
    {
        g_MessagesRegistered_1696CC7D8 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ImagePanel");
        entry->factory = CreateImagePanel_1404A90B0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC7BA)
    {
        g_AnimationsRegistered_1696CC7BA = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ImagePanel");
        entry->factory = CreateImagePanel_1404A90B0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC7D9)
    {
        g_VariablesRegistered_1696CC7D9 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ImagePanel");
        entry->factory = CreateImagePanel_1404A90B0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    // Initialize both color slots before applying the panel defaults.
    new (&self->colors) u64(0);
    self->image = nullptr;
    self->name = nullptr;
    self->imageWidth = 0;
    self->imageHeight = 0;
    self->reserved0 = 0;
    self->x = 0;
    self->y = 0;
    self->w = 0;
    self->h = 0;
    self->fillColor = Color(0);
    Color white(0);
    for (int i = 0; i < 4; ++i)
        white.value[i] = 255;
    self->drawColor = white;
    self->imageFlags = 0;
    self->tiled = false;
    self->alignment = 0;
    self->methods->Repaint(self);
    ApplyColor_140496CA0(self, &self->fillColor, "fillcolor_override");
    ApplyColor_140496CA0(self, &self->drawColor, "drawcolor_override");
    new (&self->scale) float(1.0f);
    new (&self->frame) int(0);
    self->flags &= ~16;
    return self;
}
} // namespace src_m21

// --- Merged from zq2r_label_add_image.cpp ---
namespace src_m22 {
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
} // namespace src_m22

// --- Merged from zqnt_btnwide.cpp ---
namespace src_m23 {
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
    message.type1 = key ? 2 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct Button
{
    Methods* methods;
    byte pad[0x318];
    u16 flags;
    byte pad2[0x2e];
    void* images[4];
    byte pad3[0x10];
    struct State
    {
        void* data;
        long long capacity;
        long long grow;
        int count;
    } states[7];
};
extern "C" Methods g_Methods_141370EA0;
extern "C" const char* ClassName_140496F80();
extern "C" void Label_Init_1404AAA00(Button*, void*, const char*, const char*);
extern "C" void Label_Init_1404AAE00(Button*, void*, const char*, const wchar_t*);
extern "C" void SetupButton_140497820(Button*);
extern "C" void SetCommand_140498E80(Button*, const char*);
static bool g_MessagesRegistered_1696CC6E2;
static bool g_AnimationsRegistered_1696CC6E1;
static bool g_VariablesRegistered_1696CC6E8;
extern "C" void PressButton_14049A320();
static bool g_PressButton_1696CC6D5;
extern "C" void Hotkey_14049A308();
static bool g_Hotkey_1696CC6D6;
extern "C" void SetAsDefaultButton_14049A314();
static bool g_SetAsDefaultButton_1696CC6D4;
extern "C" void SetAsCurrentDefaultButton_14049A32C();
static bool g_SetAsCurrentDefaultButton_1696CC6D7;
extern "C" void SetState_140496C48();
static bool g_SetState_1696CC6E0;
}

// @decomp va=0x140497440 symbol=Button_Wide_140497440 status=cleaned name=Button::Button subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Button* Button_Wide_140497440(Button* self, void* parent, const char* name, const wchar_t* text, void*, const char*)
{
    Label_Init_1404AAE00(self, parent, name, text);
    self->methods = &g_Methods_141370EA0;
    if (!g_MessagesRegistered_1696CC6E2)
    {
        g_MessagesRegistered_1696CC6E2 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
    }

    if (!g_AnimationsRegistered_1696CC6E1)
    {
        g_AnimationsRegistered_1696CC6E1 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
    }

    if (!g_VariablesRegistered_1696CC6E8)
    {
        g_VariablesRegistered_1696CC6E8 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
    }

    Install(g_PressButton_1696CC6D5, "Button", "PressButton", PressButton_14049A320);
    Install(g_Hotkey_1696CC6D6, "Button", "Hotkey", Hotkey_14049A308);
    Install(g_SetAsDefaultButton_1696CC6D4, "Button", "SetAsDefaultButton", SetAsDefaultButton_14049A314, "state");
    Install(g_SetAsCurrentDefaultButton_1696CC6D7, "Button", "SetAsCurrentDefaultButton", SetAsCurrentDefaultButton_14049A32C, "state");
    Install(g_SetState_1696CC6E0, "Button", "SetState", SetState_140496C48, "state");
    self->flags = 0;
    self->images[0] = nullptr;
    self->images[1] = nullptr;
    self->images[2] = nullptr;
    self->images[3] = nullptr;
    auto* next = self->states;
    size_t remaining;
    _addcarry_u64(0, 7, 0, &remaining);
    do
    {
        auto& state = *next;
        state.data = nullptr;
        state.capacity = 0;
        state.grow = 0;
        state.count = 0;
        ++next;
    } while (--remaining);
    SetupButton_140497820(self);
    return self;
}

// @decomp va=0x140496ff0 symbol=Button_Init_140496FF0 status=cleaned name=Button::Button subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Button* Button_Init_140496FF0(Button* self, void* parent, const char* name, const char* text, void* target, const char* command)
{
    Label_Init_1404AAA00(self, parent, name, text);
    self->methods = &g_Methods_141370EA0;
    if (!g_MessagesRegistered_1696CC6E2)
    {
        g_MessagesRegistered_1696CC6E2 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
    }

    if (!g_AnimationsRegistered_1696CC6E1)
    {
        g_AnimationsRegistered_1696CC6E1 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
    }

    if (!g_VariablesRegistered_1696CC6E8)
    {
        g_VariablesRegistered_1696CC6E8 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
    }

    Install(g_PressButton_1696CC6D5, "Button", "PressButton", PressButton_14049A320);
    Install(g_Hotkey_1696CC6D6, "Button", "Hotkey", Hotkey_14049A308);
    Install(g_SetAsDefaultButton_1696CC6D4, "Button", "SetAsDefaultButton", SetAsDefaultButton_14049A314, "state");
    Install(g_SetAsCurrentDefaultButton_1696CC6D7, "Button", "SetAsCurrentDefaultButton", SetAsCurrentDefaultButton_14049A32C, "state");
    Install(g_SetState_1696CC6E0, "Button", "SetState", SetState_140496C48, "state");
    self->flags = 0;
    self->images[0] = nullptr;
    self->images[1] = nullptr;
    self->images[2] = nullptr;
    self->images[3] = nullptr;
    auto* next = self->states;
    size_t remaining;
    _addcarry_u64(0, 7, 0, &remaining);
    do
    {
        auto& state = *next;
        state.data = nullptr;
        state.capacity = 0;
        state.grow = 0;
        state.count = 0;
        ++next;
    } while (--remaining);
    SetupButton_140497820(self);

    if (target && command)
    {
        AddActionSignalTarget_1404C8680(self, target);
        SetCommand_140498E80(self, command);
    }
    return self;
}
} // namespace src_m23
