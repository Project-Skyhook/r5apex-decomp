// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"
#include <math.h>
#include <xmmintrin.h>

// --- Merged from engine_ops_ltcg_fpprecise_2.cpp ---
namespace ag_u0 {
// Source Engine: Engine core allocator, KeyValues, job, Bik, buffer, hash, and client-state helpers (LTCG, /fp:precise).


extern "C"
{
    typedef u32 (__stdcall *ThreadStartFn)(void*);

    struct MemAllocVtbl
    {
        void* fn00;
        void* (__fastcall *Alloc)(void* self, size_t size);
        void* fn10;
        void* (__fastcall *Realloc)(void* self, void* mem, size_t size);
        void (__fastcall *FreeDebug)(void* self, void* mem, const char* file, s32 line);
        void (__fastcall *Free)(void* self, void* mem);
        size_t (__fastcall *GetSize)(void* self, void* mem);
    };

    struct IMemAlloc
    {
        MemAllocVtbl* vtbl;
    };

    struct KeyValues
    {
        u8 pad00[0x03];
        u8 m_iKeyNameHigh;      // +0x03
        u8 pad04[0x24];
        u8 m_bDeleted;          // +0x28
        u8 pad29;
        u16 m_iKeyNameLow;      // +0x2a
        u8 pad2c[0x04];
        KeyValues* m_pPeer;     // +0x30
        KeyValues* m_pSub;      // +0x38
    };

    struct IStringPool
    {
        struct Vtbl
        {
            void* pad[4];
            const char* (__fastcall *Find)(void* self, u32 id);
        };
        Vtbl* vtbl;
    };

    struct ConVarInt
    {
        u8 pad00[0x6c];
        s32 m_nValue;
    };

    struct BikItem
    {
        u8 pad00[0x30];
        u8* m_pDecoder;         // +0x30
        u8 pad38[0xb8];
        f64 m_flLastTime;       // +0xf0
        u8 padf8[0x70];
        u8 m_cs[0x28];          // +0x168
    };

    struct BikListNode
    {
        BikItem* m_pItem;       // +0x00
        u16 m_nUnused;          // +0x08
        u16 m_nNext;            // +0x0a
        u32 m_nPad;             // +0x0c
    };

    struct BikList
    {
        BikListNode* m_pNodes;  // +0x00
        u8 pad08[0x14];
        u16 m_nHead;            // +0x1c
    };

    struct CBik
    {
        void* vtbl;
        BikList m_List;         // +0x08
    };

    struct CUtlBuffer
    {
        u8 pad00[0x08];
        s64 m_nAllocSize;       // +0x08
        s64 m_nError;           // +0x10
        u8 pad18[0x08];
        s64 m_nMaxPut;          // +0x20
        u8 pad28;
        u8 m_nFlags;            // +0x29
        u8 pad2a[0x0e];
        s64 m_nOffset;          // +0x38
    };

    struct MappedRegion
    {
        u8* m_pCommitEnd;       // +0x00
        u8* m_pReserveEnd;      // +0x08
        u8 pad10[0x08];
        u8* m_pBase;            // +0x18
        u64 m_nField20;         // +0x20
        u8 pad28[0x08];
        u8 m_bFlag30;           // +0x30
        u8 m_bFlag31;           // +0x31
        u8 pad32[0x16];
        u64 m_nField48;         // +0x48
        u8 pad50[0x10];
        u64 m_nStep;            // +0x60
    };

    struct ThreadStartParams
    {
        void* fn;
        void* arg;
    };

    struct PutStream
    {
        struct Vtbl
        {
            void* pad;
            void (__fastcall *Put)(void* self, const char* data, s32 len, void* ctx);
        };
        Vtbl* vtbl;
    };

    struct CClientStateMsg
    {
        u8 pad00[0x20];
        u8 m_nFlag;             // +0x20
        u8 pad21[0x07];
        u8 m_data[1];           // +0x28
    };

    struct CClientState
    {
        u8 pad00[0x31c];
        u8 m_bGotSendTable;     // +0x31c
    };

    struct LookupItem
    {
        u64 pad00;
        s32 m_nType;            // +0x08
    };

    struct SortMatVtbl
    {
        u8 pad[0x180];
        u8 (__fastcall *IsSpecial)(void* self);
    };

    struct SortMat
    {
        SortMatVtbl* vtbl;
    };

    struct SortSubA
    {
        u64 f00;
        u64 f08;
        u64 f10;
        u64 f18;
        u64 f20;
        u64 f28;
        u64 f30;
        u64 f38;
    };

    struct SortSubB
    {
        u8 pad00[0x50];
        u64 f50;                // +0x50
        u64 f58;                // +0x58
    };

    struct SortItem
    {
        SortSubA* m_pA;         // +0x00
        u8 pad08[0x08];
        SortMat* m_pMat;        // +0x10
        u8 pad18[0x08];
        SortSubB* m_pB;         // +0x20
        u8 pad28[0x08];
        s16 m_nPriority;        // +0x30
    };

    // Globals
    extern IMemAlloc* g_pMemAlloc;              // 0x14d40b538
    extern u8 g_FlushListHead[];                // 0x1641e48d0
    extern KeyValues* g_pRootKV;                // 0x16705b8a0
    extern IStringPool g_StringPool;            // 0x141f105c0
    extern ConVarInt* g_pProfileConVar;         // 0x141743c28
    extern s32 g_nProfileFrame;                 // 0x16705bb20
    extern s32 g_nJobWaitFlag;                  // 0x14b383374
    extern s32 g_nJobCleanupCount;              // 0x16069fbc0
    extern u16* g_pJobCleanupIds;               // 0x16069fba8
    extern u32 g_HashTable[];                   // 0x141314aa0
    extern u8 g_VtblTargetA;                    // 0x14046cd60
    extern u8 g_VtblTargetB;                    // 0x14046cd70
    extern u8 g_StubResA;                       // 0x141313998
    extern u8 g_StubResB;                       // 0x14131399c

    // Imports
    __declspec(dllimport) void* __stdcall InterlockedFlushSList(void* head); // 0x1412969a8
    __declspec(dllimport) s32 __stdcall VirtualFree(void* addr, size_t sz, u32 type); // 0x141296798
    __declspec(dllimport) void* __stdcall CreateThread(void* sa, size_t stack, ThreadStartFn fn, void* param, u32 flags, u32* tid); // 0x1412967d0

    // Callees
    extern IMemAlloc* MemAlloc_Init();                                              // 0x140462930
    extern void* MemAlloc_Aligned(size_t size, size_t align);                       // 0x1401cb0b0
    extern u32 __stdcall ThreadTrampoline(void* param);                             // 0x140462d70
    extern const char* KV_GetString(KeyValues* kv, const char* key, const char* def); // 0x140474ae0
    extern KeyValues* KV_GetCurrentRoot();                                          // 0x140279430
    extern KeyValues* KV_FindKey(KeyValues* kv, const char* name, bool create);     // 0x1404744e0
    extern KeyValues* KV_FindOrCreateChild(KeyValues* kv, const char* name);        // 0x140474790
    extern void UtlBuf_SetError(CUtlBuffer* buf, s32 err);                          // 0x140269550
    extern void UtlBuf_Grow(CUtlBuffer* buf, s32 count);                            // 0x1401c8320
    extern void JT_WaitForJobAndOnlyHelpWithJobTypes(s32 id, s32 a, s64 b);         // 0x14045bf20
    extern void Job_CleanupOne(u16 id);                                             // 0x14027cdf0
    extern bool Bik_CanRelease(BikItem* item);                                      // 0x1402adc60
    extern void Bik_Release(BikItem* item);                                         // 0x1402adad0
    extern void Bik_Unlink(BikList* list, u16 idx);                                 // 0x1402aca30
    extern void MappedRegion_Commit(MappedRegion* r, u8* target);                   // 0x140479980
    extern void UtlStr_Append(void* str, const char* data, s32 len);                // 0x14047ec90
    extern void* memcpy(void* dst, const void* src, size_t n);                      // 0x14119e100
    extern s32 toupper(s32 c);                                                      // 0x1411bc5d8
    extern s32 atoi(const char* s);                                                 // 0x1411add80
    extern s32 V_snprintf(char* buf, s32 size, const char* fmt, ...);               // 0x14047cbe0
    extern void* RecvTable_Open(u8* data);                                          // 0x140219c20
    extern bool RecvTable_RecvClassInfos(void* rt, u8 flag);                        // 0x140215a10
    extern void RecvTable_Close(void* rt);                                          // 0x140219ae0
    extern void Warning_Fmt(s32 level, const char* fmt);                            // 0x14022f9a0
    extern void Lookup_GetHash(u64* outHash, const void* obj);                      // 0x140270470
    extern void ExternalClobber();
}

// LTCG interprocedural stubs with exported keeper wrappers (preserve dead-arg ABI)
static DECOMP_NOINLINE void Profile_Record(void* self, s32 idx, s32 kind, s32 unused, s32 frame, f32 val)
{
    (void)unused;
    ExternalClobber();
    *(volatile s32*)((u8*)self + idx) = kind + frame;
    *(volatile f32*)((u8*)self + idx + 4) = val;
}
extern "C" __declspec(dllexport) void _ltcg_keep_profile_record(void* s, s32 i, s32 k, s32 u, s32 fr, f32 v)
{
    Profile_Record(s, i, k, u, fr, v);
}

static DECOMP_NOINLINE LookupItem* Lookup_Find(void* unused, u32* key, u64* hash)
{
    (void)unused;
    ExternalClobber();
    return (LookupItem*)((u64)*key + *hash);
}
extern "C" __declspec(dllexport) LookupItem* _ltcg_keep_lookup_find(void* u, u32* k, u64* h)
{
    return Lookup_Find(u, k, h);
}

static inline const char* KV_GetName(const KeyValues* kv)
{
    u32 sym = kv->m_iKeyNameHigh | ((u32)kv->m_iKeyNameLow << 8);
    return g_StringPool.vtbl->Find(&g_StringPool, sym);
}

// @decomp va=0x140469210 symbol=MemAlloc_FlushFreeList status=cleaned name=sub_140469210 subsys=engine_core
extern "C" DECOMP_NOINLINE void MemAlloc_FlushFreeList()
{
    void** node = (void**)InterlockedFlushSList(g_FlushListHead);
    while (node)
    {
        void* next = *node;
        void* ptr = *((void**)((u64)node & ~7ULL) - 1);
        if (!g_pMemAlloc)
            g_pMemAlloc = MemAlloc_Init();
        g_pMemAlloc->vtbl->Free(g_pMemAlloc, ptr);
        node = (void**)next;
    }
}

// @decomp va=0x140279050 symbol=KV_LookupVarString status=cleaned name=sub_140279050 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* KV_LookupVarString(const char* sectionName, const char* varName)
{
    KeyValues* kv = ::KeyValueTree::FindKey<KeyValues>(g_pRootKV, sectionName, false);
    if (!kv)
        return nullptr;
    kv = ::KeyValueTree::FindKey<KeyValues>(kv, "vars", false);
    if (!kv)
        return nullptr;
    kv = ::KeyValueTree::FindKey<KeyValues>(kv, varName, false);
    if (!kv)
        return nullptr;
    return KV_GetString(kv, nullptr, "");
}

// @decomp va=0x14047f000 symbol=CUtlBuffer_EnsurePutCapacity status=cleaned name=sub_14047f000 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CUtlBuffer_EnsurePutCapacity(CUtlBuffer* buf, s64 size)
{
    if (buf->m_nError < 0)
    {
        if (!(buf->m_nFlags & 2))
            return false;
        UtlBuf_SetError(buf, 0);
    }
    while (buf->m_nAllocSize < buf->m_nMaxPut - buf->m_nOffset + size)
    {
        UtlBuf_Grow(buf, 1);
    }
    return true;
}

// @decomp va=0x14027e050 symbol=Profile_RecordPair status=cleaned name=sub_14027e050 subsys=engine_core
extern "C" DECOMP_NOINLINE void Profile_RecordPair(void* self, s32 idx, f32 val)
{
    if (g_pProfileConVar->m_nValue != 0)
    {
        s32 frame = g_nProfileFrame;
        Profile_Record(self, idx, 0, 0, frame, val);
        Profile_Record(self, idx, 1, 0, frame, val);
    }
}

// @decomp va=0x14027c730 symbol=Job_WaitAndCleanupAll status=cleaned name=sub_14027c730 subsys=engine_core
extern "C" DECOMP_NOINLINE void Job_WaitAndCleanupAll()
{
    if (g_nJobWaitFlag)
    {
        JT_WaitForJobAndOnlyHelpWithJobTypes(g_nJobWaitFlag, 0, -1);
        for (s32 i = 0; i < g_nJobCleanupCount; ++i)
        {
            Job_CleanupOne(g_pJobCleanupIds[i]);
        }
        g_nJobCleanupCount = 0;
        g_nJobWaitFlag = 0;
    }
}

// @decomp va=0x1402b0ca0 symbol=CBik_vfunc_9 status=cleaned name=CBik__vfunc_9 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_vfunc_9(CBik* self, u16 idx)
{
    if (idx != 0xffff)
    {
        BikList* list = &self->m_List;
        BikItem* item = list->m_pNodes[idx].m_pItem;
        if (Bik_CanRelease(item))
        {
            BikItem* cur = list->m_pNodes[idx].m_pItem;
            if (cur)
                Bik_Release(cur);
        }
        Bik_Unlink(list, idx);
        list->m_pNodes[idx].m_nNext = list->m_nHead;
        list->m_nHead = idx;
    }
}

// @decomp va=0x140479900 symbol=MappedRegion_Release status=cleaned name=sub_140479900 subsys=engine_core
extern "C" DECOMP_NOINLINE void MappedRegion_Release(MappedRegion* r)
{
    u8* base = r->m_pBase;
    if (base && base < r->m_pReserveEnd && base <= r->m_pCommitEnd)
    {
        r->m_pCommitEnd = base;
        if (!r->m_bFlag31)
        {
            u8* target = base + r->m_nStep;
            MappedRegion_Commit(r, base > target ? base : target);
        }
    }
    if (r->m_pBase)
    {
        VirtualFree(r->m_pBase, 0, 0x8000);
        r->m_pBase = nullptr;
        r->m_nField20 = 0;
        r->m_pReserveEnd = nullptr;
        r->m_nField48 = 0;
        r->m_bFlag30 = 0;
    }
}

// @decomp va=0x1404739d0 symbol=Stream_WriteTabs status=cleaned name=sub_1404739d0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Stream_WriteTabs(void* unused, PutStream* buf, void* ctx, void* outStr, s32 count)
{
    (void)unused;
    for (s32 i = 0; i < count; ++i)
    {
        if (buf)
            buf->vtbl->Put(buf, "\t", 1, ctx);
        if (outStr)
            UtlStr_Append(outStr, "\t", 1);
    }
}

// @decomp va=0x140461330 symbol=MemAlloc_ReallocOrFree status=cleaned name=sub_140461330 subsys=engine_core
extern "C" DECOMP_NOINLINE void* MemAlloc_ReallocOrFree(void* ptr, size_t size)
{
    if (!size)
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = MemAlloc_Init();
        g_pMemAlloc->vtbl->FreeDebug(g_pMemAlloc, ptr, "launcher_main_static128", 0);
        return nullptr;
    }
    if (!g_pMemAlloc)
        g_pMemAlloc = MemAlloc_Init();
    return g_pMemAlloc->vtbl->Realloc(g_pMemAlloc, ptr, size);
}

