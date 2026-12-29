// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_clear.h"
#include <intrin.h>
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <string.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqui_tree_purge.cpp ---
namespace src_m0 {
// VGui: purges nodes and frees storage of a VGui CUtlRBTree.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

using namespace UtlTree;
extern "C" RBNode<u16, 12>* RBTree_Links_140481fc0(CUtlRBTree<u16, 12>*, u16);
}
// @decomp va=0x1404812b0 symbol=PurgeVGuiTree_1404812B0 status=cleaned name=PurgeVGuiTree subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeVGuiTree_1404812B0(CUtlRBTree<u16, 12>* tree)
{
    RemoveAll<u16, u16, 12, RBTree_Links_140481fc0>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
} // namespace src_m0

// --- Merged from zqui_tree_reveal.cpp ---
namespace src_m1 {
namespace {
struct Node;
struct Entry {
    Node* node;
    int prev, next;
};
struct Scroll {
    struct Methods {
        void* a[39];
        bool (*Visible)(Scroll*);
        void* b[199];
        void (*Set)(Scroll*, int);
        int (*Position)(Scroll*);
        void* c[3];
        int (*Window)(Scroll*);
    }* methods;
};
struct Tree {
    struct Methods {
        void* slots[72];
        void (*Layout)(Tree*, bool, bool);
        void* slots73[66];
        void (*Refresh)(Tree*);
        void* slots140[112];
        void (*Select)(Tree*, int, bool, bool, bool);
        void* slots253[6];
        int (*FirstSelected)(Tree*);
        void* slots260[23];
        int (*Height)(Tree*, int);
        void* slots284[8];
        int (*First)(Tree*);
        int (*Next)(Tree*, int);
        void* slots294[1];
        void (*Expand)(Tree*, int);
        void* slots296[3];
        void (*ClearChildren)(Tree*, int);
    }* methods;
    byte pad[0x278];
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
    byte unused[16];
    Scroll* scroll;
};
struct Node {
    struct Methods {
        void* slots[239];
        void (*Navigate)(Node*, Node*);
    }* methods;
    byte pad[0x274];
    int id, parent;
    byte unused[0x24];
    int children;
    int reserved;
    bool expanded;
    byte pad2[0x17];
    void* image;
    byte pad3[16];
    Tree* tree;
    int spare;
    byte flags;
};
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);
extern "C" void Update_140505C90(Node*);
static FORCEINLINE void Expand(Node* self)
{
    self->expanded = true;
    if (self->children < 1)
    {
        self->tree->methods->Expand(self->tree, self->id);
        if (self->children < 1)
        {
            self->flags &= ~1;
            self->expanded = false;
            goto layout;
        }
    }
    SetText_1404FEE10(self->image, "-", nullptr, 0);
    Update_140505C90(self);
layout:
    self->tree->methods->Layout(self->tree, false, false);
}
static FORCEINLINE int Height(Node* node)
{
    return node->tree->methods->Height(node->tree, node->id);
}
}

// @decomp va=0x140508fe0 symbol=Tree_Reveal_140508FE0 status=cleaned name=vgui::TreeView::MakeItemVisible subsys=vgui_and_input
extern "C" void Tree_Reveal_140508FE0(Tree* tree, int id)
{
    auto parent = tree->entries[id].node;
    {
        auto owner = parent->tree;
        int index = parent->parent;
        if (unsigned(index) >= owner->limit || index > owner->last)
            goto layout;
        s64 slot = index;
        if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
            owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
            goto layout;
        parent = owner->entries[slot].node;
    }
    while (parent)
    {
        if (!parent->expanded)
            Expand(parent);
        auto owner = parent->tree;
        int index = parent->parent;
        if (unsigned(index) >= owner->limit || index > owner->last)
            goto layout;
        s64 slot = index;
        if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
            owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
            goto layout;
        parent = owner->entries[slot].node;
    }
layout:
    tree->methods->Refresh(tree);
    if (tree->scroll->methods->Visible(tree->scroll))
    {
        int top = 0;
        for (int i = tree->methods->First(tree); i != id; i = tree->methods->Next(tree, i))
            top += Height(tree->entries[i].node);
        int bottom = top + Height(tree->entries[id].node);
        int position = tree->scroll->methods->Position(tree->scroll);
        int window = tree->scroll->methods->Window(tree->scroll);
        if (top < position)
            tree->scroll->methods->Set(tree->scroll, top);
        else if (bottom > position + window)
            tree->scroll->methods->Set(tree->scroll, bottom - window);
        tree->methods->Layout(tree, false, false);
    }
}
} // namespace src_m1

