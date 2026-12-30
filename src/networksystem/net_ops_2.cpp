// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

// --- Merged from net_ops_7.cpp ---
namespace ag_u0 {
// Source Engine: Network string validation, slot validity, and hash table lookup helpers.

struct NetArrayHeader
{
    u8 pad00[0x08];
    void* entries; // +0x08
    u8 pad10[0x10];
    s32 count;     // +0x20
};

struct NetSlotOwner
{
    u8 pad00[0x08];
    u8* fallback;        // +0x08
    NetArrayHeader* arr; // +0x10
};

struct NetHashBucket
{
    u16 base;     // +0x00
    u16 size;     // +0x02
    u8 mul;       // +0x04
    u8 add;       // +0x05
    u8 pad06[12]; // stride 0x12
};

struct NetHashEntry
{
    u8 b0;        // +0x00
    u8 b1;        // +0x01
    u8 pad02[4];
    u16 tag;      // +0x06
};

struct NetHashTable
{
    u8 pad00[0x30];
    NetHashBucket* buckets; // +0x30
    NetHashEntry* entries;  // +0x38
    u8 pad40[0x0e];
    u16 bucketCount;        // +0x4e
};

struct NetHashCtx
{
    NetHashTable** tablePtr; // +0x00
    u8 pad08[4];
    u16 bucketIdx;           // +0x0c
    u16 bucketIdxCheck;      // +0x0e
};

// @decomp va=0x14035df40 symbol=Net_IsNumericString status=cleaned name=sub_14035df40 subsys=network
extern "C" DECOMP_NOINLINE bool Net_IsNumericString(const char* str)
{
    char c = *str;
    if (!c)
        return false;
    const char* p = str;
    while (c)
    {
        if ((u8)(c - '0') > 9 && c != '.' && (p != str || (c != '+' && c != '-')))
            return false;
        c = *++p;
    }
    return true;
}

// @decomp va=0x14033db80 symbol=Net_IsSlotValid status=cleaned name=sub_14033db80 subsys=network
extern "C" DECOMP_NOINLINE bool Net_IsSlotValid(NetSlotOwner* self, s32 idx)
{
    if (idx < 0)
        return false;
    NetArrayHeader* arr = self->arr;
    if (!arr)
        return idx < *(s32*)(self->fallback + 0xc0);
    if (idx >= arr->count)
        return false;
    return *(void**)((u8*)arr->entries + (s64)idx * 24 + 8) != nullptr;
}

// @decomp va=0x140301960 symbol=Net_HashLookupEntry status=cleaned name=sub_140301960 subsys=network
extern "C" DECOMP_NOINLINE s32 Net_HashLookupEntry(NetHashCtx* ctx, const char* key, u8 seed, u8 tagByte)
{
    NetHashTable* tbl = *ctx->tablePtr;
    if (ctx->bucketIdxCheck >= tbl->bucketCount)
        return -1;
    NetHashBucket* b = &tbl->buckets[ctx->bucketIdx];
    if (!b->size)
        return -1;
    u32 h = seed;
    while (*key)
    {
        h = (b->mul * h + b->add + *key++) ^ (h >> 20);
    }
    u32 slot = (b->size - 1) & h;
    NetHashEntry* e = &tbl->entries[b->base + slot];
    if (e->tag != (u16)(h >> 4))
        return -1;
    if (e->b0 != tagByte || e->b1 != seed)
        return -1;
    return (s32)slot;
}
} // namespace ag_u0

