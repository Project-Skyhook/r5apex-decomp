// Source Engine engine: CMDLCache::ShutdownModelCache implementation.
#include "tier0/platform.h"

namespace
{
struct Links
{
    u16 left, right, parent, color;
};
struct Node
{
    Links links;
    void* value;
};
struct Tree
{
    void* compare;
    Node* nodes;
    size_t capacity, growSize;
    u16 root;
};
struct Cache
{
    void* methods;
    Tree tree;
    byte reserved[0x38];
    u8 flags;
};
struct CvarRegistry
{
    struct Methods
    {
        void* reserved[11];
        void (*unregister)(CvarRegistry*, int);
    }* methods;
};

constexpr u16 Invalid = 0xffff;
extern "C" Links* Links_1401EA0E0(Tree*, u16);
extern "C" void FreeModelEntry_1401E5C20(Cache*, u16);
extern "C" void TreeFreeValues_1401E99F0(Tree*);
extern "C" void PurgeTree_1401E9BB0(Tree*);
extern "C" void* g_ModelCacheLock_14172E0C8;
extern "C" int (*g_IsQueued_14C1DF2F8)();
extern "C" void (*g_Flush_14C1DF330)();
extern "C" CvarRegistry* g_Cvar_14D40B348;
extern "C" bool g_Registered_14D40BB0A;
extern "C" int g_DllId_14171C19C;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

static FORCEINLINE u16 Left(Tree& tree, u16 i) { return Links_1401EA0E0(&tree, i)->left; }
static FORCEINLINE u16 Right(Tree& tree, u16 i) { return Links_1401EA0E0(&tree, i)->right; }
static FORCEINLINE u16 Parent(Tree& tree, u16 i) { return Links_1401EA0E0(&tree, i)->parent; }

static FORCEINLINE u16 First(Tree& tree, u16 i)
{
    while (Left(tree, i) != Invalid)
        i = Left(tree, i);
    return i;
}

static FORCEINLINE u16 Next(Tree& tree, u16 i)
{
    if (Right(tree, i) != Invalid)
        return First(tree, Right(tree, i));
    u16 parent = Parent(tree, i);
    while (Right(tree, Parent(tree, i)) == i)
    {
        i = parent;
        if (i == Invalid)
            break;
        parent = Parent(tree, i);
    }
    return parent;
}
}

// @decomp va=0x1401e5910 symbol=ShutdownModelCache_1401E5910 status=cleaned name=CMDLCache::ShutdownModelCache subsys=engine_core
extern "C" DECOMP_NOINLINE void ShutdownModelCache_1401E5910(Cache* cache)
{
    if (!(cache->flags & 4))
        return;
    if (g_IsQueued_14C1DF2F8())
        g_Flush_14C1DF330();
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    for (u16 i = First(cache->tree, cache->tree.root); i != Invalid; i = Next(cache->tree, i))
        FreeModelEntry_1401E5C20(cache, i);
    TreeFreeValues_1401E99F0(&cache->tree);
    PurgeTree_1401E9BB0(&cache->tree);
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    if (g_Cvar_14D40B348 && g_Registered_14D40BB0A)
    {
        g_Cvar_14D40B348->methods->unregister(g_Cvar_14D40B348, g_DllId_14171C19C);
        g_DllId_14171C19C = -1;
        g_Registered_14D40BB0A = false;
    }
    cache->flags &= ~4;
}

