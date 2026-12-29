// Source Engine: Engine core utility functions (level asset precache notification,
// MD5 32-bit hashing, network string table change broadcast, intrusive tree list insertion,
// table element lookup, visible panel event broadcast, and MDL cache data validation).
#include "tier0/platform.h"
#include <cstring>

struct SRWLOCK
{
    void* Ptr;
};

extern "C" {
    __declspec(dllimport) void AcquireSRWLockExclusive(SRWLOCK* lock);
    __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLOCK* lock);
    void* _alloca(size_t size);
}

// =============================================================================
// 0x140201540: NotifyAllLevelAssetsLoaded (234 B)
// =============================================================================
struct IConVarVal_201540
{
    struct Vtbl
    {
        void* pad0;
        void (*SetValue)(IConVarVal_201540*, s32); // +0x08
    }* vtbl;
};

struct ConVarObj_201540
{
    u8 pad0[0x40];
    IConVarVal_201540 val;
};

struct ICvarLookup_201540
{
    struct Vtbl
    {
        void* pad[16];
        ConVarObj_201540* (*FindVar)(ICvarLookup_201540*, const char*); // +0x80
    }* vtbl;
};

struct IEngineProgressFS_201540
{
    struct Vtbl
    {
        void* pad[57];
        void (*SetProgress)(IEngineProgressFS_201540*, const char*, const char*); // +0x1c8
    }* vtbl;
};

extern ICvarLookup_201540* g_pCVar_201540;             // 0x14d40b348
extern ConVarObj_201540 g_defaultConVar_201540;        // 0x141f0a360
extern IEngineProgressFS_201540* g_pFullFileSystem_201540; // 0x14d40b390
extern u8 g_bIntraLevelReadsDefault_201540;            // 0x1427d7d3f
extern "C" void V_strncpy_fmt_201540(char* dst, size_t size, const char* fmt); // 0x14047cbe0

// Updates fs_intralevel_reads and reports precache completion progress to the filesystem.
// @decomp va=0x140201540 symbol=NotifyAllLevelAssetsLoaded status=cleaned name=NotifyAllLevelAssetsLoaded subsys=engine_core
extern "C" DECOMP_NOINLINE void NotifyAllLevelAssetsLoaded(bool showProgress)
{
    ConVarObj_201540* cvar = g_pCVar_201540
        ? g_pCVar_201540->vtbl->FindVar(g_pCVar_201540, "fs_intralevel_reads")
        : &g_defaultConVar_201540;
    IConVarVal_201540* val = cvar ? &cvar->val : nullptr;
    if (!val)
        val = &g_defaultConVar_201540.val;

    if (val == &g_defaultConVar_201540.val)
    {
        if (g_pCVar_201540 || g_bIntraLevelReadsDefault_201540 != 0)
            g_bIntraLevelReadsDefault_201540 = 0;
    }
    else if (g_pCVar_201540 || g_bIntraLevelReadsDefault_201540 != 0)
    {
        // ConVar lookup succeeded; keep default-initialization flag unchanged.
    }

    if (showProgress)
    {
        char buf[0x104];
        V_strncpy_fmt_201540(buf, 0x104, "[precache] All assets for this level assumed complete!\n");
        g_pFullFileSystem_201540->vtbl->SetProgress(g_pFullFileSystem_201540, "progress", buf);
        g_pFullFileSystem_201540->vtbl->SetProgress(g_pFullFileSystem_201540, "UUID", "");
        val->vtbl->SetValue(val, 1);
    }
    else
    {
        val->vtbl->SetValue(val, 0);
    }
}

// =============================================================================
// 0x14046ea40: MD5_HashUInt32 (220 B)
// =============================================================================
extern "C" {
    void MD5_Update_46ea40(void* ctx, const void* buf, u32 len); // 0x14046e940
    void MD5_Transform_46ea40(u32 state[4], const u8 block[64]); // 0x14046e150
}

struct MD5Context_46ea40
{
    u32 buf[4];
    u32 bits[2];
    u8 in[64];
};
static_assert(sizeof(MD5Context_46ea40) == 0x58, "MD5Context_46ea40");