// --- Merged from net_ops_8.cpp ---
namespace ag_u1 {
// Source Engine: Network serialization, slot sync, HTTP request lifecycle, Origin region/token, and SIMD helpers.

// Shared engine allocator interface (0x14d40b538 / 0x140462930).
struct IMemAllocVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(void* self, size_t n); // +0x08
    void* pad10[3];
    void  (__fastcall* Free)(void* self, void* p);   // +0x28
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern "C" IMemAlloc* __fastcall GetMemAlloc(void); // 0x140462930

// =============================================================================
// 0x1402fc5b0 Net_PackTimeSeed
// =============================================================================
struct SeedObj
{
    u8 pad00[0x98];
    f32 time; // +0x98
};

struct HashOut3
{
    u32 a;
    u32 b;
    u32 c;
};


struct StageFrame
{
    u32 start[3];
    HashOut3 seed;
    u64 cursor;
    byte pad20[0x1598 - 0x20];
    u32 count;
    byte pad159c[0x38a4 - 0x159c];
    u32 indices[2];
    byte pad38ac[0x3dac - 0x38ac];
    u32 limit;
    byte pad3db0[0x64b0 - 0x3db0];
};
static_assert(sizeof(StageFrame) == 0x64b0, "Frame storage");

struct SeedState
{
    struct Methods
    {
        void* slots[14];
        void (*Update)(const void*, const SeedObj*, SeedState*, void*);
    }* methods;
    byte pad08[0x10];
    StageFrame* frame;
    byte pad20[0x18];
    u64 base;
    byte pad40[9];
    bool dirty;
    byte pad4a[0x16];
    byte payload[1];
};
extern "C" const byte g_StageMethods_141300AD0[];

static FORCEINLINE void PackTimeSeed(const SeedObj* obj, const SeedState* state, HashOut3* out)
{
    u64 ticks = (u64)(obj->time * 1000.0f);
    u64 h = ticks * 0x7a13f07499d0a92dull + state->base;
    out->a = (u32)(((h >> 43) & 0xfffffu) | ((h << 20) & 0xf00000u)) + 0x2bd84418u;
    out->b = (u32)(((h >> 12) & 0xffffu) | ((h << 8) & 0xf0000u)) + 0x61cc1b32u;
    out->c = (u32)(((h >> 28) & 0x7fffu) | ((h << 11) & 0x78000u)) + 0x1cb794a6u;
}

// @decomp va=0x1402fd5d0 symbol=Net_UpdateStageFrame status=cleaned name=sub_1402fd5d0 subsys=network
extern "C" DECOMP_NOINLINE void Net_UpdateStageFrame(const SeedObj* obj, SeedState* state)
{
    if (!state->methods->Update)
        return;
    StageFrame frame;
    frame.indices[0] = frame.indices[1] = 0;
    frame.limit = 0;
    frame.start[0] = 0;
    frame.start[1] = 0;
    frame.start[2] = 0;
    PackTimeSeed(obj, state, &frame.seed);
    frame.cursor = 0;
    frame.count = 0;
    // The frame is valid only for this callback.
    state->frame = &frame;
    state->methods->Update(g_StageMethods_141300AD0, obj, state, state->payload);
    state->dirty = false;
}

// @decomp va=0x1402fc5b0 symbol=Net_PackTimeSeed status=cleaned name=Net_PackTimeSeed subsys=network
extern "C" DECOMP_NOINLINE void Net_PackTimeSeed(const SeedObj* obj, const SeedState* state, HashOut3* out)
{
    PackTimeSeed(obj, state, out);
}

// =============================================================================
// 0x1402fe280 Net_SyncSlot
// =============================================================================
struct StageItem { u16 key; u8 pad02[0x1e]; };
struct SyncSlotItem
{
    u8  pad00[0x10];
    u16 tag;    // +0x10
    u16 pad12;
    u16 count;  // +0x14
    u16 offset; // +0x16