// --- Merged from zqui_tree_unlink.cpp ---
namespace src_m2 {
// VGui: unlinks a node from a 32-bit indexed VGui red-black tree.

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 32>;
using Node = UtlTree::RBNode<int, 32>;
extern "C" Node* RBTree_Links32_1404b6910(Tree*, int);
extern "C" void Tree_RemoveRebalance_1404B69A0(Tree*, int);

static FORCEINLINE void Replace(Tree* tree, int node, int replacement)
{
    if (node != tree->m_Root)
    {
        if (RBTree_Links32_1404b6910(tree, RBTree_Links32_1404b6910(tree, node)->m_Parent)->m_Left == node)
            tree->m_pElements[RBTree_Links32_1404b6910(tree, node)->m_Parent].m_Left = replacement;
        else
            tree->m_pElements[RBTree_Links32_1404b6910(tree, node)->m_Parent].m_Right = replacement;
    }
    else
        tree->m_Root = replacement;
}
}

// @decomp va=0x1404b66b0 symbol=VGuiTree_Unlink_1404B66B0 status=cleaned name=VGuiTree_Unlink subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiTree_Unlink_1404B66B0(Tree* tree, int node)
{
    if (node == -1)
        return;
    int next;
    if (RBTree_Links32_1404b6910(tree, node)->m_Left == -1 || RBTree_Links32_1404b6910(tree, node)->m_Right == -1)
        next = node;
    else
    {
        next = RBTree_Links32_1404b6910(tree, node)->m_Right;
        while (RBTree_Links32_1404b6910(tree, next)->m_Left != -1)
            next = RBTree_Links32_1404b6910(tree, next)->m_Left;
    }

    int child = RBTree_Links32_1404b6910(tree, next)->m_Left != -1 ?
        RBTree_Links32_1404b6910(tree, next)->m_Left : RBTree_Links32_1404b6910(tree, next)->m_Right;
    if (child != -1)
    {
        int parent = RBTree_Links32_1404b6910(tree, next)->m_Parent;
        tree->m_pElements[child].m_Parent = parent;
    }
    Replace(tree, next, child);

    int color = RBTree_Links32_1404b6910(tree, next)->m_Tag;
    if (next != node)
    {
        int parent = RBTree_Links32_1404b6910(tree, node)->m_Parent;
        tree->m_pElements[next].m_Parent = parent;
        int right = RBTree_Links32_1404b6910(tree, node)->m_Right;
        tree->m_pElements[next].m_Right = right;
        int left = RBTree_Links32_1404b6910(tree, node)->m_Left;
        tree->m_pElements[next].m_Left = left;
        Replace(tree, node, next);
        if (RBTree_Links32_1404b6910(tree, next)->m_Left != -1)
            tree->m_pElements[RBTree_Links32_1404b6910(tree, next)->m_Left].m_Parent = next;
        if (RBTree_Links32_1404b6910(tree, next)->m_Right != -1)
            tree->m_pElements[RBTree_Links32_1404b6910(tree, next)->m_Right].m_Parent = next;
        int tag = RBTree_Links32_1404b6910(tree, node)->m_Tag;
        tree->m_pElements[next].m_Tag = tag;
    }
    if (child != -1 && color == 1)
        Tree_RemoveRebalance_1404B69A0(tree, child);
}
} // namespace src_m2

