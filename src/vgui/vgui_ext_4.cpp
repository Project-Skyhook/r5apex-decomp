// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include "tier1/utl_tree_ops.h"
#include "tier1/utl_buffer_purge.h"
#include <stdarg.h>

// --- Merged from ui2_section_column_search.cpp ---
namespace src_u0 {
// Source Engine vgui: vgui::SectionedListPanel::FindSectionColumn implementation.

namespace
{
struct Column
{
    char name[172];
};

struct Section
{
    int id;
    void* header;
    Column* columns;
    byte storage[16];
    int columnCount;
    byte attributes[12];
};

struct SectionList
{
    byte panel[0x298];
    Section* sections;
    byte storage[16];
    int sectionCount;
};

__forceinline int FindSection(const SectionList* list, int id)
{
    for (int i = 0; i < list->sectionCount; ++i)
        if (list->sections[i].id == id)
            return i;
    return -1;
}
}

// @decomp va=0x1404ea700 symbol=FindSectionColumn_1404EA700 status=cleaned name=vgui::SectionedListPanel::FindSectionColumn subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FindSectionColumn_1404EA700(const SectionList* list, int id, const char* name)
{
    const int section = FindSection(list, id);
    if (section < 0)
        return 0;

    const Section& entry = list->sections[section];
    for (int i = 0; i < entry.columnCount; ++i)
        if (strcmp(entry.columns[i].name, name) == 0)
            return i;
    return -1;
}
} // namespace src_u0

// --- Merged from ui2_slider_scheme_large.cpp ---
namespace src_u1 {
// Source Engine vgui: vgui::ScrollBarSlider::ApplySchemeSettings implementation.

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* (*Border)(Scheme*, const char*);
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
struct Slider
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(Slider*);
        bool (*IsProportional)(Slider*);
        void* slots28[38];
        void (*SetBgColor)(Slider*, Color);
        void (*SetFgColor)(Slider*, Color);
        void* slots68[24];
        Color* (*GetColorOrDefault)(Slider*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Slider*, Color*, const char*, Scheme*);
    }* methods;
    byte reserved[0xe4 - 8];
    Color bg;
    byte pad[0x2ac - 0xe8];
    int inset;
    void* borders[3];
    Color focus, drag;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[15];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};
extern "C" void ApplyPanelScheme_1404C98C0(Slider*, Scheme*);
extern "C" s64 ParseInteger_14047C560(const char*);
extern "C" SchemeManager* g_Schemes_14D40B3A8;
extern "C" const char* g_BorderNames_141314F60[3];
}

// @decomp va=0x1404e5890 symbol=ScrollBarSlider_ApplyScheme_1404E5890 status=cleaned name=vgui::ScrollBarSlider::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_ApplyScheme_1404E5890(Slider* self, Scheme* scheme)
{
    ApplyPanelScheme_1404C98C0(self, scheme);
    Color color;
    self->methods->SetFgColor(self, *self->methods->GetColor(self, &color, "ScrollBarSlider.FgColor", scheme));
    self->methods->SetBgColor(self, *self->methods->GetColor(self, &color, "ScrollBarSlider.BgColor", scheme));
    self->focus = *self->methods->GetColorOrDefault(self, &color, "ScrollBarSlider.NobFocusColor", self->bg, scheme);
    self->drag = *self->methods->GetColorOrDefault(self, &color, "ScrollBarSlider.NobDragColor", self->bg, scheme);

    void* fallback = scheme->methods->Border(scheme, "ButtonBorder");
    if (void* border = scheme->methods->Border(scheme, "ScrollBarSliderBorder"))
        fallback = border;
    for (int i = 0; i < 3; ++i)
    {
        void* border = scheme->methods->Border(scheme, g_BorderNames_141314F60[i]);
        self->borders[i] = border ? border : fallback;
    }

    const char* value = scheme->methods->GetResourceString(scheme, "ScrollBarSlider.Inset");
    if (value)
    {
        int inset = int(ParseInteger_14047C560(value));
        if (self->methods->IsProportional(self))
        {
            SchemeManager* manager = g_Schemes_14D40B3A8;
            inset = manager->methods->Scale(manager, self->methods->GetScheme(self), inset);
        }
        self->inset = inset > 0 ? inset : 0;
    }
}
} // namespace src_u1

