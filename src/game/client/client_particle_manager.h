#pragma once

#include "tier0/memalloc.h"
#include "tier0/memalloc_init.h"

namespace ClientParticles
{
struct Manager;
struct Material;
struct Context
{
    struct Methods
    {
        void* first;
        void (*Release)(Context*);
        void* pad[17];
        void (*Bind)(Context*, Material*, Manager*);
    }* methods;
};
struct Material
{
    struct Methods
    {
        void* pad[11];
        Material* (*GetBase)(Material*);
        void (*AddRef)(Material*);
        void (*Release)(Material*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad[97];
        void (*Release)(MaterialSystem*);
        void* pad62[5];
        Material* (*Find)(MaterialSystem*, const char*, int, int, bool, void*);
        void* pad2[22];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
struct ScopedContext
{
    Context* ctx;
    FORCEINLINE explicit ScopedContext(MaterialSystem* system)
        : ctx(system->methods->GetContext(system)) {}
    FORCEINLINE ~ScopedContext() { ctx->methods->Release(ctx); }
    FORCEINLINE void Bind(Material* material, Manager* owner) const { ctx->methods->Bind(ctx, material, owner); }
};

struct MaterialEntry
{
    byte pad[0x10];
    Material** base;
    byte pad2[8];
    Material* material;
};
struct Node
{
    u16 left, right, parent, tag;
    const char* key;
    MaterialEntry* entry;
};
struct Tree
{
    void* less;
    Node* nodes;
    size_t capacity, grow;
    u16 root;
};
template<class T>
struct Storage
{
    T* data;
    size_t capacity;
    intptr_t grow;

    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                if (!g_pMemAlloc_14D40B538)
                    g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
                g_pMemAlloc_14D40B538->FreeImpl(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Particle
{
    struct Methods
    {
        void* pad[5];
        void (*NotifyDestroy)(Particle*);
    }* methods;
};
struct Binding
{
    byte reserved[0xa0];
    Particle* particle;
};
struct ListNode
{
    Binding* binding;
    u16 prev, next;
};
struct BindingList
{
    Storage<ListNode> storage;
    u16 head, tail, freeHead, allocated, count, last;
    ListNode* elements;
};
struct Block
{
    struct Methods
    {
        void (*Destroy)(Block*, unsigned);
    }* methods;
    byte pad[0x778];
    Block* next;
};
struct Manager
{
    byte pad[0x70];
    BindingList bindings;
    Block* blocks;
    byte reserved[16];
    Block* freeBlocks;
    byte reserved2[32];
    MaterialSystem* system;
    byte reserved3[64];
    Material*** materials;
    size_t capacity;
    intptr_t grow;
    int count;
    Tree tree;
};
static_assert(offsetof(Manager, system) == 0xe0, "Material system pointer");
static_assert(offsetof(Manager, tree) == 0x148, "Particle material tree");
extern "C" Node* Links_1407B6720(Tree*, u16);

static FORCEINLINE u16 First(Tree* tree)
{
    u16 cur = tree->root;
    while (Links_1407B6720(tree, cur)->left != 0xffff)
        cur = Links_1407B6720(tree, cur)->left;
    return cur;
}

static FORCEINLINE u16 Next(Tree* tree, u16 index)
{
    if (Links_1407B6720(tree, index)->right != 0xffff)
    {
        u16 cur = Links_1407B6720(tree, index)->right;
        while (Links_1407B6720(tree, cur)->left != 0xffff)
            cur = Links_1407B6720(tree, cur)->left;
        return cur;
    }
    u16 parent = Links_1407B6720(tree, index)->parent;
    while (Links_1407B6720(tree, Links_1407B6720(tree, index)->parent)->right == index)
    {
        index = parent;
        if (parent == 0xffff)
            break;
        parent = Links_1407B6720(tree, parent)->parent;
    }
    return parent;
}
}