// Computes the MD5 digest of a 32-bit integer and returns a 32-bit slice at digest offset 6.
// @decomp va=0x14046ea40 symbol=MD5_HashUInt32 status=cleaned name=sub_14046ea40 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 MD5_HashUInt32(u32 val)
{
    MD5Context_46ea40 ctx;
    std::memset(&ctx, 0, sizeof(ctx));
    ctx.buf[0] = 0x67452301u;
    ctx.buf[1] = 0xefcdab89u;
    ctx.buf[2] = 0x98badcfeu;
    ctx.buf[3] = 0x10325476u;
    ctx.bits[0] = 0;
    ctx.bits[1] = 0;

    MD5_Update_46ea40(&ctx, &val, 4);

    u32 count = (ctx.bits[0] >> 3) & 0x3f;
    u8* p = ctx.in + count;
    *p++ = 0x80;
    count = 63 - count;
    if (count < 8)
    {
        std::memset(p, 0, count);
        MD5_Transform_46ea40(ctx.buf, ctx.in);
        std::memset(ctx.in, 0, 56);
    }
    else
    {
        std::memset(p, 0, count - 8);
    }
    *(u32*)(ctx.in + 56) = ctx.bits[0];
    *(u32*)(ctx.in + 60) = ctx.bits[1];
    MD5_Transform_46ea40(ctx.buf, ctx.in);

    return *(u32*)((u8*)ctx.buf + 6);
}

// =============================================================================
// 0x14025cdb0: CNetworkStringTable::vfunc_24 (229 B)
// =============================================================================
struct StringTableEntry_25cdb0
{
    const char* str;
    s32 pad08;
    s32 tickChanged; // 0x0c
};

struct IStringTableDict_25cdb0
{
    struct Vtbl
    {
        void (*Destroy)(IStringTableDict_25cdb0*, s32); // +0x00
        s32 (*GetNumStrings)(IStringTableDict_25cdb0*); // +0x08
        void* pad1[1];
        void* (*GetUserData)(IStringTableDict_25cdb0*, s32); // +0x18
        bool (*HasUserData)(IStringTableDict_25cdb0*, s32);  // +0x20
        void (*AddString)(IStringTableDict_25cdb0*, const char*); // +0x28
        void* pad2[3];
        StringTableEntry_25cdb0* (*GetEntry)(IStringTableDict_25cdb0*, s32); // +0x48
    }* vtbl;
};

struct CNetworkStringTable_25cdb0
{
    u8 pad0[0x38];
    void (*changeCallback)(void*, void*, s32, void*, const char*); // 0x38
    void* callbackUser;                  // 0x40
    IStringTableDict_25cdb0* items;      // 0x48
    IStringTableDict_25cdb0* clientItems; // 0x50
};

// Invokes the registered string table change callback for all entries modified after tick.
// @decomp va=0x14025cdb0 symbol=CNetworkStringTable_vfunc_24 status=cleaned name=CNetworkStringTable::vfunc_24 subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetworkStringTable_vfunc_24(CNetworkStringTable_25cdb0* self, s32 tick)
{
    if (!self->changeCallback)
        return;

    s32 num = self->items->vtbl->GetNumStrings(self->items);
    for (s32 i = 0; i < num; ++i)
    {
        StringTableEntry_25cdb0* e = self->items->vtbl->GetEntry(self->items, i);
        if (e->tickChanged > tick)
        {
            const char* str = e->str;
            s32 idx = i;
            IStringTableDict_25cdb0* dict = self->items;
            if (self->clientItems && i < -1)
            {
                dict = self->clientItems;
                idx = -i;
            }
            void* userData = dict->vtbl->HasUserData(dict, idx) ? dict->vtbl->GetUserData(dict, idx) : nullptr;
            self->changeCallback(self->callbackUser, self, i, userData, str);
        }
    }
}

// =============================================================================
// 0x1401c7b90: TreeList_InsertAfter (217 B)
// =============================================================================
struct TreeEntry_1c7b90
{
    u8 pad0[0x14];
    u16 parent;     // 0x14
    u16 firstChild; // 0x16
    u16 prevSib;    // 0x18
    u16 nextSib;    // 0x1a
};
static_assert(sizeof(TreeEntry_1c7b90) == 0x1c, "TreeEntry_1c7b90");