    FORCEINLINE const StageItem* Items() const
    {
        const u64* base = reinterpret_cast<const u64*>(this) + (size_t(offset) + 3);
        return reinterpret_cast<const StageItem*>(base);
    }
};

struct SyncSlotTable
{
    u8 pad00[0x235e0];
    void* handles[13];          // +0x235e0
    SyncSlotItem* items[2][13]; // +0x23648
};

extern SyncSlotTable g_SyncSlots; // 0x14c01bb80
extern "C" void __fastcall SyncSlot_Prepare_1402FD9A0(u16 idx, u8 flag); // 0x1402fd9a0
extern "C" __declspec(dllimport) u32 __stdcall SyncSlot_Query(u16 idx, u8 flag); // 0x14c119af8
extern "C" __declspec(dllimport) void __stdcall SyncSlot_Apply(void* handle, u32 cmd, u32 val); // 0x14c119b00

extern "C" void RefreshSurfaceSizes_1402FDF80();
extern "C" void FinishUIStage_1402FDA10(u16);
extern "C" void __fastcall ProcessStageRange_1402FDB60(u16 tag, const StageItem* items, u32 start, u32 end);

// @decomp va=0x1402fe1c0 symbol=Net_SyncSlotFull status=cleaned name=Net_SyncSlotFull subsys=network
extern "C" DECOMP_NOINLINE void Net_SyncSlotFull(u16 idx, u8 flag)
{
    SyncSlot_Prepare_1402FD9A0(idx, flag);
    SyncSlotItem* item = g_SyncSlots.items[flag & 1][idx];
    RefreshSurfaceSizes_1402FDF80();
    if (item->count != 0)
    {
        u32 val = SyncSlot_Query(idx, flag);
        SyncSlot_Apply(g_SyncSlots.handles[idx], 11, val);
        const StageItem* data = item->Items();
        ProcessStageRange_1402FDB60(idx, data, 0, item->count);
    }
    FinishUIStage_1402FDA10(idx);
}

// @decomp va=0x1402fe280 symbol=Net_SyncSlot status=cleaned name=Net_SyncSlot subsys=network
extern "C" DECOMP_NOINLINE void Net_SyncSlot(u16 idx, u8 flag)
{
    SyncSlot_Prepare_1402FD9A0(idx, flag);
    SyncSlotItem* item = g_SyncSlots.items[flag & 1][idx];
    if (item->count != 0)
    {
        u32 val = SyncSlot_Query(idx, flag);
        SyncSlot_Apply(g_SyncSlots.handles[idx], 11, val);
    }
}

// @decomp va=0x1402fe310 symbol=ProcessStageKey_1402FE310 status=cleaned name=sub_1402fe310 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall ProcessStageKey_1402FE310(const SyncSlotItem* self, u32 key)
{
    u16 count = self->count;
    if (!count)
        return;
    const StageItem* items = self->Items();
    u32 lo = 0;
    while (items[lo].key < key)
    {
        ++lo;
        if (lo == count)
            return;
    }
    u32 hi = lo;
    if (items[lo].key != key)
        return;
    do
    {
        ++hi;
    } while (hi != count && items[hi].key == key);
    if (lo != hi)
        ProcessStageRange_1402FDB60(self->tag, items, lo, hi);
}

// =============================================================================
// 0x1402ff710 SimdBatch_Run
// =============================================================================
struct BatchRunOut
{
    u8 pad00[0x04];
    s32 mode;       // +0x04
    u8 pad08[0x88];
};

extern "C" void* __fastcall SimdBatch_Build(void* src, const __m128* cfg, BatchRunOut* out); // 0x1402ff270
extern "C" s32 __fastcall SimdBatch_Transform(const void* a, void* b, void* built, void* dst, void* fn); // 0x1402fef50
extern "C" void __fastcall SimdBatch_DefaultCheck(void); // 0x1402fe870

// @decomp va=0x1402ff710 symbol=SimdBatch_Run status=cleaned name=SimdBatch_Run subsys=network
extern "C" DECOMP_NOINLINE s32 SimdBatch_Run(const u8* self, void* dst, void* src, void* out)
{
    __m128 cfg[2];
    cfg[0] = _mm_set_ps(1.0f, 1.0f, 0.0f, 0.0f);
    cfg[1] = _mm_set_ps(0.0f, 1.0f, 1.0f, 0.0f);
    BatchRunOut buf;
    buf.mode = 12;
    void* built = SimdBatch_Build(src, cfg, &buf);
    if (!built)
        return 2;
    return SimdBatch_Transform(self + 0x10, dst, built, out, reinterpret_cast<void*>(&SimdBatch_DefaultCheck));
}

// =============================================================================
// 0x140300cc0 SimdLookup_ComputeLen
// =============================================================================
struct SimdRow96
{
    u8 pad00[0x10];
    __m128 a; // +0x10
    __m128 b; // +0x20
    u8 pad30[0x30];
}; // size 0x60

struct SimdLookupSub
{
    u8 pad00[0x10];
    const u8* hdr;   // +0x10
    SimdRow96* rows; // +0x18
};

struct SimdLookupOwner
{
    u8 pad00[0x58];
    SimdLookupSub* sub; // +0x58
};

extern "C" u32 __fastcall SimdLookup_Index(SimdLookupSub* sub, const __m128i* px, const __m128i* py); // 0x1402ffeb0

// @decomp va=0x140300cc0 symbol=SimdLookup_ComputeLen status=cleaned name=SimdLookup_ComputeLen subsys=network
extern "C" DECOMP_NOINLINE void SimdLookup_ComputeLen(SimdLookupOwner* self, const __m128i* coords, __m128i* outX, __m128i* outY)
{
    __m128i vy = _mm_shuffle_epi32(*coords, 0x55);
    __m128i vx = _mm_shuffle_epi32(*coords, 0x00);
    SimdLookupSub* sub = self->sub;
    u32 idx = SimdLookup_Index(sub, &vx, &vy);
    u32 maxIdx = *(const u16*)(sub->hdr + 4);
    u32 useIdx = (idx != maxIdx) ? idx : 0;
    const SimdRow96* r = &sub->rows[useIdx];
    __m128 a2 = _mm_mul_ps(r->a, r->a);
    __m128 b2 = _mm_mul_ps(r->b, r->b);
    __m128 sum = _mm_add_ps(_mm_unpackhi_ps(a2, b2), _mm_unpacklo_ps(a2, b2));
    sum = _mm_add_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sum), 0x4e)), sum);
    __m128 len = _mm_sqrt_ps(sum);
    *outX = _mm_shuffle_epi32(_mm_castps_si128(len), 0x00);
    *outY = _mm_shuffle_epi32(_mm_castps_si128(len), 0x55);
}

// =============================================================================
// 0x140302e60 NetChan_TrySendMessage
// =============================================================================
struct NetChanQueue
{
    u8 pad00[0x34];
    s32 relEnd;    // +0x34
    s32 relStart;  // +0x38
    u8 pad3C[0x30];
    s32 unEnd;     // +0x6c
    s32 unStart;   // +0x70
};