// --- Merged from zqui_treeview_init.cpp ---
namespace src_m3 {
// VGUI: constructs a vgui::TreeView control and registers its default handlers.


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

struct TreeView;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, TreeView*);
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
extern "C" ScrollBar* ScrollBar_Init_1404E39A0(void*, TreeView*, const char*, bool);
struct Child
{
    struct Table
    {
        void* (*Handle)(Child*);
        void* slots[37];
        void (*Visible)(Child*, bool);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* slots[2];
        void (*Pos)(Panels*, void*, int, int);
    }* methods;
};
extern "C" Child::Table g_ChildMethods_141391FD8;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void InitChild_1404C0570(Child*, TreeView*);
struct TreeView
{
    Methods* methods;
    byte pad[0x274];
    byte key;
    void* items;
    s64 capacity, grow;
    int head, tail, free, count, allocated, last;
    void* elements;
    ScrollBar* horizontal;
    ScrollBar* vertical;
    int rowHeight, spacing;
    void* root;
    void* images;
    void* compare;
    int font;
    void* selected;
    s64 selectedCapacity, selectedGrow;
    int selectedCount;
    Child* content;
    int editing;
    bool multi, focus;
};
extern "C" void Panel_Init_1404C1920(TreeView*, void*, const char*);
extern "C" Methods g_Methods_14138FFA0;
extern "C" const char* ClassName_140281DD0();
static bool g_MessagesRegistered_1696CCC0A;
static bool g_AnimationsRegistered_1696CCC0B;
static bool g_VariablesRegistered_1696CCC1B;
static bool g_Moved_1696CCC1C;
extern "C" void Moved_14050A648();
}

// @decomp va=0x140507610 symbol=TreeView_Init_140507610 status=cleaned name=TreeView::TreeView subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeView* TreeView_Init_140507610(TreeView* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14138FFA0;
    if (!g_MessagesRegistered_1696CCC0A)
    {
        g_MessagesRegistered_1696CCC0A = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeView");
        entry->className = ClassName_140281DD0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCC0B)
    {
        g_AnimationsRegistered_1696CCC0B = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeView");
        entry->className = ClassName_140281DD0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCC1B)
    {
        g_VariablesRegistered_1696CCC1B = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeView");
        entry->className = ClassName_140281DD0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Moved_1696CCC1C, "TreeView", "ScrollBarSliderMoved", Moved_14050A648, "position");
    self->items = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->last = -1;
    _ReadWriteBarrier();
    self->elements = self->items;
    auto allocator = g_MemAlloc_14D40B538;
    self->head = -1;
    self->tail = -1;
    self->free = -1;
    self->count = 0;
    self->allocated = 0;
    self->selected = nullptr;
    self->selectedCapacity = 0;
    self->selectedGrow = 0;
    self->selectedCount = 0;
    self->multi = false;
    self->focus = false;
    self->rowHeight = 20;
    self->spacing = 0;
    self->images = nullptr;
    self->root = nullptr;
    self->compare = nullptr;
    self->font = 0;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    Child* child = (Child*)allocator->Allocate(0x278);
    if (child)
    {
        InitChild_1404C0570(child, self);
        child->methods = &g_ChildMethods_141391FD8;
    }
    else
        child = nullptr;
    self->content = child;
    child->methods->Visible(child, true);
    child = self->content;
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->Pos(panels, child->methods->Handle(child), 0, 0);
    auto memory = Memory()->Allocate(0x2c8);
    auto horizontal = memory ? ScrollBar_Init_1404E39A0(memory, self, "HorizScrollBar", false) : nullptr;
    self->horizontal = horizontal;
    horizontal->methods->SetTarget(horizontal, self);
    self->horizontal->methods->Visible(self->horizontal, false);
    memory = Memory()->Allocate(0x2c8);
    auto vertical = memory ? ScrollBar_Init_1404E39A0(memory, self, "VertScrollBar", true) : nullptr;
    self->vertical = vertical;
    vertical->methods->Visible(vertical, false);
    self->vertical->methods->SetTarget(self->vertical, self);
    self->editing = -1;
    self->key = 0x48;
    return self;
}
} // namespace src_m3