// --- Merged from ui2_surface_walk_large.cpp ---
namespace src_u2 {
// Source Engine vgui: RecursiveLayout and RecursiveThink helpers.

namespace
{
struct Client
{
    struct Methods
    {
        void* slots[2];
        void (*Think)(Client*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* slots[36];
        void (*Layout)(Panel*);
        void* slot37;
        bool (*Visible)(Panel*);
        void* pad[3];
        int (*Count)(Panel*);
        Panel* (*Child)(Panel*, int);
    }* methods;
    byte reserved[56];
    Client* client;
};
}

// @decomp va=0x140517eb0 symbol=RecursiveLayout_140517EB0 status=cleaned name=RecursiveLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RecursiveLayout_140517EB0(void* surface, Panel* panel)
{
    panel->methods->Layout(panel);
    for (int i = 0; i < panel->methods->Count(panel); ++i)
    {
        Panel* child = panel->methods->Child(panel, i);
        if (child->methods->Visible(child))
            RecursiveLayout_140517EB0(surface, child);
    }
}

// @decomp va=0x140517f50 symbol=RecursiveThink_140517F50 status=cleaned name=RecursiveThink subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RecursiveThink_140517F50(void* surface, Panel* panel)
{
    panel->client->methods->Think(panel->client);
    for (int i = 0; i < panel->methods->Count(panel); ++i)
    {
        Panel* child = panel->methods->Child(panel, i);
        if (child->methods->Visible(child))
            RecursiveThink_140517F50(surface, child);
    }
}
} // namespace src_u2

// --- Merged from ui2_tree_insert.cpp ---
namespace src_u3 {
// Source Engine vgui: InsertTreeEntry implementation.


namespace
{
struct Entry { const char* key; void* value; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    long long grow;
    u16 root, count, free, last;
};
extern "C" Node* RBTree_Links_14052f460(Tree*, u16);
extern "C" u16 Allocate_1401B5280(Tree*);
extern "C" char* CopyString_1401B3310(const char*);
extern "C" void Tree_InsertRebalanceShort_140530070(Tree*, u16);
}

// @decomp va=0x14052cdd0 symbol=InsertTreeEntry_14052CDD0 status=cleaned name=InsertTreeEntry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 InsertTreeEntry_14052CDD0(Tree* tree, const char* key, void* const* value)
{
    constexpr u16 invalid = 0xffff;
    Entry entry = {CopyString_1401B3310(key), *value};
    u16 parent = invalid;
    bool left = false;
    u16 i = tree->root;
    while (i != invalid)
    {
        parent = i;
        const bool less = tree->less(&entry, &tree->nodes[i].entry);
        Node* links = RBTree_Links_14052f460(tree, i);
        if (less)
        {
            i = links->left;
            left = true;
        }
        else
        {
            i = links->right;
            left = false;
        }
    }
    i = Allocate_1401B5280(tree);
    Node& node = tree->nodes[i];
    node.parent = parent;
    node.left = node.right = invalid;
    node.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree->nodes[parent].left = i;
        else
            tree->nodes[parent].right = i;
    }
    else
        tree->root = i;
    Tree_InsertRebalanceShort_140530070(tree, i);
    ++tree->count;
    Entry& target = tree->nodes[i].entry;
    target.key = entry.key;
    target.value = entry.value;
    return i;
}
} // namespace src_u3