struct NetMsgVtbl
{
    u8 pad00[0x30];
    bool (__fastcall* IsReliable)(void* self); // +0x30
    u8 pad38[0x28];
    s32 (__fastcall* GetSize)(void* self);     // +0x60
};

struct NetMsgObj
{
    NetMsgVtbl* vtbl;
};

struct NetChanOwner
{
    u8 pad00[0x3a0];
    NetChanQueue* pChan; // +0x3a0
};

extern "C" bool __fastcall NetChan_SendMessage(NetChanQueue* chan, NetMsgObj* msg, u8 bReliable, u8 bVoice); // 0x1402632e0

// @decomp va=0x140302e60 symbol=NetChan_TrySendMessage status=cleaned name=NetChan_TrySendMessage subsys=network
extern "C" DECOMP_NOINLINE bool NetChan_TrySendMessage(NetChanOwner* self, NetMsgObj* msg, u8 bReliable, u8 bVoice)
{
    if (!self->pChan)
        return true;
    bool useReliable = msg->vtbl->IsReliable(msg) || bReliable;
    s32 size = msg->vtbl->GetSize(msg);
    NetChanQueue* chan = self->pChan;
    s32* pEnd = useReliable ? &chan->relEnd : &chan->unEnd;
    s32* pStart = useReliable ? &chan->relStart : &chan->unStart;
    if ((*pEnd - *pStart) >> 3 < size)
        return false;
    return NetChan_SendMessage(chan, msg, bReliable, bVoice);
}

// =============================================================================
// 0x14032f4f0 RefreshServerTokenComplete
// =============================================================================
struct HttpResp_Tok
{
    u8 pad00[0x08];
    s32 statusCode; // +0x08
    u8 pad0C[0x14];
    void* body;     // +0x20
};

struct HttpReqWrap_Tok
{
    u8 pad00[0x08];
    HttpResp_Tok* resp; // +0x08
};

struct ConVarTok
{
    u8 pad00[0x6c];
    s32 intVal; // +0x6c
};

struct TokFailFlags
{
    u8 a; // +0x00 (0x1634f1692)
    u8 b; // +0x01 (0x1634f1693)
};

extern u8 g_TokPending;           // 0x1634f169e
extern s32 g_TokTTL;              // 0x1634f16d8
extern char g_TokBuf[];           // 0x1634f31d8
extern f64 g_TokTimestamp;        // 0x1634f16d0
extern ConVarTok* g_pTokCvar;     // 0x141871b78
extern s32 g_TokState;            // 0x141809ddc
extern TokFailFlags g_TokFailFlags; // 0x1634f1692
extern "C" bool __fastcall Token_Parse(void* body, char* outBuf, s32* outTTL); // 0x14032f300
extern "C" void __fastcall Token_OnSuccess(void); // 0x1402d6490
extern "C" f64 __fastcall Plat_FloatTime(void); // 0x140466c00
extern "C" void __fastcall Token_OnError(const char* locToken); // 0x1403306e0

// @decomp va=0x14032f4f0 symbol=RefreshServerTokenComplete status=cleaned name=RefreshServerTokenComplete subsys=network
extern "C" DECOMP_NOINLINE bool RefreshServerTokenComplete(HttpReqWrap_Tok* req)
{
    g_TokPending = 0;
    HttpResp_Tok* resp = req->resp;
    if (resp->statusCode == 200 && Token_Parse(resp->body, g_TokBuf, &g_TokTTL))
    {
        Token_OnSuccess();
        if (g_pTokCvar->intVal)
        {
            g_TokTimestamp = Plat_FloatTime();
            if (g_TokTTL > 1200)
                g_TokTTL -= 600;
            else
                g_TokTTL /= 2;
        }
        return true;
    }

    if (g_TokState == 3)
    {
        g_TokFailFlags.a = 0;
        g_TokFailFlags.b = 1;
    }
    else
    {
        Token_OnError("#ORIGIN_REFRESH_TOKEN_FAILURE");
    }
    return true;
}

// =============================================================================
// 0x14032f840 HttpReqNode_Destroy
// =============================================================================
struct HttpReqNode
{
    void* pMgr;  // +0x00
    void* pBuf;  // +0x08
    void* pConn; // +0x10
};

extern "C" void __fastcall Http_CancelConn(void* mgr, void* buf, void* conn, s32 a, s32 timeout); // 0x1410a3a80

// @decomp va=0x14032f840 symbol=HttpReqNode_Destroy status=cleaned name=HttpReqNode_Destroy subsys=network
extern "C" DECOMP_NOINLINE void* HttpReqNode_Destroy(HttpReqNode* node)
{
    if (node)
    {
        if (node->pConn)
            Http_CancelConn(node->pMgr, node->pBuf, node->pConn, 0, 10000);
        void* buf = node->pBuf;
        if (!g_pMemAlloc)
            g_pMemAlloc = GetMemAlloc();
        g_pMemAlloc->vtbl->Free(g_pMemAlloc, buf);
        if (!g_pMemAlloc)
            g_pMemAlloc = GetMemAlloc();
        g_pMemAlloc->vtbl->Free(g_pMemAlloc, node);
    }
    return nullptr;
}

