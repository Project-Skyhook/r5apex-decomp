// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
// @decomp-ltcg
// Source Engine: RBTree20_Insert using LTCG IPRA stubs for tree helper methods accessing g_Tree_269b80 directly.
#include "tier0/platform.h"

struct RBNode20
{
    s32 left;           // +0x00
    s32 right;          // +0x04
    s32 parent;         // +0x08
    s32 tag;            // +0x0c
    const char* key;    // +0x10
    u64 val;            // +0x18
};

struct RBTree20
{
    RBNode20* mem;      // +0x00
    s32 allocCount;     // +0x08
    u8 pad0c[0x04];
    bool (__fastcall* less)(const void* a, const void* b); // +0x10
    s32 root;           // +0x18
    s32 numElements;    // +0x1c
    s32 firstFree;      // +0x20
    s32 lastAlloc;      // +0x24
};

struct RBNodePair
{
    const char* key;
    u64 val;
};

extern RBTree20 g_Tree_269b80; // 0x14173cb98

extern "C" {
    const char* sub_1401b3310(const void* src); // 0x1401b3310
    void* MemAlloc_Init();                      // 0x140462930
}

// LTCG IPRA stubs: real helpers read g_Tree_269b80 directly so callers omit loading rcx.
static DECOMP_NOINLINE RBNode20* RBTree20_Links_Stub(RBTree20* self, s32 idx)
{
    (void)self;
    return &g_Tree_269b80.mem[idx];
}
extern "C" __declspec(dllexport) RBNode20* _ltcg_keep_rbtree20_links(RBTree20* self, s32 idx)
{
    return RBTree20_Links_Stub(self, idx);
}

static DECOMP_NOINLINE s32 RBTree20_NewNode_Stub(RBTree20* self)
{
    (void)self;
    s32 idx = g_Tree_269b80.firstFree;
    if (idx != -1)
    {
        g_Tree_269b80.firstFree = g_Tree_269b80.mem[idx].right;
        return idx;
    }
    if ((u32)g_Tree_269b80.lastAlloc >= (u32)g_Tree_269b80.allocCount)
    {
        void* p = MemAlloc_Init();
        g_Tree_269b80.mem = (RBNode20*)p;
    }
    return ++g_Tree_269b80.lastAlloc;
}
extern "C" __declspec(dllexport) s32 _ltcg_keep_rbtree20_newnode(RBTree20* self)
{
    return RBTree20_NewNode_Stub(self);
}

static DECOMP_NOINLINE void RBTree20_Balance_Stub(RBTree20* self, s32 idx)
{
    (void)self;
    RBNode20* mem = g_Tree_269b80.mem;
    while (idx != g_Tree_269b80.root && mem[mem[idx].parent].tag == 0)
    {
        s32 p = mem[idx].parent;
        s32 g = mem[p].parent;
        if (p == mem[g].left)
        {
            s32 y = mem[g].right;
            if (y != -1 && mem[y].tag == 0)
            {
                mem[p].tag = 1;
                mem[y].tag = 1;
                mem[g].tag = 0;
                idx = g;
            }
            else
            {
                mem[p].tag = 1;
                mem[g].tag = 0;
                idx = g;
            }
        }
        else
        {
            idx = g;
        }
    }
    mem[g_Tree_269b80.root].tag = 1;
}
extern "C" __declspec(dllexport) void _ltcg_keep_rbtree20_balance(RBTree20* self, s32 idx)
{
    RBTree20_Balance_Stub(self, idx);
}

// @decomp va=0x140269b80 symbol=RBTree20_Insert status=cleaned name=sub_140269b80 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 RBTree20_Insert(void* unused, const void* keySrc, const u64* val)
{
    (void)unused;
    RBNodePair item;
    item.key = sub_1401b3310(keySrc);
    item.val = *val;
    s32 cur = g_Tree_269b80.root;
    s32 parent = -1;
    bool leftChild = false;
    while (cur != -1)
    {
        parent = cur;
        if (g_Tree_269b80.less(&item, &g_Tree_269b80.mem[cur].key))
        {
            leftChild = true;
            cur = RBTree20_Links_Stub(&g_Tree_269b80, cur)->left;
        }
        else
        {
            leftChild = false;
            cur = RBTree20_Links_Stub(&g_Tree_269b80, cur)->right;
        }
    }
    s32 idx = RBTree20_NewNode_Stub(&g_Tree_269b80);
    RBNode20* node = &g_Tree_269b80.mem[idx];
    node->parent = parent;
    node->left = -1;
    node->right = -1;
    node->tag = 0;
    if (parent != -1)
    {
        if (leftChild)
            g_Tree_269b80.mem[parent].left = idx;
        else
            g_Tree_269b80.mem[parent].right = idx;
    }
    else
    {
        g_Tree_269b80.root = idx;
    }
    RBTree20_Balance_Stub(&g_Tree_269b80, idx);
    ++g_Tree_269b80.numElements;
    RBNode20* mem = g_Tree_269b80.mem;
    mem[idx].key = item.key;
    mem[idx].val = item.val;
    return idx;
}