// --- Merged from zqui_under_cursor.cpp ---
namespace src_m4 {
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
    u16 flags;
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

// @decomp va=0x14051cfa0 symbol=Input_UnderCursor_14051CFA0 status=cleaned name=vgui::Input::GetPanelUnderCursor subsys=vgui_and_input
extern "C" Panel* Input_UnderCursor_14051CFA0(Input* self)
{
    Panel* target = nullptr;
    auto ctx = self->Current();
    int x = ctx->mouseX, y = ctx->mouseY;
    if (!ctx->root)
    {
        if (surface_14D410958->methods->CursorVisible(surface_14D410958)
            && surface_14D410958->methods->Contains(surface_14D410958, x, y))
        {
            for (int i = surface_14D410958->methods->Count(surface_14D410958) - 1; i >= 0; --i)
            {
                auto popup = surface_14D410958->methods->Popup(surface_14D410958, i);
                auto parent = popup;
                bool enabled = popup->methods->IsMouseInputEnabled(popup);
                bool visible = !surface_14D410958->methods->Minimized(surface_14D410958, popup);
                while (visible && parent && parent->methods->GetParent(parent))
                {
                    visible = parent->methods->Visible(parent);
                    parent = parent->methods->GetParent(parent);
                }
                if (enabled && visible)
                {
                    target = Hit(popup, x, y);
                    if (target)
                        break;
                }
            }
            if (!target)
                target = Hit(surface_14D410958->methods->Embedded(surface_14D410958), x, y);
        }
    }
    else
        target = Hit(ctx->root, x, y);
    auto modal = target ? self->Current()->modal : nullptr;
    bool valid = !modal || target->methods->HasParent(target, modal);
    return valid ? target : nullptr;
}
} // namespace src_m4

// --- Merged from zqui_variable_find.cpp ---
namespace src_m5 {
namespace
{
struct VariableMap
{
    void* data;
    s64 capacity, grow;
    int count;
    int unused;
    bool processed;
    VariableMap* base;
    struct Vector { void* data; s64 capacity, grow; int count; } entries[2];
    const char* (*className)();
};
struct Pool
{
    unsigned size;
    int block, growth, count, peak;
    u16 alignment, blobs;
    u64 reserved;
    VariableMap* head;
};
struct Pair { const char* name; VariableMap* map; };
struct Node { int left, right, parent, color; Pair value; };
struct Registry
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    s64 capacity, grow;
    int root, count;
    byte spare[16];
    Pool pool;
};
extern "C" VariableMap* Lookup_1404D4400(Registry*, const char*);
extern "C" void Expand_1404795B0(Pool*);
extern "C" const char* Duplicate_1401B3310(const char*);
extern "C" Node* Get_1404D5400(Registry*, int);
extern "C" int Allocate_1402262F0(Registry*);
extern "C" void Balance_1404D58D0(Registry*, int);

static FORCEINLINE const int& Max(const int& x, const int& y)
{
    return x <= y ? y : x;
}
static FORCEINLINE VariableMap* Allocate(Pool* pool)
{
    if (pool->size < sizeof(VariableMap))
        return nullptr;
    if (!pool->head)
    {
        if (!pool->growth && pool->blobs > 0)
            return nullptr;
        Expand_1404795B0(pool);
        if (!pool->head)
            return nullptr;
    }
    auto entry = pool->head;
    ++pool->count;
    int peak = pool->peak;
    pool->peak = Max(peak, pool->count);
    pool->head = static_cast<VariableMap*>(entry->data);
    return entry;
}

static FORCEINLINE int Compare(const char* text, const char* prefix, size_t count)
{
    do
    {
        int a = *text;
        text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)text + 1)));
        int b = *prefix++;
        --count;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z')
                a -= 32;
            if (b >= 'a' && b <= 'z')
                b -= 32;
            if (a != b)
                return a < b ? -1 : 1;
        }
        if (!a)
            break;
    } while (count);
    return 0;
}
}