// =============================================================================
// 0x14032fac0 Origin_UpdateRegion
// =============================================================================
extern u8 g_OriginInit;       // 0x1634f1690
extern s32 g_OriginBusy;      // 0x1634f16a8
extern u8 g_OriginFlagA;      // 0x1634f1699
extern u8 g_OriginFlagB;      // 0x1634f169a
extern u8 g_OriginDirty;      // 0x1634f3f9d
extern char g_OriginRegion[]; // 0x1634f3fa4
extern u8 g_OriginTerm;       // 0x1634f40a3
extern "C" void __fastcall Origin_Cb(void); // 0x14032ede0
extern "C" void __fastcall Origin_Reg(s32 id, void* cb, u8* flag); // 0x1410a2ee0
extern "C" void __cdecl CRT_strncpy(char* dst, const char* src, size_t maxLen); // 0x1411bd6d0

// @decomp va=0x14032fac0 symbol=Origin_UpdateRegion status=cleaned name=Origin_UpdateRegion subsys=network
extern "C" DECOMP_NOINLINE void Origin_UpdateRegion(const char* region)
{
    if (!g_OriginInit || g_OriginBusy)
        return;

    Origin_Reg(2, reinterpret_cast<void*>(&Origin_Cb), &g_OriginFlagA);
    Origin_Reg(3, reinterpret_cast<void*>(&Origin_Cb), &g_OriginFlagB);
    if (strcmp(g_OriginRegion, region) != 0)
    {
        g_OriginDirty = 1;
        CRT_strncpy(g_OriginRegion, region, 0x100);
        g_OriginTerm = 0;
    }
}

// =============================================================================
// 0x140357050 SVC_CrosshairAngle_ToString
// =============================================================================
struct CrosshairAngleVtbl
{
    u8 pad00[0x48];
    const char* (__fastcall* GetName)(void* self); // +0x48
};

struct SVC_CrosshairAngle
{
    CrosshairAngleVtbl* vtbl;
    u8 pad08[0x18];
    f32 x; // +0x20
    f32 y; // +0x24
    f32 z; // +0x28
};

extern char g_MsgFormatBuf[]; // 0x16710fc10
extern "C" void __cdecl V_snprintf(char* dest, s32 destLen, const char* fmt, ...); // 0x14047cbe0

// @decomp va=0x140357050 symbol=SVC_CrosshairAngle_ToString status=cleaned name=SVC_CrosshairAngle__ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_CrosshairAngle_ToString(SVC_CrosshairAngle* self)
{
    f64 z = (f64)self->z;
    f64 y = (f64)self->y;
    f64 x = (f64)self->x;
    const char* name = self->vtbl->GetName(self);
    V_snprintf(g_MsgFormatBuf, 0x1000, "%s: (%.1f %.1f %.1f)", name, x, y, z);
    return g_MsgFormatBuf;
}
} // namespace ag_u1