// @decomp va=0x140279650 symbol=KV_FindCurrentMaps status=cleaned name=sub_140279650 subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* KV_FindCurrentMaps()
{
    KeyValues* kv = KV_GetCurrentRoot();
    if (!kv)
        return kv;
    KeyValues* maps = KV_FindKey(kv, "maps", false);
    if (maps)
        return maps;
    const char* name = KV_GetName(kv);
    return KV_FindKey(KV_FindKey(g_pRootKV, name, false), "maps", false);
}

// @decomp va=0x140472550 symbol=HashStringCaseless status=cleaned name=sub_140472550 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 HashStringCaseless(const char* s)
{
    u32 h0 = 0;
    u32 h1 = 0;
    while (true)
    {
        s32 c = toupper((u8)s[0]);
        if (!c)
            break;
        h0 = g_HashTable[(u32)c ^ h1];
        c = toupper((u8)s[1]);
        s += 2;
        if (!c)
            break;
        h1 = g_HashTable[(u32)c ^ h0];
    }
    return (h0 << 8) | h1;
}

// @decomp va=0x14028d5f0 symbol=CClientState_vfunc_7 status=cleaned name=CClientState__vfunc_7 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_vfunc_7(CClientState* self, CClientStateMsg* msg)
{
    if (self->m_bGotSendTable)
        return true;
    u8 flag = msg->m_nFlag;
    void* rt = RecvTable_Open(msg->m_data);
    if (rt)
    {
        bool ok = RecvTable_RecvClassInfos(rt, flag);
        RecvTable_Close(rt);
        if (ok)
            return true;
    }
    Warning_Fmt(1, "ProcessSendTable: RecvTable_RecvClassInfos failed.\n");
    return false;
}