// --- Merged from ui2_tree_new_node.cpp ---
namespace src_u4 {
// Source Engine vgui: TreeNewNode implementation.

namespace VGuiTreeStorage
{
struct Allocator
{
    virtual void Unknown0() = 0;
    virtual void* Alloc(u64) = 0;
    virtual void Unknown2() = 0;
    virtual void* Realloc(void*, u64) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
struct Node { u64 value; u16 left, right, parent, tag; };

struct Tree
{
    Node* nodes;
    s64 count, grow;
    u32 reserved;
    u16 freeHead, root, used, last;
    Node* base;
    struct Iterator
    {
        u16 value;
        FORCEINLINE Iterator(u16 i) : value(i) {}
        FORCEINLINE operator u16() const { return value; }
    };
    FORCEINLINE bool Valid(u16 i) const { return i < u16(count); }
    FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
    FORCEINLINE Iterator After(u16 i) const { return Valid(i + 1) ? Iterator(i + 1) : Iterator(-1); }
    FORCEINLINE Iterator Next() const
    {
        return Valid(last) ? After(last) : First();
    }
    FORCEINLINE void Grow()
    {
        if (grow < 0) return;
        s64 size = count, wanted = count + 1;
        if (grow)
            size = (1 + (wanted - 1) / grow) * grow;
        else
        {
            if (!size) size = 2;
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        count = size;
        if (nodes)
            nodes = static_cast<Node*>(MemAlloc()->Realloc(nodes, count * sizeof(Node)));
        else
        {
            auto bytes = count * sizeof(Node);
            nodes = static_cast<Node*>(MemAlloc()->Alloc(bytes));
        }
    }
};
}
using namespace VGuiTreeStorage;

extern "C" int g_GrowFailures_1696CCCB4;
extern "C" int g_IndexFailures_1696CCCA4;

// @decomp va=0x14052f250 symbol=TreeNewNode_14052F250 status=cleaned name=TreeNewNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 TreeNewNode_14052F250(Tree* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696CCCB4 < 10) ++g_GrowFailures_1696CCCB4;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696CCCA4 < 10) ++g_IndexFailures_1696CCCA4;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}
} // namespace src_u4

// --- Merged from ui2_tree_node_140537eb0.cpp ---
namespace src_u5 {
// Source Engine vgui: NewTreeNode implementation.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    int value[7];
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

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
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
extern "C" Allocator* GetAllocator_140462930();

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
        if (!(Index)capacity && requested <= 0xffff)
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

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = list.capacity;
        if (!allocator)
        {
            allocator = GetAllocator_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140537eb0 symbol=NewTreeNode_140537EB0 status=cleaned name=NewTreeNode subsys=vgui_and_input
extern "C" Index NewTreeNode_140537EB0(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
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
} // namespace src_u5

// --- Merged from ui2_tree_node_140538140.cpp ---
namespace src_u6 {
// Source Engine vgui: NewTreeNode implementation.

namespace
{
using Index = unsigned short;

struct Node
{
    Index left, right, parent, tag;
    unsigned long long reserved[2];
    unsigned long long data;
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

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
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
extern "C" Allocator* GetAllocator_140462930();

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
        if (!(Index)capacity && requested <= 0xffff)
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

    Node* memory = list.memory;
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (memory)
    {
        if (!allocator)
        {
            allocator = GetAllocator_140462930();
            memory = list.memory;
            capacity = list.capacity;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, capacity * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140538140 symbol=NewTreeNode_140538140 status=cleaned name=NewTreeNode subsys=vgui_and_input
extern "C" __declspec(noinline) Index NewTreeNode_140538140(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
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
    _ReadWriteBarrier();
    tree->memory[index].data = 0;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_u6

// --- Merged from ui2_tree_search.cpp ---
namespace src_u7 {
// Source Engine vgui: FindTreeItem implementation.

namespace VGuiTreeSearch
{
    struct Node
    {
        u16 left, right, parent, color;
        int item;
        u32 pad[2];
    };
    struct Tree
    {
        bool (*less)(const int&, const int&);
        Node* nodes;
        u8 capacity;
        u8 pad[15];
        u16 root;
    };
    extern "C" Node* RBTree_Links_14052e2c0(Tree*, u16);
}

// @decomp va=0x14052d0c0 symbol=FindTreeItem_14052D0C0 status=cleaned name=FindTreeItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 FindTreeItem_14052D0C0(VGuiTreeSearch::Tree* self, const int& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = VGuiTreeSearch::RBTree_Links_14052e2c0(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = VGuiTreeSearch::RBTree_Links_14052e2c0(self, i)->right;
        else
            break;
    }
    return i;
}
} // namespace src_u7

// --- Merged from ui2_tree_string_pair.cpp ---
namespace src_u8 {
// Source Engine vgui: InsertTreeTextPair implementation.

namespace
{
struct Text
{
    const char* bytes;
    s64 capacity;
    s64 growth;
    s64 length;
};
struct Entry
{
    Text key;
    Text value;
};
struct Node
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 growth;
    u16 root;
    u16 count;
    u16 free;
    u16 last;
};

extern "C" const char g_EmptyText_141324120[];
extern "C" void SetText_14047FA30(Text*, const char*, size_t);

__forceinline void CopyText(Text& destination, const Text& source)
{
    destination.bytes = nullptr;
    destination.capacity = 0;
    destination.growth = 0;
    destination.length = 0;
    const char* text = !source.length ? g_EmptyText_141324120 : source.bytes;
    SetText_14047FA30(&destination, text, text ? strlen(text) + 1 : 0);
}

extern "C" Node* RBTree_Links_14052EC30(Tree*, u16);
extern "C" u16 NewTreeNode_14052EA30(Tree*);
extern "C" void RebalanceAfterInsert_14052FE20(Tree*, u16);
}

// @decomp va=0x14052d410 symbol=InsertTreeTextPair_14052D410 status=cleaned name=InsertTreeTextPair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 InsertTreeTextPair_14052D410(Tree* tree, const Entry* entry)
{
    constexpr u16 invalid = 0xffff;
    u16 parent = invalid;
    bool left = false;
    u16 i = tree->root;
    while (i != invalid)
    {
        parent = i;
        const bool less = tree->less(entry, &tree->nodes[i].entry);
        Node* links = RBTree_Links_14052EC30(tree, i);
        if (less)
        {
            i = links->left;
            left = true;
        }
        else
        {
            i = links->right;
            left = false;
        }
    }
    i = NewTreeNode_14052EA30(tree);
    Node& node = tree->nodes[i];
    node.parent = parent;
    node.left = node.right = invalid;
    node.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree->nodes[parent].left = i;
        else
            tree->nodes[parent].right = i;
    }
    else
        tree->root = i;
    RebalanceAfterInsert_14052FE20(tree, i);
    ++tree->count;

    Entry& target = tree->nodes[i].entry;
    CopyText(target.key, entry->key);
    CopyText(target.value, entry->value);
    return i;
}
} // namespace src_u8

// --- Merged from ui2_tree_unlink.cpp ---
namespace src_u9 {
// Source Engine vgui: UnlinkTreeNode implementation.

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 24>;
using Node = UtlTree::RBNode<int, 24>;
extern "C" Node* RBTree_Links32_14052e620(Tree*, int);
extern "C" void TreeRemoveRebalance_14052E6B0(Tree*, int);

static FORCEINLINE void Replace(Tree* tree, int node, int replacement)
{
    if (node != tree->m_Root)
    {
        if (RBTree_Links32_14052e620(tree, RBTree_Links32_14052e620(tree, node)->m_Parent)->m_Left == node)
            tree->m_pElements[RBTree_Links32_14052e620(tree, node)->m_Parent].m_Left = replacement;
        else
            tree->m_pElements[RBTree_Links32_14052e620(tree, node)->m_Parent].m_Right = replacement;
    }
    else
        tree->m_Root = replacement;
}
}

// @decomp va=0x14052dbd0 symbol=UnlinkTreeNode_14052DBD0 status=cleaned name=UnlinkTreeNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UnlinkTreeNode_14052DBD0(Tree* tree, int node)
{
    if (node == -1)
        return;
    int next;
    if (RBTree_Links32_14052e620(tree, node)->m_Left == -1 || RBTree_Links32_14052e620(tree, node)->m_Right == -1)
        next = node;
    else
    {
        next = RBTree_Links32_14052e620(tree, node)->m_Right;
        while (RBTree_Links32_14052e620(tree, next)->m_Left != -1)
            next = RBTree_Links32_14052e620(tree, next)->m_Left;
    }

    int child = RBTree_Links32_14052e620(tree, next)->m_Left != -1 ?
        RBTree_Links32_14052e620(tree, next)->m_Left : RBTree_Links32_14052e620(tree, next)->m_Right;
    if (child != -1)
    {
        int parent = RBTree_Links32_14052e620(tree, next)->m_Parent;
        tree->m_pElements[child].m_Parent = parent;
    }
    Replace(tree, next, child);

    int color = RBTree_Links32_14052e620(tree, next)->m_Tag;
    if (next != node)
    {
        int parent = RBTree_Links32_14052e620(tree, node)->m_Parent;
        tree->m_pElements[next].m_Parent = parent;
        int right = RBTree_Links32_14052e620(tree, node)->m_Right;
        tree->m_pElements[next].m_Right = right;
        int left = RBTree_Links32_14052e620(tree, node)->m_Left;
        tree->m_pElements[next].m_Left = left;
        Replace(tree, node, next);
        if (RBTree_Links32_14052e620(tree, next)->m_Left != -1)
            tree->m_pElements[RBTree_Links32_14052e620(tree, next)->m_Left].m_Parent = next;
        if (RBTree_Links32_14052e620(tree, next)->m_Right != -1)
        {
            const int rightChild = RBTree_Links32_14052e620(tree, next)->m_Right;
            tree->m_pElements[rightChild].m_Parent = next;
        }
        int tag = RBTree_Links32_14052e620(tree, node)->m_Tag;
        tree->m_pElements[next].m_Tag = tag;
    }
    if (child != -1 && color == 1)
        TreeRemoveRebalance_14052E6B0(tree, child);
}
} // namespace src_u9

// --- Merged from ui2_tree_view_list_destroy.cpp ---
namespace src_u10 {
// Source Engine vgui: DeleteTreeViewList implementation.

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

struct TreeViewList
{
    byte panel[0x288];
    Vector rows;
    byte rowLayout[8];
    Vector selection;
    byte state[8];
};
static_assert(sizeof(TreeViewList) == 0x2d8, "Tree view list size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x14050a920 symbol=DeleteTreeViewList_14050A920 status=cleaned name=DeleteTreeViewList subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeViewList* DeleteTreeViewList_14050A920(TreeViewList* list, unsigned flags)
{
    list->selection.Destroy();
    list->rows.Destroy();
    DestroyPanel_1404C3050(list);
    if (flags & 1)
        Delete_14117FCF0(list, sizeof(*list));
    return list;
}
} // namespace src_u10

// --- Merged from ui2_ui_slot_queries.cpp ---
namespace src_u11 {
// Source Engine vgui: vgui::SectionedListPanel::GetListItemSection, CVGuiTree::IsTreeNodeExpanded, and vgui::SectionedListPanel::SelectItemByIndex helpers.

namespace
{
template<class T>
struct Slots
{
    struct Entry
    {
        T* element;
        int previous;
        int next;
    }* entries;
    unsigned capacity;
    byte storage[0x20];
    int lastUsed;

    __forceinline bool Contains(int index) const
    {
        return static_cast<unsigned>(index) < capacity && index <= lastUsed &&
            (entries[index].previous != index || entries[index].next == index);
    }
};

struct Item
{
    byte data[0x32c];
    int section;
};

struct SectionedList
{
    byte panel[0x2b8];
    Slots<Item> slots;
};

struct Node
{
    byte panel[0x2b0];
    bool expanded;
};

struct Tree
{
    byte panel[0x280];
    Slots<Node> slots;
};
}

// @decomp va=0x1404eb4d0 symbol=GetListItemSection_1404EB4D0 status=cleaned name=vgui::SectionedListPanel::GetListItemSection subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetListItemSection_1404EB4D0(const SectionedList* list, int index)
{
    if (!list->slots.Contains(index))
        return -1;
    return list->slots.entries[index].element->section;
}

// @decomp va=0x140508ac0 symbol=IsTreeNodeExpanded_140508AC0 status=cleaned name=CVGuiTree::IsTreeNodeExpanded subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool IsTreeNodeExpanded_140508AC0(const Tree* tree, int index)
{
    if (!tree->slots.Contains(index))
        return false;
    return tree->slots.entries[index].element->expanded;
}

extern "C" void SelectItem_1404EB0A0(SectionedList*, Item*);

// @decomp va=0x1404eb440 symbol=SelectItemByIndex_1404EB440 status=cleaned name=vgui::SectionedListPanel::SelectItemByIndex subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SelectItemByIndex_1404EB440(SectionedList* list, int index)
{
    if (list->slots.Contains(index))
        SelectItem_1404EB0A0(list, list->slots.entries[index].element);
}
} // namespace src_u11

// --- Merged from ui2_ui_string_compare.cpp ---
namespace src_u12 {
// Source Engine vgui: CompareUiString implementation.

namespace
{
struct Text
{
    const char* buffer;
    byte storage[0x10];
    intp length;
};

extern const char g_EmptyText_141324120[];
}

// @decomp va=0x140522b90 symbol=CompareUiString_140522B90 status=cleaned name=CompareUiString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CompareUiString_140522B90(const Text* left, const Text* right)
{
    const char* text = !right->length ? g_EmptyText_141324120 : right->buffer;
    const char* leftText = left->length ? left->buffer : g_EmptyText_141324120;
    return strcmp(leftText, text) < 0;
}
} // namespace src_u12

// --- Merged from ui2_vector_append.cpp ---
namespace src_u13 {
// Source Engine vgui: AppendVectorValue implementation.

struct VectorAllocator
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" VectorAllocator* g_Allocator_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorMemory
{
    T*  m_pMemory;          // +0x00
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
        auto* allocator = g_Allocator_14D40B538;
        m_nAllocationCount = nNew;
        T* memory = m_pMemory;
        if (memory)
        {
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                nNew = m_nAllocationCount;
                memory = m_pMemory;
                g_Allocator_14D40B538 = allocator;
            }
            m_pMemory = static_cast<T*>(allocator->Realloc(memory, nNew * sizeof(T)));
        }
        else
        {
            const size_t bytes = nNew * sizeof(T);
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_Allocator_14D40B538 = allocator;
            }
            m_pMemory = static_cast<T*>(allocator->Alloc(bytes));
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorStorage
{
    VectorMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }
};

// @decomp va=0x1404d4880 symbol=AppendVectorValue_1404D4880 status=cleaned name=AppendVectorValue subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 AppendVectorValue_1404D4880(VectorStorage<u32, 8>* vector, const u32* value)
{
    return vector->AddToTail(*value);
}
} // namespace src_u13

// --- Merged from ui2_vector_cleanup.cpp ---
namespace src_u14 {
// Source Engine vgui: DestroyVectorPair and ClearGlyphBuffers helpers.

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

struct VectorPair
{
    void* owner;
    Vector first;
    Vector second;
};

struct GlyphBuffer
{
    Vector glyphs;
    byte reserved[0x10];
};

struct GlyphBuffers
{
    GlyphBuffer* entries;
    s64 capacity;
    s64 growSize;
    int count;
};
}

// @decomp va=0x140527ae0 symbol=DestroyVectorPair_140527AE0 status=cleaned name=DestroyVectorPair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyVectorPair_140527AE0(VectorPair* pair)
{
    pair->second.Destroy();
    pair->first.Destroy();
}

// @decomp va=0x140533600 symbol=ClearGlyphBuffers_140533600 status=cleaned name=ClearGlyphBuffers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearGlyphBuffers_140533600(GlyphBuffers* buffers)
{
    for (int index = buffers->count - 1; index >= 0; --index)
        buffers->entries[index].glyphs.Destroy();
    buffers->count = 0;
}
} // namespace src_u14

// --- Merged from ui2_vector_insert.cpp ---
namespace src_u15 {
// CUtlMemory / CUtlVector growth and insertion helpers.


#pragma pack(push, 4)
struct Record
{
    u16 index;
    u16 reserved;
    u64 first;
    u64 second;
};
#pragma pack(pop)

static_assert(sizeof(Record) == 20, "Record stride");
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

// @decomp va=0x14050b4d0 symbol=InsertRecords_14050B4D0 status=cleaned name=InsertRecords subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int InsertRecords_14050B4D0(RecordVector<20>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    for (int i = 0; i < n; ++i)
    {
        _ReadBarrier();
        Record& item = reinterpret_cast<Record*>(self->m_Memory.m_pMemory)[index + i];
        item.index = 0xffff;
        item.second = 0;
        item.first = 0;
    }
    return index;
}
} // namespace src_u15

// --- Merged from ui2_vgui_debug_print.cpp ---
namespace src_u16 {
// Source Engine vgui: CVGui::DPrintf implementation.

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

// @decomp va=0x140529990 symbol=VGuiDebugPrint_140529990 status=cleaned name=CVGui::DPrintf subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiDebugPrint_140529990(void*, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[2048];
    const char* message = format;
    va_list arguments = args;
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, arguments);
    va_end(args);
}
} // namespace src_u16