// --- Merged from net_ops_9.cpp ---
namespace ag_u2 {
// Source Engine: Network server queries, persistence field accessors, client state, registry, and event trace helpers.

extern "C" void __fastcall Engine_FreeSized(void* ptr, size_t size); // 0x14117fcf0

// =============================================================================
// 0x1403456e0 sprintf_s<256>
// =============================================================================
// @decomp va=0x1403456e0 symbol=sprintf_s_256 status=cleaned name=sprintf_s<256> subsys=network
extern "C" DECOMP_NOINLINE s32 sprintf_s_256(char* dst, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    s32 n = vsprintf_s(dst, 256, fmt, args);
    va_end(args);
    return n;
}

// =============================================================================
// 0x140302b80 NetLag_GetWindow
// =============================================================================
struct NetLagObj
{
    u8 pad00[0x334];
    s32 windowTicks; // +0x334
    u8 pad338[0x40];
    f32 windowTime;  // +0x378
};

extern f32 g_NetTickInterval;

// @decomp va=0x140302b80 symbol=NetLag_GetWindow status=cleaned name=sub_140302b80 subsys=network
extern "C" DECOMP_NOINLINE f32 __fastcall NetLag_GetWindow(const NetLagObj* self, s32 curTick)
{
    s32 winTicks = self->windowTicks;
    if (!winTicks)
        return 0.0f;
    f32 t = self->windowTime;
    s32 startTick = (s32)((t / g_NetTickInterval) + 0.5f);
    if (curTick - startTick < winTicks)
        return 0.0f;
    return t;
}

// =============================================================================
// 0x1402d6cb0 Span_ApproxEqual
// =============================================================================
struct SpanRange
{
    u8 pad00[0x2c];
    s32 start; // +0x2c
    s32 end;   // +0x30
};

struct ConVarIntSpan
{
    u8 pad00[0x6c];
    s32 tol; // +0x6c
};

extern ConVarIntSpan* g_pSpanTolCvar;

// @decomp va=0x1402d6cb0 symbol=Span_ApproxEqual status=cleaned name=sub_1402d6cb0 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall Span_ApproxEqual(const SpanRange* a, const SpanRange* b)
{
    s32 lenA = a->end - a->start;
    s32 lenB = b->end - b->start;
    if (lenA == lenB)
        return true;
    if (abs(lenA - lenB) <= g_pSpanTolCvar->tol && a->start <= b->start && a->end <= b->end)
        return true;
    return false;
}

// =============================================================================
// 0x1403066d0 CClient::vfunc_3
// =============================================================================
struct SignonMsg
{
    u8 pad00[0x20];
    s32 state;      // +0x20
    s32 spawncount; // +0x24
};

struct CClientServerRef
{
    u8 pad00[0x3b8];
    s32 spawncount; // +0x3b8
};

struct CClientObj3
{
    u8 pad00[0x368];
    CClientServerRef* server; // +0x368
    u8 pad370[0x38];
    s32 maxState;             // +0x3a8
};

extern "C" void __fastcall CClient_Reconnect(u8* base); // 0x140303580
extern "C" bool __fastcall CClient_SetSignonState(u8* base, s32 state); // 0x1403032d0

// @decomp va=0x1403066d0 symbol=CClient_vfunc_3 status=cleaned name=CClient::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CClient_vfunc_3(CClientObj3* self, SignonMsg* msg)
{
    s32 state = msg->state;
    if (state == 9)
        return true;
    if (state > 2 && msg->spawncount != self->server->spawncount)
    {
        CClient_Reconnect(reinterpret_cast<u8*>(self) - 8);
        return true;
    }
    if (state > self->maxState)
    {
        CClient_Reconnect(reinterpret_cast<u8*>(self) - 8);
        return true;
    }
    return CClient_SetSignonState(reinterpret_cast<u8*>(self) - 8, state);
}

// =============================================================================
// 0x140315640 CVEngineServer::vfunc_143
// =============================================================================
struct SvClientSlot143
{
    u8 pad00[0x358];
    s32 userId; // +0x358
    u8 pad35c[0x4a164];
};

extern SvClientSlot143 g_SvClientSlots[];
extern "C" void __fastcall Client_DisconnectReason(SvClientSlot143* client, s32 reason); // 0x1403049c0

// @decomp va=0x140315640 symbol=CVEngineServer_vfunc_143 status=cleaned name=CVEngineServer::vfunc_143 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CVEngineServer_vfunc_143(void* self, s16 idx)
{
    (void)self;
    if ((u16)(idx - 1) >= 0x80u)
        Client_DisconnectReason(nullptr, 2);
    else
        Client_DisconnectReason(&g_SvClientSlots[idx - 1], 2);
}

// =============================================================================
// 0x1402cb480 CTextureListPanel::vfunc_37
// =============================================================================
extern void* g_TextureListPanelVtbl[];
extern void* g_pActiveTextureListPanel;
extern "C" void __fastcall Panel_Destroy(void* self); // 0x1404a4cd0

// @decomp va=0x1402cb480 symbol=CTextureListPanel_vfunc_37 status=cleaned name=CTextureListPanel::vfunc_37 subsys=network
extern "C" DECOMP_NOINLINE void* __fastcall CTextureListPanel_vfunc_37(void* self, u32 flags)
{
    g_pActiveTextureListPanel = nullptr;
    *reinterpret_cast<void***>(self) = g_TextureListPanelVtbl;
    Panel_Destroy(self);
    if (flags & 1)
        Engine_FreeSized(self, 0x430);
    return self;
}

// =============================================================================
// 0x140315d50 / 0x140315da0 / 0x140315e00 / 0x140315e50 CVEngineServer::vfunc_187..190
// =============================================================================
struct SvPersistenceClient
{
    u8 pad00[0x3b0];
    s32 signonState;  // +0x3b0
    u8 pad3b4[0x208];
    s32 persistState; // +0x5bc
    u8 pad5c0[0x56];
    u8 persistData[1];// +0x616
    u8 pad617[0x49ea9];
};

struct PersistenceFieldDesc
{
    size_t offset; // +0x00
    u8 pad08[0x18];
};

extern SvPersistenceClient g_SvPersistClients[];
extern PersistenceFieldDesc g_PersistFields[];

static __forceinline u8* GetPersistBase(s32 clientIdx)
{
    SvPersistenceClient* c = &g_SvPersistClients[clientIdx];
    if (!c)
        return nullptr;
    if (c->signonState < 2)
        return nullptr;
    if (c->persistState < 5)
        return nullptr;
    return c->persistData;
}

// @decomp va=0x140315d50 symbol=CVEngineServer_vfunc_187 status=cleaned name=CVEngineServer::vfunc_187 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CVEngineServer_vfunc_187(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return base[g_PersistFields[fieldIdx].offset] != 0;
}