// @decomp va=0x140463010 symbol=Sys_SpawnThread status=cleaned name=sub_140463010 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Sys_SpawnThread(void* fn, void* arg, void* sa)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = MemAlloc_Init();
    ThreadStartParams* p = (ThreadStartParams*)g_pMemAlloc->vtbl->Alloc(g_pMemAlloc, sizeof(ThreadStartParams));
    if (p)
    {
        p->fn = fn;
        p->arg = arg;
    }
    u32 tid;
    return CreateThread(nullptr, (size_t)sa, ThreadTrampoline, p, 0x10000, &tid);
}

// @decomp va=0x140458cc0 symbol=Lookup_ResolveStub status=cleaned name=sub_140458cc0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Lookup_ResolveStub(const void* obj, s32* outFlag, void** outPtr)
{
    *outFlag = 1;
    typedef u32 (__fastcall *HashFn)(const void*);
    HashFn fn = (((u64)obj & 3) != 0) ? (HashFn)&g_VtblTargetB : (HashFn)&g_VtblTargetA;
    u32 key = fn(obj);
    u64 hash;
    Lookup_GetHash(&hash, obj);
    LookupItem* item = Lookup_Find(nullptr, &key, &hash);
    if (!item)
        return false;
    *outPtr = (item->m_nType == 1) ? &g_StubResA : &g_StubResB;
    return true;
}

