// Source Engine: Network serialization, slot sync, HTTP request lifecycle, Origin region/token, and SIMD helpers.
#include "tier0/platform.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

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

struct SeedState
{
    u8 pad00[0x38];
    u64 base; // +0x38
};

struct HashOut3
{
    u32 a;
    u32 b;
    u32 c;
};

// @decomp va=0x1402fc5b0 symbol=Net_PackTimeSeed status=cleaned name=Net_PackTimeSeed subsys=network
extern "C" DECOMP_NOINLINE void Net_PackTimeSeed(const SeedObj* obj, const SeedState* state, HashOut3* out)
{
    u64 ticks = (u64)(obj->time * 1000.0f);
    u64 h = ticks * 0x7a13f07499d0a92dull + state->base;
    out->a = (u32)(((h >> 43) & 0xfffffu) | ((h << 20) & 0xf00000u)) + 0x2bd84418u;
    out->b = (u32)(((h >> 12) & 0xffffu) | ((h << 8) & 0xf0000u)) + 0x61cc1b32u;
    out->c = (u32)(((h >> 28) & 0x7fffu) | ((h << 11) & 0x78000u)) + 0x1cb794a6u;
}

// =============================================================================
// 0x1402fe280 Net_SyncSlot
// =============================================================================
struct SyncSlotItem
{
    u8 pad00[0x14];
    u16 count; // +0x14
};

struct SyncSlotTable
{
    u8 pad00[0x235e0];
    void* handles[13];          // +0x235e0
    SyncSlotItem* items[2][13]; // +0x23648
};

extern SyncSlotTable g_SyncSlots; // 0x14c01bb80
extern "C" void __fastcall SyncSlot_Prepare(u16 idx, u8 flag); // 0x1402fd9a0
extern "C" __declspec(dllimport) u32 __stdcall SyncSlot_Query(u16 idx, u8 flag); // 0x14c119af8
extern "C" __declspec(dllimport) void __stdcall SyncSlot_Apply(void* handle, u32 cmd, u32 val); // 0x14c119b00

// @decomp va=0x1402fe280 symbol=Net_SyncSlot status=cleaned name=Net_SyncSlot subsys=network
extern "C" DECOMP_NOINLINE void Net_SyncSlot(u16 idx, u8 flag)
{
    SyncSlot_Prepare(idx, flag);
    SyncSlotItem* item = g_SyncSlots.items[flag & 1][idx];
    if (item->count != 0)
    {
        u32 val = SyncSlot_Query(idx, flag);
        SyncSlot_Apply(g_SyncSlots.handles[idx], 11, val);
    }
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