// @decomp va=0x1404D4540 symbol=VariableMap_Find_1404D4540 status=cleaned name=vgui::VariableMaps::FindOrCreate subsys=vgui_and_input
extern "C" VariableMap* VariableMap_Find_1404D4540(Registry* store, const char* name)
{
    auto result = Lookup_1404D4400(store, name);
    if (result)
        return result;
    result = Allocate(&store->pool);
    result->data = nullptr;

    result->capacity = 0;
    result->grow = 0;
    result->count = 0;
    result->entries[0].data = nullptr;
    result->entries[0].capacity = 0;
    result->entries[0].grow = 0;
    result->entries[0].count = 0;
    result->entries[1].data = nullptr;
    result->entries[1].capacity = 0;
    result->entries[1].grow = 0;
    result->entries[1].count = 0;
    result->base = nullptr;
    result->className = nullptr;
    result->processed = false;
    if (!Compare(name, "vgui::", 6))
        name += 6;

    Pair pair = {Duplicate_1401B3310(name), result};
    int parent = -1;
    bool left = false;
    int index = store->root;
    while (index != -1)
    {
        parent = index;
        bool before = store->less(pair, store->nodes[index].value);
        auto node = Get_1404D5400(store, index);
        if (before)
        {
            index = node->left;
            left = true;
        }
        else
        {
            index = node->right;
            left = false;
        }
    }
    int id = Allocate_1402262F0(store);
    auto& node = store->nodes[id];
    node.parent = parent;
    node.left = node.right = -1;
    node.color = 0;
    if (parent != -1)
    {
        Node& branch = store->nodes[parent];
        if (left)
            branch.left = id;
        else
            branch.right = id;
    }
    else
        store->root = id;
    Balance_1404D58D0(store, id);
    ++store->count;
    Pair& dst = store->nodes[id].value;
    dst.name = pair.name;
    dst.map = pair.map;
    return result;
}
} // namespace src_m5

// --- Merged from zqui_vector.cpp ---
namespace src_m6 {
namespace
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

// Internal alias model matches whole-program optimization of g_pMemAlloc.
static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize, s64 InitCount>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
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
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        EnsureCapacity(m_nAllocationCount + num);
    }
};

template <size_t ElemSize, s64 InitCount>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, InitCount> m_Memory; // +0x00
    s32                                  m_Size;   // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void AddToTailVoid()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
    }

    FORCEINLINE s32 AddToTailRetIdx()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        return elem;
    }

    FORCEINLINE s32 AddToTailU16(const u16* src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        ((u16*)m_Memory.m_pMemory)[elem] = *src;
        return elem;
    }
};
}
extern "C" {
// @decomp va=0x140481800 symbol=UtlVec16_AddToTail_140481800 status=cleaned name=CUtlVector<Elem16>::AddToTail subsys=vgui_and_input
void UtlVec16_AddToTail_140481800(CUtlVectorSized<16, 2>* self) { self->AddToTailVoid(); }
} // extern "C"
} // namespace src_m6

// --- Merged from zqui_vgui_cleanup.cpp ---
namespace src_m7 {
// Destroys CVGui by deleting its critical section and purging callback, entry, and map storage.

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

template<class T>
struct LinkedList
{
    struct Node
    {
        T value;
        u16 prev, next;
    };