// @decomp va=0x140474700 symbol=KV_AddNextNumericSubKey status=cleaned name=sub_140474700 subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* KV_AddNextNumericSubKey(KeyValues* kv)
{
    s32 maxId = 1;
    for (KeyValues* sub = kv->m_pSub; sub; sub = sub->m_pPeer)
    {
        const char* name = KV_GetName(sub);
        s32 val = atoi(name);
        if (maxId <= val)
            maxId = val + 1;
    }
    char buf[12];
    V_snprintf(buf, 12, "%d", maxId);
    return KV_FindOrCreateChild(kv, buf);
}

// @decomp va=0x140461230 symbol=MemAlloc_ReallocAligned16 status=cleaned name=sub_140461230 subsys=engine_core
extern "C" DECOMP_NOINLINE void* MemAlloc_ReallocAligned16(void* ptr, size_t newSize)
{
    if (((u64)ptr & 0xf) != 0)
        return nullptr;
    if (!ptr)
        return MemAlloc_Aligned(newSize, 0x10);
    void* raw = *((void**)((u64)ptr & ~7ULL) - 1);
    size_t offset = (u8*)ptr - (u8*)raw;
    if (!g_pMemAlloc)
        g_pMemAlloc = MemAlloc_Init();
    size_t oldSize = g_pMemAlloc->vtbl->GetSize(g_pMemAlloc, raw);
    if (oldSize >= offset + newSize)
        return ptr;
    void* newPtr = MemAlloc_Aligned(newSize, 0x10);
    memcpy(newPtr, ptr, oldSize - offset);
    if (!g_pMemAlloc)
        g_pMemAlloc = MemAlloc_Init();
    g_pMemAlloc->vtbl->Free(g_pMemAlloc, raw);
    return newPtr;
}

