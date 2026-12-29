#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}



static FORCEINLINE byte Lower(byte c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static FORCEINLINE const char* FindNoCase(const char* text, const char* search)
{
    if (!text || !search)
        return nullptr;
    for (; *text; ++text)
    {
        if (Lower(*text) != Lower(*search))
            continue;
        const char* match = text + 1;
        const char* test = search + 1;
        while (*test)
        {
            if (!*match)
                return nullptr;
            if (Lower(*match) != Lower(*test))
                break;
            ++match;
            ++test;
        }
        if (!*test)
            return text;
    }
    return nullptr;
}

using Entry = struct Image*;

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* RBTree_Links32_14052e620(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void UtlTree_InsertRebalance_14052FBE0(Tree*, int);
static FORCEINLINE int Insert(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = RBTree_Links32_14052e620(tree, index)->left;
            left = true;
        }
        else
        {
            index = RBTree_Links32_14052e620(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1401F88A0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = -1;
    node.tag = 0;
    if (parent != -1)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    UtlTree_InsertRebalance_14052FBE0(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}

struct Manager
{
    byte reserved[40];
    Tree images;
};
extern "C"
{
    __declspec(dllimport) void AcquireSRWLockExclusive(void*);
    __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
    extern void* g_Lock_1641E6280;
    extern size_t g_Prefix_1413233C8;
    extern const char* g_Search_14D410970;
    extern void* g_ImageVTable_141398948[];
    int Compare_1411BC620(const char*, const char*, size_t);
    int Format_14047CBE0(char*, size_t, const char*, ...);
    char* Find_14119E548(char*, const char*);
    int FindIndexNode_14052D2C0(Tree*, const Entry*);
    void Load_14052A150(Image*);
}
struct Image
{
    void** vtable;
    int texture;
    bool loaded, valid;
    char* name;
    int width, height;
    u32 color;
    bool filtered;
    int x, y;
    bool isPic;
    int scaleX, scaleY;

    static FORCEINLINE void* operator new(size_t size)
    {
        return Memory()->Allocate(size);
    }

    FORCEINLINE Image(const char* path, bool filter)
    {
        vtable = g_ImageVTable_141398948;
        static_cast<volatile Image*>(this)->color = 0;
        static_cast<volatile Image*>(this)->filtered = filter;
        size_t length = strlen(path);
        name = static_cast<char*>(Memory()->Allocate(length + 1));
        Format_14047CBE0(name, length + 1, "%s", path);
        isPic = false;
        if (FindNoCase(path, ".pic"))
            isPic = true;
        texture = -1;
        loaded = false;
        valid = true;
        volatile u32 white = 0xffffffffu;
        color = white;
        width = height = 0;
        x = y = 0;
        scaleX = scaleY = 0;
        Load_14052A150(this);
    }
};
static_assert(sizeof(Image) == 64, "");
}

// @decomp va=0x140523a00 symbol=GetImage_140523A00 status=cleaned name=CSchemeManager__GetImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Image* GetImage_140523A00(Manager* self, const char* name, bool filter)
{
    if (!name || !strlen(name))
        return nullptr;
    Image* key = nullptr;
    AcquireSRWLockExclusive(&g_Lock_1641E6280);
    if (!Compare_1411BC620("material/", name, g_Prefix_1413233C8) ||
        !Compare_1411BC620("material\\", name, g_Prefix_1413233C8))
        name += g_Prefix_1413233C8;
    char path[256];
    Format_14047CBE0(path, sizeof(path), "%s", name);
    if (auto* extension = Find_14119E548(path, "_gen.rpak"))
        *extension = 0;
    g_Search_14D410970 = path;
    Tree* tree = &self->images;
    int index = FindIndexNode_14052D2C0(tree, &key);
    Image* result;
    if (u32(index) < u32(tree->capacity) && index <= tree->last && RBTree_Links32_14052e620(tree, index)->left != index)
        result = self->images.nodes[index].entry;
    else
    {
        Image* image = new Image(path, filter);
        Insert(tree, &image);
        result = image;
    }
    ReleaseSRWLockExclusive(&g_Lock_1641E6280);
    return result;
}
