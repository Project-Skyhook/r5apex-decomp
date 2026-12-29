// Client entity RB-tree inserts, job dispatch, and Squirrel query bindings.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW6lScriptQueries
{

struct SQVal
{
    u32 type;
    u32 flags;
    union
    {
        s32 i;
        f32 f;
        u64 u;
        void* p;
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQShared
{
    u8 pad[0x4428];
    void* errCtx;
    u8 pad2[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad[0x58];
    SQVal* stackBase;
    SQShared* shared;
};

struct RBLinks { s32 left; s32 right; };

struct RBNode32
{
    s32 left;
    s32 right;
    s32 parent;
    s32 tag;
    u64 key;
    u64 val;
};

struct RBNode24
{
    s32 left;
    s32 right;
    s32 parent;
    s32 tag;
    u64 key;
    u32 val;
    u32 pad;
};

struct RBTree32
{
    bool (*less)(const void*, const void*);
    RBNode32* mem;
    u8 pad[0x20 - 0x10];
    s32 root;
    s32 numElements;
};

struct RBTree24
{
    bool (*less)(const void*, const void*);
    RBNode24* mem;
    u8 pad[0x20 - 0x10];
    s32 root;
    s32 numElements;
};

struct JobEntry
{
    void* context;
    void (*callback)(void*);
    u8 queue;
    u8 flags;
    u16 reserved;
    u32 count;
    u32 start;
    u32 end;
    u64 state;
    void* next;
    u8 pad[0x10];
};

struct PanelEntry { u8 p[0x30]; void* data; };
struct PanelObj { u8 p[0x238]; void* key; };

struct EntVtbl
{
    u8 p[0x4b8];
    bool (*IsPlayer)(void*);
    u8 p2[0x90];
    u8* (*AsPlayer)(void*);
};
struct EntObj { EntVtbl* vtbl; };

struct PlayerFlagEnt
{
    EntVtbl* vtbl;
    u8 pad08[0x3a92 - 0x08];
    bool flag3A92;
    bool flag3A93;
};

struct EngCl
{
    struct { u8 p[0xd58]; u8* (*GetGameState)(void*); }* vtbl;
};

extern "C"
{
    u64 HashKey_1401B3310(const void*);
    RBLinks* TreeLinks32_140711BF0(RBTree32*, s32);
    s32 TreeNewNode_1402262F0(void*);
    void TreeBalance32_140712CC0(RBTree32*, s32);
    RBLinks* TreeLinks24_1407122B0(RBTree24*, s32);
    void TreeBalance24_140713700(RBTree24*, s32);

    extern s32 g_JobCnt_16705b9ec;
    extern u8 g_JobQueue_14d40b3fd;
    extern JobEntry g_Jobs_167ee3e00[];
    u32 JT_AllocJob_14045CDF0();
    void JobCb_140914A80(void*);
    void JT_QueueJob_14045A9D0(u8, u32);
    void JT_SignalQueue_14045A700(u8, s32);

    void sq_warn_1408DDB70(const char*, ...);
    void sq_pushbool_141061CD0(SQVM*, u32);
    void sq_handleerr_141055B50(void*, SQVM*);

    PanelObj* GetPanel_1407861B0(SQVal*);
    extern void* g_pPanelMap_14d423b18;
    PanelEntry* FindPanel_14098E380(void*, void*);
    void PushPanel_1405A8FB0(SQVM*, void*);

    extern EngCl* g_pEngCl_14d415040;

    extern u8 g_EntClass_141f30cf0;
    PlayerFlagEnt* ResolveEntity_141056980(SQVM*, SQVal*, void*);
}

static FORCEINLINE s32 SQFinish(SQVM* vm, s32 ret)
{
    if (!vm->shared->errFlag)
        return ret;
    sq_handleerr_141055B50(vm->shared->errCtx, vm);
    return -1;
}

} // namespace AgW6lScriptQueries

using namespace AgW6lScriptQueries;

extern "C" {

// @decomp va=0x140709e80 symbol=RBTree32_Insert_140709E80 status=cleaned name=sub_140709e80 subsys=client_entities
DECOMP_NOINLINE s32 RBTree32_Insert_140709E80(RBTree32* tree, const void* keySrc, const u64* val)
{
    struct { u64 key; u64 val; } item;
    item.key = HashKey_1401B3310(keySrc);
    item.val = *val;
    s32 cur = tree->root;
    s32 parent = -1;
    bool leftChild = false;
    while (cur != -1)
    {
        parent = cur;
        if (tree->less(&item, &tree->mem[cur].key))
        {
            leftChild = true;
            cur = TreeLinks32_140711BF0(tree, cur)->left;
        }
        else
        {
            leftChild = false;
            cur = TreeLinks32_140711BF0(tree, cur)->right;
        }
    }
    s32 idx = TreeNewNode_1402262F0(tree);
    RBNode32* node = &tree->mem[idx];
    node->parent = parent;
    node->left = -1;
    node->right = -1;
    node->tag = 0;
    if (parent != -1)
    {
        if (leftChild)
            tree->mem[parent].left = idx;
        else
            tree->mem[parent].right = idx;
    }
    else
    {
        tree->root = idx;
    }
    TreeBalance32_140712CC0(tree, idx);
    ++tree->numElements;
    RBNode32* mem = tree->mem;
    mem[idx].key = item.key;
    mem[idx].val = item.val;
    return idx;
}

// @decomp va=0x14070ab10 symbol=RBTree24_Insert_14070AB10 status=cleaned name=sub_14070ab10 subsys=client_entities
DECOMP_NOINLINE s32 RBTree24_Insert_14070AB10(RBTree24* tree, const void* keySrc, const u32* val)
{
    struct { u64 key; u32 val; } item;
    item.key = HashKey_1401B3310(keySrc);
    item.val = *val;
    s32 cur = tree->root;
    s32 parent = -1;
    bool leftChild = false;
    while (cur != -1)
    {
        parent = cur;
        if (tree->less(&item, &tree->mem[cur].key))
        {
            leftChild = true;
            cur = TreeLinks24_1407122B0(tree, cur)->left;
        }
        else
        {
            leftChild = false;
            cur = TreeLinks24_1407122B0(tree, cur)->right;
        }
    }
    s32 idx = TreeNewNode_1402262F0(tree);
    RBNode24* node = &tree->mem[idx];
    node->parent = parent;
    node->left = -1;
    node->right = -1;
    node->tag = 0;
    if (parent != -1)
    {
        if (leftChild)
            tree->mem[parent].left = idx;
        else
            tree->mem[parent].right = idx;
    }
    else
    {
        tree->root = idx;
    }
    TreeBalance24_140713700(tree, idx);
    ++tree->numElements;
    RBNode24* mem = tree->mem;
    mem[idx].key = item.key;
    mem[idx].val = item.val;
    return idx;
}

// @decomp va=0x140914ab0 symbol=ScheduleAsyncJob_140914AB0 status=cleaned name=sub_140914ab0 subsys=client_entities
DECOMP_NOINLINE void ScheduleAsyncJob_140914AB0(u8* self)
{
    if (g_JobCnt_16705b9ec > 0)
        return;
    u8 queue = g_JobQueue_14d40b3fd;
    u32 index = JT_AllocJob_14045CDF0();
    JobEntry& job = g_Jobs_167ee3e00[index];
    job.context = self;
    job.callback = JobCb_140914A80;
    job.queue = queue;
    job.flags = 0;
    job.reserved = 0;
    job.count = 1;
    job.start = 0;
    job.end = 0;
    job.next = nullptr;
    u32 gen = static_cast<u32>(job.state >> 32);
    _ReadWriteBarrier();
    JT_QueueJob_14045A9D0(queue, index);
    JT_SignalQueue_14045A700(queue, 1);
    *reinterpret_cast<u32*>(self + 0x10054) = (gen & 0xfffff000u) | index | 0x3000u;
}

// @decomp va=0x1407aa8c0 symbol=SQ_GetPanelData_1407AA8C0 status=cleaned name=sub_1407aa8c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_GetPanelData_1407AA8C0(SQVM* vm)
{
    SQVal arg = vm->stackBase[1];
    PanelObj* panel = GetPanel_1407861B0((arg.type == 0x1000001u) ? nullptr : &arg);
    if (!panel)
    {
        sq_warn_1408DDB70("Argument is not a panel");
        PushPanel_1405A8FB0(vm, nullptr);
    }
    else
    {
        void* res = nullptr;
        if (panel->key)
        {
            PanelEntry* entry = FindPanel_14098E380(g_pPanelMap_14d423b18, panel->key);
            if (entry)
                res = entry->data;
        }
        PushPanel_1405A8FB0(vm, res);
    }
    return SQFinish(vm, 1);
}

// @decomp va=0x14082d500 symbol=IsPlayerInGameList_14082D500 status=cleaned name=sub_14082d500 subsys=client_entities
DECOMP_NOINLINE bool IsPlayerInGameList_14082D500(EntObj* ent)
{
    u8* player = ent ? ent->vtbl->AsPlayer(ent) : nullptr;
    if (!player)
    {
        sq_warn_1408DDB70("First argument is not a player");
        return false;
    }
    u8* gs = g_pEngCl_14d415040->vtbl->GetGameState(g_pEngCl_14d415040);
    if (!gs || !gs[0x1ff] || *reinterpret_cast<s32*>(gs + 0x178) <= 1)
        return false;
    u64 id = *reinterpret_cast<u64*>(player + 0x2220);
    for (u64 i = 0; i < 0x80; ++i)
    {
        if (*reinterpret_cast<u64*>(gs + 0x318 + i * 0x1d8) == id)
            return true;
    }
    return false;
}

// @decomp va=0x1408f88e0 symbol=SQ_GetPlayerFlag3A93_1408F88E0 status=cleaned name=sub_1408f88e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_GetPlayerFlag3A93_1408F88E0(SQVM* vm)
{
    SQVal arg = vm->stackBase[1];
    PlayerFlagEnt* ent = ResolveEntity_141056980(vm, &arg, &g_EntClass_141f30cf0);
    bool value = [ent]() -> bool
    {
        if (!ent || !ent->vtbl->IsPlayer(ent))
            return false;
        return ent->flag3A93;
    }();
    sq_pushbool_141061CD0(vm, value);
    return SQFinish(vm, 1);
}

// @decomp va=0x1408f8980 symbol=SQ_GetPlayerFlag3A92_1408F8980 status=cleaned name=sub_1408f8980 subsys=client_entities
DECOMP_NOINLINE s32 SQ_GetPlayerFlag3A92_1408F8980(SQVM* vm)
{
    SQVal arg = vm->stackBase[1];
    PlayerFlagEnt* ent = ResolveEntity_141056980(vm, &arg, &g_EntClass_141f30cf0);
    bool value = [ent]() -> bool
    {
        if (!ent || !ent->vtbl->IsPlayer(ent))
            return false;
        return ent->flag3A92;
    }();
    sq_pushbool_141061CD0(vm, value);
    return SQFinish(vm, 1);
}

} // extern "C"