// @decomp va=0x140452b90 symbol=Material_CompareSortKeys status=cleaned name=sub_140452b90 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 Material_CompareSortKeys(SortItem* a, SortItem* b)
{
    u8 sa = a->m_pMat->vtbl->IsSpecial(a->m_pMat);
    u8 sb = b->m_pMat->vtbl->IsSpecial(b->m_pMat);
    if (sa != sb)
        return b->m_pMat->vtbl->IsSpecial(b->m_pMat);
    if (a->m_pMat != b->m_pMat)
        return a->m_pMat > b->m_pMat;
    if (a->m_nPriority != b->m_nPriority)
        return a->m_nPriority > b->m_nPriority;
    SortSubB* b1 = a->m_pB;
    SortSubB* b2 = b->m_pB;
    if (b1->f58 != b2->f58)
        return b1->f58 > b2->f58;
    SortSubA* a1 = a->m_pA;
    SortSubA* a2 = b->m_pA;
    if (a1->f00 != a2->f00)
        return a1->f00 > a2->f00;
    if (a1->f18 != a2->f18)
        return a1->f18 > a2->f18;
    if (a1->f38 != a2->f38)
        return a1->f38 > a2->f38;
    bool h1 = b1->f50 != 0;
    bool h2 = b2->f50 != 0;
    return h1 != h2 ? h1 : 0;
}
} // namespace ag_u0

