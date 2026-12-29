// Source Engine: Engine core COM query and Origin checkout helpers.
#include "tier0/platform.h"
#include <windows.h>
#include <string.h>

struct ConVarIntB3 { u8 pad00[0x6c]; s32 value; };

// =============================================================================
// 0x1402a4510 - MonitorDeviceChanges::QueryInterface
// =============================================================================
struct ComGuid { u64 lo; u64 hi; };
extern const ComGuid g_IID_IUnknown2a4; // 0x1412ecc90
extern const ComGuid g_IID_Monitor2a4;  // 0x14133c240

// @decomp va=0x1402a4510 symbol=MonitorDeviceChanges_QueryInterface status=cleaned name=MonitorDeviceChanges::QueryInterface subsys=engine_core
extern "C" DECOMP_NOINLINE HRESULT __fastcall MonitorDeviceChanges_QueryInterface(
    void* self, const ComGuid* riid, void** ppv)
{
    if (IsEqualGUID(*(const GUID*)&g_IID_IUnknown2a4, *(const GUID*)riid) ||
        IsEqualGUID(*(const GUID*)&g_IID_Monitor2a4, *(const GUID*)riid))
    {
        typedef void (__fastcall* AddRefFn)(void*);
        (*(AddRefFn**)self)[0x08 / 8](self);
        *ppv = self;
        return 0;
    }
    *ppv = nullptr;
    return (HRESULT)0x80004002;
}

// =============================================================================
// 0x140202760 - CEngineClient::vfunc_35 (OriginShowCheckoutUI)
// =============================================================================
extern const char** g_pOfferStrings202;   // 0x160697a80
extern void* g_pOriginCtx202;             // 0x1634f16b0
extern s32 g_OriginLastStatus202;         // 0x1634f16a8
extern ConVarIntB3* g_pOriginCvA202;      // 0x141871ad8
extern ConVarIntB3* g_pOriginCvB202;      // 0x141871d58
extern const char g_szOriginFmt202[];     // 0x14134c208
extern "C" s32 __fastcall OriginShowCheckoutUI(void* ctx, const char** offers, s32 count, s32 a4, void* a5); // 0x1410a3db0
extern "C" void __fastcall Origin_LogError202(const char* fmt, const char* fn, s32 code); // 0x140234980

// @decomp va=0x140202760 symbol=CEngineClient_vfunc_35 status=cleaned name=CEngineClient::vfunc_35 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_35(void* /*self*/, s32 offerIdx)
{
    const char* offer = g_pOfferStrings202[offerIdx];
    if (!offer[0])
        return;
    const char* offers[1];
    offers[0] = offer;
    s32 err = OriginShowCheckoutUI(g_pOriginCtx202, offers, 1, 0, nullptr);
    if (err && g_pOriginCvA202->value != 0)
    {
        g_OriginLastStatus202 = err;
        if (g_pOriginCvB202->value != 0)
            Origin_LogError202(g_szOriginFmt202, "OriginShowCheckoutUI", err);
    }
}

// =============================================================================
// 0x14046f1d0 - Compact slice list into 0x2000-byte scratch and copy back
// =============================================================================
struct Slice46f { u64 pad00; u64 off; u64 len; u64 pad18; u64 pad20; Slice46f* next; };
struct SliceArena46f { u8 data[0x2000]; u64 used; u8 pad2008[0x18]; Slice46f* head; };

// @decomp va=0x14046f1d0 symbol=SliceArena_Compact status=cleaned name=sub_14046f1d0 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall SliceArena_Compact(SliceArena46f* self)
{
    u8 scratch[0x2000];
    self->used = 0;
    for (Slice46f* s = self->head; s; s = s->next)
    {
        u64 dstOff = self->used;
        memcpy(scratch + dstOff, self->data + s->off, s->len);
        s->off = dstOff;
        self->used += s->len;
    }
    memcpy(self->data, scratch, self->used);
}