struct TreeList_1c7b90
{
    TreeEntry_1c7b90* nodes; // 0x00
    u8 pad08[0x10];
    u16 root;                // 0x18
};

extern "C" {
    u16 TreeList_AllocNode_1c7d00(TreeList_1c7b90* self);           // 0x1401c7d00
    void TreeList_InitNode_1c7c70(TreeList_1c7b90* self, u16 idx);  // 0x1401c7c70
}

// Allocates a node and links it into an intrusive sibling/child tree list after a given sibling.
// @decomp va=0x1401c7b90 symbol=TreeList_InsertAfter status=cleaned name=sub_1401c7b90 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 TreeList_InsertAfter(TreeList_1c7b90* self, u16 parent, u16 after)
{
    u16 idx = TreeList_AllocNode_1c7d00(self);
    TreeList_InitNode_1c7c70(self, idx);
    TreeEntry_1c7b90* n = &self->nodes[idx];
    n->parent = parent;
    n->prevSib = after;
    if (after != 0xffff)
    {
        TreeEntry_1c7b90* a = &self->nodes[after];
        n->nextSib = a->nextSib;
        a->nextSib = idx;
    }
    else if (parent != 0xffff)
    {
        TreeEntry_1c7b90* p = &self->nodes[parent];
        n->nextSib = p->firstChild;
        p->firstChild = idx;
    }
    else
    {
        n->nextSib = self->root;
        if (self->root != 0xffff)
            self->nodes[self->root].prevSib = idx;
        self->root = idx;
    }
    if (n->nextSib != 0xffff)
        self->nodes[n->nextSib].prevSib = idx;
    return idx;
}

// =============================================================================
// 0x1401cb240: Tbl_GetElementInt (206 B)
// =============================================================================
struct TblSub_1cb240
{
    u8 pad0[0x68];
    u8* entries;    // 0x68 (stride 0xf0)
    u8 pad70[0x38];
    s32* map;       // 0xa8 (stride 8 = 2 ints)
};

struct TblObj_1cb240
{
    u8 pad0[0x128];
    s32 baseOff;    // 0x128
};

struct TblCtx_1cb240
{
    u8 pad0[0x08];
    TblObj_1cb240* base; // 0x08
    TblSub_1cb240* sub;  // 0x10
};

struct ITblDict_1cb240
{
    struct Vtbl
    {
        void* pad0[13];
        TblObj_1cb240* (*GetObj)(ITblDict_1cb240*, u16, s32); // +0x68
    }* vtbl;
};

extern ITblDict_1cb240* g_pTblDict_1cb240; // 0x14d40b328

// Reads a 32-bit element from a table slot, resolving indirection when a sub-table override is present.
// @decomp va=0x1401cb240 symbol=Tbl_GetElementInt status=cleaned name=sub_1401cb240 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Tbl_GetElementInt(TblCtx_1cb240* self, s32 slot, s32 elem)
{
    TblSub_1cb240* sub = self->sub;
    if (!sub)
    {
        TblObj_1cb240* obj = self->base;
        u8* p = (u8*)obj + obj->baseOff + (s64)slot * 0x14;
        return *(s32*)(p + *(s32*)(p + 0x0c) + (s64)elem * 0x10);
    }
    s32 entryIdx = sub->map[(s64)slot * 2];
    u8* entry = sub->entries + (s64)entryIdx * 0xf0;
    TblObj_1cb240* obj = g_pTblDict_1cb240->vtbl->GetObj(g_pTblDict_1cb240, *(u16*)entry, 0);
    s32 objSlot = self->sub->map[(s64)slot * 2 + 1];
    u8* p = (u8*)obj + obj->baseOff + (s64)objSlot * 0x14;
    s32 valIdx = *(s32*)(p + *(s32*)(p + 0x0c) + (s64)elem * 0x10);
    return (*(s32**)(entry + 0x30))[valIdx];
}

// =============================================================================
// 0x1402888f0: Panels_BroadcastVisible (213 B)
// =============================================================================
struct ConVarInt_2888f0
{
    u8 pad0[0x6c];
    s32 val; // 0x6c
};