// --- Merged from engine_ops_ltcg_fpprecise_3.cpp ---
namespace ag_u1 {
// Source Engine: Engine core KeyValues variable lookup, radial falloff weight, and MD5 update helpers (LTCG, /fp:precise).


extern "C"
{
    struct KeyValues;
    extern u8* __fastcall KV_FindGlobalVar(const char* name);                               // 0x140276500
    extern const char* __fastcall KV_GetString(KeyValues* kv, const char* key, const char* defVal);

    struct HashCtx
    {
        u8 pad00[0x10];
        u32 m_nBitsLo;          // +0x10
        u32 m_nBitsHi;          // +0x14
        u8 m_buf[0x40];         // +0x18
    };
    extern void* __cdecl memcpy(void* dst, const void* src, size_t n);                      // 0x14119e100
    extern void __fastcall Hash_Transform(HashCtx* ctx, const u8* buf);                     // 0x14046e150
}

// @decomp va=0x140278190 symbol=KV_FindVarValue status=cleaned name=sub_140278190 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* KV_FindVarValue(KeyValues* primary, KeyValues* fallback, const char* varName, bool useGlobal)
{
    if (useGlobal)
    {
        u8* g = KV_FindGlobalVar(varName);
        if (g)
            return (const char*)(g + 0x80);
    }
    KeyValues* found = ::KeyValueTree::FindKey<KeyValues>(primary, "vars", false);
    if (found)
        found = ::KeyValueTree::FindKey<KeyValues>(found, varName, false);
    if (!found && fallback)
    {
        found = ::KeyValueTree::FindKey<KeyValues>(fallback, "vars", false);
        if (found)
            found = ::KeyValueTree::FindKey<KeyValues>(found, varName, false);
    }
    if (!found)
        return nullptr;
    return KV_GetString(found, nullptr, "");
}

// @decomp va=0x1402b3f50 symbol=CalcFalloffWeight status=cleaned name=sub_1402b3f50 subsys=engine_core
extern "C" DECOMP_NOINLINE f32 CalcFalloffWeight(const f32* pos, f32 scale)
{
    f32 dx = pos[0] - 10.0f;
    f32 dy = pos[1];
    f32 radius = scale * 40.000003814697266f;
    f32 dist = sqrtf(dy * dy + dx * dx);
    if (dist > radius)
        return 0.0f;
    f32 t = 1.0f - (radius - dist) / (radius * 0.6000000238418579f);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

// @decomp va=0x14046e940 symbol=Hash_Update status=cleaned name=sub_14046e940 subsys=engine_core
extern "C" DECOMP_NOINLINE void Hash_Update(HashCtx* ctx, const u8* data, u32 len)
{
    u32 t = ctx->m_nBitsLo;
    ctx->m_nBitsLo = t + (len << 3);
    if (ctx->m_nBitsLo < t)
        ++ctx->m_nBitsHi;
    ctx->m_nBitsHi += (len >> 29);
    u32 idx = (t >> 3) & 0x3f;
    if (idx)
    {
        u8* p = (u8*)ctx + idx + 0x18;
        u32 partLen = 0x40 - idx;
        if (len < partLen)
        {
            memcpy(p, data, len);
            return;
        }
        memcpy(p, data, partLen);
        Hash_Transform(ctx, ctx->m_buf);
        data += partLen;
        len -= partLen;
    }
    while (len >= 0x40)
    {
        memcpy(ctx->m_buf, data, 0x40);
        Hash_Transform(ctx, ctx->m_buf);
        data += 0x40;
        len -= 0x40;
    }
    memcpy(ctx->m_buf, data, len);
}
} // namespace ag_u1