// @decomp va=0x140315da0 symbol=CVEngineServer_vfunc_188 status=cleaned name=CVEngineServer::vfunc_188 subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall CVEngineServer_vfunc_188(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return *reinterpret_cast<s32*>(base + g_PersistFields[fieldIdx].offset);
}

// @decomp va=0x140315e00 symbol=CVEngineServer_vfunc_189 status=cleaned name=CVEngineServer::vfunc_189 subsys=network
extern "C" DECOMP_NOINLINE f32 __fastcall CVEngineServer_vfunc_189(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return *reinterpret_cast<f32*>(base + g_PersistFields[fieldIdx].offset);
}

// @decomp va=0x140315e50 symbol=CVEngineServer_vfunc_190 status=cleaned name=CVEngineServer::vfunc_190 subsys=network
extern "C" DECOMP_NOINLINE const char* __fastcall CVEngineServer_vfunc_190(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return reinterpret_cast<const char*>(base + g_PersistFields[fieldIdx].offset);
}

// =============================================================================
// 0x140353a20 CLC_AntiCheat::vfunc_5
// =============================================================================
struct CLC_AntiCheatObj
{
    u8 pad00[0x20];
    void* data; // +0x20
    u32 count;  // +0x28
};

extern "C" void __fastcall BFWrite_WriteUBitLong_AC(void* buf, u32 val, s32 bits); // 0x14046d090
extern "C" bool __fastcall BFWrite_WriteBytes_AC(void* buf, const void* data, size_t len); // 0x14046d130

// @decomp va=0x140353a20 symbol=CLC_AntiCheat_vfunc_5 status=cleaned name=CLC_AntiCheat::vfunc_5 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CLC_AntiCheat_vfunc_5(CLC_AntiCheatObj* self, void* buf)
{
    BFWrite_WriteUBitLong_AC(buf, (u16)self->count, 16);
    u64 count = self->count;
    return BFWrite_WriteBytes_AC(buf, self->data, count * sizeof(u64));
}

// =============================================================================
// 0x14030be60 AstGroup_VisitNet
// =============================================================================
struct AstNetNode
{
    s32 kind;                  // +0x00
    u8 pad04[0x6c];
    struct AstNetGroup* child; // +0x70
    u8 pad78[0x10];
};

struct AstNetGroup
{
    AstNetNode* items; // +0x00
    s32 count;         // +0x08
};

extern "C" void __fastcall AstNetGroup_Process(AstNetGroup* grp, void* ctx, s32 flag); // 0x14030bd30

// @decomp va=0x14030be60 symbol=AstGroup_VisitNet status=cleaned name=sub_14030be60 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall AstGroup_VisitNet(AstNetGroup* self, void* ctx)
{
    AstNetGroup_Process(self, ctx, 0);
    for (s32 i = 0; i < self->count; ++i)
    {
        AstNetNode* node = &self->items[i];
        if (node->kind == 10)
            AstGroup_VisitNet(node->child, ctx);
    }
}

// =============================================================================
// 0x14031cbd0 NetAuth_IsAdminOrOwner
// =============================================================================
struct AuthUserObj
{
    s32 valid;     // +0x00
    u8 pad04[0x498];
    char role[64]; // +0x49c
};

extern AuthUserObj* g_pAuthUser;

// @decomp va=0x14031cbd0 symbol=NetAuth_IsAdminOrOwner status=cleaned name=sub_14031cbd0 subsys=network
extern "C" DECOMP_NOINLINE bool NetAuth_IsAdminOrOwner(void)
{
    AuthUserObj* user = g_pAuthUser;
    const char* role = (user && user->valid) ? user->role : "";
    if (strcmp(role, "admin") == 0)
        return true;
    return strcmp(role, "owner") == 0;
}

// =============================================================================
// 0x1403453e0 CGameUIFuncs::GetButtonCodeForBind
// =============================================================================
struct IInputSystem
{
    void** vtable;
};

extern IInputSystem* g_pInputSystem;
extern "C" bool __fastcall Input_FindBind(const char* bind, s32* outKey, s32* outSlot, s32 player, s32 a, s32 b); // 0x140241900