struct IPanelList_2888f0
{
    struct Vtbl
    {
        void* pad0[104];
        s32 (*GetCount)(IPanelList_2888f0*);        // +0x340
        void* (*GetPanel)(IPanelList_2888f0*, s32); // +0x348
    }* vtbl;
};

struct IPanelMgr_2888f0
{
    struct Vtbl
    {
        void* pad0[31];
        bool (*IsVisible)(IPanelMgr_2888f0*, void*);  // +0xf8
        void* pad1[7];
        void* (*GetParent)(IPanelMgr_2888f0*, void*); // +0x138
    }* vtbl;
};

extern IPanelList_2888f0* g_pPanelList_2888f0; // 0x14d40b3b0
extern ConVarInt_2888f0* g_pIgnoreVis_2888f0;  // 0x141740e58
extern IPanelMgr_2888f0* g_pPanelMgr_2888f0;   // 0x14d40b358
extern "C" void Panel_DispatchEvent_2881b0(void* panel, void* arg, s32 flag); // 0x1402881b0

// Dispatches an event to all registered panels whose full parent chain is visible.
// @decomp va=0x1402888f0 symbol=Panels_BroadcastVisible status=cleaned name=sub_1402888f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Panels_BroadcastVisible(void* arg)
{
    s32 count = g_pPanelList_2888f0->vtbl->GetCount(g_pPanelList_2888f0);
    for (s32 i = 0; i < count; ++i)
    {
        void* panel = g_pPanelList_2888f0->vtbl->GetPanel(g_pPanelList_2888f0, i);
        if (!g_pIgnoreVis_2888f0->val)
        {
            void* cur = panel;
            while (cur)
            {
                if (!g_pPanelMgr_2888f0->vtbl->IsVisible(g_pPanelMgr_2888f0, cur))
                    goto next;
                cur = g_pPanelMgr_2888f0->vtbl->GetParent(g_pPanelMgr_2888f0, cur);
            }
        }
        Panel_DispatchEvent_2881b0(panel, arg, 1);
    next:
        ;
    }
}

// =============================================================================
// 0x1401e7b70: CMDLCache::vfunc_19 (283 B)
// =============================================================================
struct MDLTempSub_1e7b70
{
    u8 pad0[0x08];
    u16* pHandle; // 0x08
};

struct MDLTempEntry_1e7b70
{
    MDLTempSub_1e7b70* sub; // 0x00
    u8 pad08[0x0a];
    u8 flags;               // 0x12
    u8 pad13[0x0d];
    u8* data;               // 0x20
};

extern SRWLOCK g_mdlCheckLock_1e7b70; // 0x15fa44bc0
extern "C" {
    void MDL_FillEntries_1e3c60(MDLTempEntry_1e7b70** dst, void* src, s32 count); // 0x1401e3c60
    void CMDLCache_CheckData_1eb950(u16* handles, s64 count);                     // 0x1401eb950
}

// Gathers resident model data pointers and validates any pending handles under the cache SRW lock.
// @decomp va=0x1401e7b70 symbol=CMDLCache_vfunc_19 status=cleaned name=CMDLCache::vfunc_19 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_vfunc_19(void* self, void** out, void* src, s32 count)
{
    MDLTempEntry_1e7b70** entries = (MDLTempEntry_1e7b70**)_alloca(((s64)count * sizeof(MDLTempEntry_1e7b70*) + 15) & ~15);
    MDL_FillEntries_1e3c60(entries, src, count);
    u16* handles = (u16*)_alloca(((s64)count * sizeof(u16) + 15) & ~15);
    s32 numCheck = 0;
    for (s32 i = 0; i < count; ++i)
    {
        MDLTempEntry_1e7b70* e = entries[i];
        if (e->sub)
        {
            handles[numCheck++] = *e->sub->pHandle;
        }
        out[i] = (e->flags & 1) ? (e->data + 0x10) : nullptr;
    }
    if (numCheck > 0)
    {
        AcquireSRWLockExclusive(&g_mdlCheckLock_1e7b70);
        CMDLCache_CheckData_1eb950(handles, (s64)numCheck);
        ReleaseSRWLockExclusive(&g_mdlCheckLock_1e7b70);
    }
}