    BufferCleanup::Buffer storage;
    u16 head, tail, firstFree, count, allocated, last;
    Node* elements;

    FORCEINLINE Node& operator[](u16 i)
    {
        return static_cast<Node*>(storage.data)[i];
    }

    FORCEINLINE void Destroy()
    {
        if (last != 0xffff)
        {
            for (u16 i = head; i != 0xffff;)
            {
                auto& node = (*this)[i];
                u16 next = (*this)[i].next;
                (*this)[i].prev = i;
                node.next = next == 0xffff ? firstFree : next;
                i = next;
            }
            if (head != 0xffff)
                firstFree = head;
            head = tail = 0xffff;
            count = 0;
        }
        BufferCleanup::Purge(storage);
    }
};

struct CVGui
{
    byte* table;
    byte state[0x60];
    List handles;
    LinkedList<int> slots;
    byte pad[8];
    LinkedList<void*> maps[2];
    List callbacks;
    void* context;
    LinkedList<void*> entries;
    void* next;
    void* lock;
};
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void DeleteLock_14117FCF0(void*, int);
extern "C" void ClearMap_14052D760(LinkedList<void*>*);
extern "C" void ClearState_140527AE0(void*);
extern "C" byte Methods_141398CF8[], BaseMethods_141324A78[];
}

// @decomp va=0x140527c00 symbol=CVGui_Destroy_140527C00 status=cleaned name=CVGui_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_Destroy_140527C00(CVGui* self)
{
    self->table = Methods_141398CF8;
    auto lock = self->lock;
    if (lock)
    {
        DeleteCriticalSection(lock);
        DeleteLock_14117FCF0(lock, 40);
        self->lock = nullptr;
    }
    self->entries.Destroy();
    self->callbacks.Destroy();
    ClearMap_14052D760(&self->maps[1]);
    BufferCleanup::Purge(self->maps[1].storage);
    ClearMap_14052D760(&self->maps[0]);
    BufferCleanup::Purge(self->maps[0].storage);
    self->slots.Destroy();
    self->handles.Destroy();
    ClearState_140527AE0(self->state);
    self->table = BaseMethods_141324A78;
}
} // namespace src_m7

// --- Merged from zqui_view_cleanup.cpp ---
namespace src_m8 {
// Destroys a VGUI ListViewPanel by marking item panels for deletion and releasing list/image buffers.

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
struct ListViewPanel
{
    void** methods;
    byte pad[0x278];
    Panel* bar;
    Items items;
    List sorted;
    byte extra[0x18];
    List selected;
    byte colors[9];
    bool ownsImages;
    void* images;
};
extern "C" void* Methods_14137DAE0[];
extern "C" void DestroyImages_1404AFBB0(void*);
extern "C" void ClearItems_1404BA520(Items*);
extern "C" void Panel_Destroy_1404C3050(ListViewPanel*);
}

// @decomp va=0x1404b81a0 symbol=ListViewPanel_Destroy_1404B81A0 status=cleaned name=ListViewPanel_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListViewPanel_Destroy_1404B81A0(ListViewPanel* self)
{
    self->methods = Methods_14137DAE0;
    for (int i = self->items.head; i != -1; i = self->items[i].next)
    {
        auto panel = self->items[i].panel;
        panel->methods->MarkForDeletion(panel);
    }
    auto& items = self->items;
    items.RemoveAll();
    self->sorted.count = 0;
    self->selected.count = 0;
    _ReadWriteBarrier();
    if (self->bar)
        self->bar->methods->Destroy(self->bar, 1);
    if (self->ownsImages)
    {
        if (self->images)
            DestroyImages_1404AFBB0(self->images);
        self->images = nullptr;
    }
    self->selected.Destroy();
    self->sorted.Destroy();
    ClearItems_1404BA520(&items);
    BufferCleanup::Purge(items.storage);
    Panel_Destroy_1404C3050(self);
}
} // namespace src_m8
