// @decomp-ltcg
// Source Engine: Strips .vmt, loads a material, and caches it in the precached RB-tree.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <malloc.h>
#include <string.h>

namespace
{
struct Material
{
    struct VTable
    {
        void* pad0[0x60 / 8];
        void (*IncrementRefCount)(Material*); // 0x60
        void* pad68[(0x298 - 0x68) / 8];
        void (*Precache)(Material*);          // 0x298
        void* pad2a0[2];
        bool (*IsErrorMaterial)(Material*);   // 0x2b0
    }* vtable;
};

struct MaterialSystem
{
    struct VTable
    {
        void* pad0[0x338 / 8];
        Material* (*FindMaterial)(MaterialSystem*, const char* name, const char* group, int flags, bool complain, const char* pComplainPrefix);
    }* vtable;
};

struct TreeNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
    Material* elem;
};

static_assert(sizeof(TreeNode) == 0x10, "RB-tree node layout");

struct RBTree
{
    bool (*lessFunc)(Material* const&, Material* const&);
    TreeNode* elements;
    u64 pad10[2];
    u16 root;
    u16 numElements;
};

extern "C" MaterialSystem* g_MatSys_14D40B378;
extern "C" RBTree g_Tree_141F10CA8;
extern "C" TreeNode* GetNode_1406B6CA0(RBTree* tree, u16 idx);
extern "C" u16 NewNode_1402242E0(RBTree* tree);
extern "C" void InsertRebalance_1406BA300(RBTree* tree, u16 idx);
extern "C" void* memcpy_14119E100(void* dst, const void* src, size_t n);
extern "C" char* strstr_14119E548(char* haystack, const char* needle);
}

static DECOMP_NOINLINE bool PrecacheMaterial_1405BDC20(Material* mat, const char* path)
{
    int len = static_cast<int>(strlen(path));
    size_t aligned = (static_cast<size_t>(len) + 16) & ~static_cast<size_t>(15);
    char* copy = static_cast<char*>(_alloca(aligned));
    memcpy_14119E100(copy, path, len + 1);
    char* ext = strstr_14119E548(copy, ".vmt");
    if (ext)
        *ext = '\0';

    mat = g_MatSys_14D40B378->vtable->FindMaterial(g_MatSys_14D40B378, copy, nullptr, 11, true, nullptr);
    if (!mat || mat->vtable->IsErrorMaterial(mat))
        return false;

    u16 i = g_Tree_141F10CA8.root;
    while (i != 0xffff)
    {
        if (g_Tree_141F10CA8.lessFunc(mat, g_Tree_141F10CA8.elements[i].elem))
            i = GetNode_1406B6CA0(&g_Tree_141F10CA8, i)->left;
        else if (g_Tree_141F10CA8.lessFunc(g_Tree_141F10CA8.elements[i].elem, mat))
            i = GetNode_1406B6CA0(&g_Tree_141F10CA8, i)->right;
        else
            break;
    }
    if (i != 0xffff)
        return true;

    PointerOps::ThroughCarry(mat)->vtable->IncrementRefCount(mat);
    PointerOps::ThroughCarry(mat)->vtable->Precache(mat);

    u16 current = g_Tree_141F10CA8.root;
    u16 parent = 0xffff;
    bool leftchild = false;
    while (current != 0xffff)
    {
        parent = current;
        if (g_Tree_141F10CA8.lessFunc(mat, g_Tree_141F10CA8.elements[current].elem))
        {
            current = GetNode_1406B6CA0(&g_Tree_141F10CA8, current)->left;
            leftchild = true;
        }
        else
        {
            current = GetNode_1406B6CA0(&g_Tree_141F10CA8, current)->right;
            leftchild = false;
        }
    }

    u16 newNode = NewNode_1402242E0(&g_Tree_141F10CA8);
    TreeNode& node = g_Tree_141F10CA8.elements[newNode];
    node.parent = parent;
    node.left = 0xffff;
    node.right = 0xffff;
    node.tag = 0;
    if (parent != 0xffff)
    {
        if (leftchild)
            g_Tree_141F10CA8.elements[parent].left = newNode;
        else
            g_Tree_141F10CA8.elements[parent].right = newNode;
    }
    else
    {
        g_Tree_141F10CA8.root = newNode;
    }
    InsertRebalance_1406BA300(&g_Tree_141F10CA8, newNode);
    ++g_Tree_141F10CA8.numElements;
    g_Tree_141F10CA8.elements[newNode].elem = mat;
    return true;
}

namespace
{
struct Renderer
{
    struct Methods
    {
        void* reserved[11];
        void (*BindSlot)(Renderer*, int, int);
    }* methods;
};

extern "C" Renderer g_MatSys_141741310;
extern "C" const char* g_PrecacheNames_141319EF0[18];
}

// @decomp va=0x140759710 symbol=Precache_AllImages_140759710 status=cleaned name=Precache_AllImages subsys=client_entities
extern "C" DECOMP_NOINLINE void Precache_AllImages_140759710()
{
    const char* const* p = g_PrecacheNames_141319EF0;
    size_t n = 18;
    do
    {
        g_MatSys_141741310.methods->BindSlot(&g_MatSys_141741310, -1, 0);
        PrecacheMaterial_1405BDC20(nullptr, *p);
        ++p;
    } while (--n);
}