// @decomp va=0x1403453e0 symbol=CGameUIFuncs_GetButtonCodeForBind status=cleaned name=CGameUIFuncs::GetButtonCodeForBind subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall CGameUIFuncs_GetButtonCodeForBind(void* self, const char* bind, s32 player)
{
    (void)self;
    s32 key, slot;
    if (bind && Input_FindBind(bind, &key, &slot, player, 0, -1))
    {
        typedef void* (__fastcall* GetKeyNameFn)(IInputSystem*, s32);
        typedef s32 (__fastcall* GetCodeFn)(IInputSystem*, void*);
        void* name = reinterpret_cast<GetKeyNameFn>(g_pInputSystem->vtable[0xc8 / 8])(g_pInputSystem, key);
        return reinterpret_cast<GetCodeFn>(g_pInputSystem->vtable[0xd0 / 8])(g_pInputSystem, name);
    }
    return 0;
}

// =============================================================================
// 0x140336600 CRegistry::ReadString
// =============================================================================
struct CRegistryObj
{
    u8 pad00[0x08];
    bool valid; // +0x08
    u8 pad09[0x07];
    void* hkey; // +0x10
};

extern char g_RegStrBuf[0x200];
extern "C" __declspec(dllimport) s32 __stdcall RegQueryValueExA_Imp(void* hkey, const char* name, void* reserved, u32* type, char* data, u32* cbData);

// @decomp va=0x140336600 symbol=CRegistry_ReadString status=cleaned name=CRegistry::ReadString subsys=network
extern "C" DECOMP_NOINLINE const char* __fastcall CRegistry_ReadString(CRegistryObj* self, const char* keyName, const char* defaultVal)
{
    g_RegStrBuf[0] = 0;
    u32 cbData = 0x200;
    if (!self->valid)
        return defaultVal;
    u32 type;
    if (RegQueryValueExA_Imp(self->hkey, keyName, nullptr, &type, g_RegStrBuf, &cbData) != 0)
        return defaultVal;
    if (type != 1)
        return defaultVal;
    return g_RegStrBuf;
}

// =============================================================================
// 0x140315770 CVEngineServer::vfunc_93
// =============================================================================
extern void* g_pPlaylistMgr93;
extern void* g_pActivePlaylist93;
extern "C" const char* __fastcall Playlist_GetVarString93(
    void* mgr, void* active, const char* key, bool defVal); // 0x140278190

// @decomp va=0x140315770 symbol=CVEngineServer_vfunc_93 status=cleaned name=CVEngineServer::vfunc_93 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CVEngineServer_vfunc_93(
    void* /*self*/, const char* key, bool defVal)
{
    if (g_pPlaylistMgr93)
    {
        const char* val = Playlist_GetVarString93(g_pPlaylistMgr93, g_pActivePlaylist93, key, defVal);
        if (val)
        {
            if (val[0] == '\0')
                return false;
            if (val[0] == '1')
                return true;
            return strcmp(val, "true") == 0;
        }
    }
    return defVal;
}

// =============================================================================
// 0x140310cd0 Server_SendClientUpdate
// =============================================================================
struct ClientObj310
{
    u8 pad00[0x3b0];
    s32 signonState; // +0x3b0
};

struct UpdateMsgInner310
{
    u8 pad00[0x04];
    s32 id;
};

struct UpdateMsg310
{
    u8 pad00[0x08];
    UpdateMsgInner310* inner;
};

struct SlotPair310
{
    s32 a;
    s32 b;
};

extern ClientObj310* g_pClients310[];
extern SlotPair310 g_ClientPairs310[];
extern UpdateMsg310* g_pUpdateMsg310;
extern "C" void __fastcall Client_SendUpdateA310(ClientObj310* c, UpdateMsg310* msg, s32 a, s32 b); // 0x140307270
extern "C" void __fastcall Client_SendUpdateB310(ClientObj310* c, s32 id); // 0x1403079f0

// @decomp va=0x140310cd0 symbol=Server_SendClientUpdate status=cleaned name=sub_140310cd0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall Server_SendClientUpdate(size_t idx)
{
    ClientObj310* c = g_pClients310[idx];
    if (c->signonState < 2)
        return;
    UpdateMsg310* msg = g_pUpdateMsg310;
    Client_SendUpdateA310(c, msg, g_ClientPairs310[idx].a, g_ClientPairs310[idx].b);
    Client_SendUpdateB310(c, msg->inner->id);
}

// =============================================================================
// 0x14034c2e0 EventTrace_StampSlot
// =============================================================================
struct EventSlot34c
{
    u64 timestamp;
    u8 pad08[0xd0];
};

extern CRITICAL_SECTION g_EventCS34c;
extern EventSlot34c g_EventSlots34c[];
extern "C" u32 __fastcall Plat_MSTime34c(void); // 0x140466c70

// @decomp va=0x14034c2e0 symbol=EventTrace_StampSlot status=cleaned name=sub_14034c2e0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall EventTrace_StampSlot(s32 idx)
{
    u64 t = Plat_MSTime34c();
    EnterCriticalSection(&g_EventCS34c);
    g_EventSlots34c[idx].timestamp = t;
    LeaveCriticalSection(&g_EventCS34c);
}
} // namespace ag_u2
