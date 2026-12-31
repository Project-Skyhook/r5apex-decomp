// Source Engine materialsystem: Registers a shader/texture entry pair into the global RB-tree.

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct Entry
{
    const char* normalized;
    const char* name;
};

struct TreeNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
    Entry elem;
};

static_assert(sizeof(TreeNode) == 0x18, "RB-tree node layout");

struct RBTree
{
    bool (*lessFunc)(const Entry&, const Entry&);
    TreeNode* elements;
    u64 pad10[2];
    u16 root;
    u16 numElements;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" RBTree g_Tree_141986B90;
extern "C" const char* NormalizeName_1403D5380(void* ctx, char* out);
extern "C" void OnDuplicate_1403E6090(void* ctx);
extern "C" TreeNode* GetNode_1403E7B80(RBTree* tree, u16 idx);
extern "C" u16 NewNode_1401B5280(RBTree* tree);
extern "C" void InsertRebalance_1403E8780(RBTree* tree, u16 idx);
extern "C" void* memcpy_14119E100(void* dst, const void* src, size_t n);

static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* a = g_Allocator_14D40B538;
    if (!a)
    {
        a = CreateAllocator_140462930();
        g_Allocator_14D40B538 = a;
    }
    return a;
}
}

// @decomp va=0x1403e5dc0 symbol=Func_1403E5DC0 status=cleaned name=sub_1403e5dc0 subsys=rendering
extern "C" DECOMP_NOINLINE void Func_1403E5DC0(void* ctx, const char* name)
{
    if (!ctx || !name)
        return;

    char buf[260];
    Entry elem;
    const char* normalized = NormalizeName_1403D5380(ctx, buf);
    if (normalized)
    {
        elem.normalized = normalized;
        u16 i = g_Tree_141986B90.root;
        while (i != 0xffff)
        {
            if (g_Tree_141986B90.lessFunc(elem, g_Tree_141986B90.elements[i].elem))
                i = GetNode_1403E7B80(&g_Tree_141986B90, i)->left;
            else if (g_Tree_141986B90.lessFunc(g_Tree_141986B90.elements[i].elem, elem))
                i = GetNode_1403E7B80(&g_Tree_141986B90, i)->right;
            else
                break;
        }
        if (i != 0xffff)
            OnDuplicate_1403E6090(ctx);
    }

    size_t nameLen = strlen(name) + 1;
    Allocator* alloc = GetAllocator();
    char* nameCopy = static_cast<char*>(alloc->methods->Allocate(alloc, nameLen));
    memcpy_14119E100(nameCopy, name, nameLen);

    size_t bufLen = strlen(buf) + 1;
    alloc = GetAllocator();
    char* bufCopy = static_cast<char*>(alloc->methods->Allocate(alloc, bufLen));
    if (bufCopy)
        strcpy(bufCopy, buf);

    elem.normalized = bufCopy;
    elem.name = nameCopy;

    u16 current = g_Tree_141986B90.root;
    u16 parent = 0xffff;
    bool leftchild = false;
    while (current != 0xffff)
    {
        parent = current;
        if (g_Tree_141986B90.lessFunc(elem, g_Tree_141986B90.elements[current].elem))
        {
            current = GetNode_1403E7B80(&g_Tree_141986B90, current)->left;
            leftchild = true;
        }
        else
        {
            current = GetNode_1403E7B80(&g_Tree_141986B90, current)->right;
            leftchild = false;
        }
    }

    u16 newNode = NewNode_1401B5280(&g_Tree_141986B90);
    TreeNode& node = g_Tree_141986B90.elements[newNode];
    node.parent = parent;
    node.left = 0xffff;
    node.right = 0xffff;
    node.tag = 0;

    if (parent != 0xffff)
    {
        if (leftchild)
            g_Tree_141986B90.elements[parent].left = newNode;
        else
            g_Tree_141986B90.elements[parent].right = newNode;
    }
    else
    {
        g_Tree_141986B90.root = newNode;
    }

    InsertRebalance_1403E8780(&g_Tree_141986B90, newNode);
    ++g_Tree_141986B90.numElements;
    TreeNode& inserted = g_Tree_141986B90.elements[newNode];
    inserted.elem.normalized = elem.normalized;
    inserted.elem.name = elem.name;
}
