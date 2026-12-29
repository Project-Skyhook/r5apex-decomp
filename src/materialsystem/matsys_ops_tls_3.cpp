// @decomp-ltcg
// @decomp-remove-flags /GT
// Material system thread-local context and slot helpers.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct MatQueryBuf_w3g {
    u8 pad00[0x1000];
    double values[512];
    u8 pad2000[0x2008];
    s32 idxA;
    s32 idxB;
    u8 pad4010[0x10];
};

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_RendTlsPrefix_w3g")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZA", long, read, write)
#pragma section(".tlsdata$ZZB", long, read, write)
#pragma section(".tlsdata$ZZC", long, read, write)
#pragma section(".tlsdata$ZZD", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_RendTlsPrefix_w3g[0x10] = {};
#pragma comment(linker, "/include:g_TlsModeSlot_w3g")
#pragma comment(linker, "/alternatename:g_TlsMode_w3g=g_TlsModeSlot_w3g")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZA")) s32 g_TlsModeSlot_w3g = 0;
#pragma comment(linker, "/include:g_TlsQueueModeSlot_w3g")
#pragma comment(linker, "/alternatename:g_TlsQueueMode_w3g=g_TlsQueueModeSlot_w3g")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZB")) s32 g_TlsQueueModeSlot_w3g = 0;
#pragma comment(linker, "/include:g_TlsCtxSlot_w3g")
#pragma comment(linker, "/alternatename:g_TlsCtx_w3g=g_TlsCtxSlot_w3g")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZC")) void* g_TlsCtxSlot_w3g = nullptr;
#pragma comment(linker, "/include:g_TlsIdx20Slot_w3g")
#pragma comment(linker, "/alternatename:g_TlsIdx20_w3g=g_TlsIdx20Slot_w3g")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZD")) u32 g_TlsIdx20Slot_w3g = 0;

extern __declspec(thread) void* g_TlsCtx_w3g;
extern __declspec(thread) u32 g_TlsIdx20_w3g;

extern s32 g_RenderMode_w3g;
extern s32 g_RingWrite_w3g;
extern s32 g_RingSrc_w3g;
extern s32 g_RingVals_w3g[64];
extern s32 g_RingPending_w3g;
extern s32 g_MatInitVal_w3g;
extern void* g_SlotObjs_w3g[];

void __fastcall FlushA_w3g(u32 idx);
void __fastcall FlushB_w3g();
void __fastcall BaseVfunc27_w3g(u8* self, s32 zero);
void* __fastcall CreateSlotObj_w3g();
}

static __forceinline void* GetTlsRenderCtx_w3g() {
    if (g_RenderMode_w3g >= 2) {
        return nullptr;
    }
    void* p = g_TlsCtx_w3g;
    void** vt = *reinterpret_cast<void***>(p);
    reinterpret_cast<void (__fastcall*)(void*)>(vt[0])(p);
    return g_TlsCtx_w3g;
}

// @decomp va=0x1403c2670 size=126 status=cleaned symbol=CMaterialSystem_vfunc69_w3g
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc69_w3g(u8* self) {
    void* ctx = g_TlsCtx_w3g;
    void** vt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*)>(vt[0x610 / 8])(ctx);
    s32 w = g_RingWrite_w3g;
    g_RingWrite_w3g = w + 1;
    g_RingVals_w3g[w & 0x3f] = g_RingSrc_w3g;
    FlushA_w3g(w);
    self[0x9f5] = 0;
    g_RingPending_w3g = 0;
    FlushB_w3g();
    BaseVfunc27_w3g(self, 0);
    self[0x9f4] = 0;
}

// @decomp va=0x1403c25e0 size=143 status=cleaned symbol=CMaterialSystem_vfunc68_w3g
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc68_w3g(u8* self, float param) {
    void* ctx = self + 0x498;
    g_TlsCtx_w3g = ctx;
    s32 initVal = g_MatInitVal_w3g;
    void** vt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*, u8)>(vt[0x620 / 8])(ctx, 1);
    vt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*, s32)>(vt[0x608 / 8])(ctx, initVal);
    vt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*, float)>(vt[0x618 / 8])(ctx, param);
    vt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*)>(vt[0x4f8 / 8])(ctx);
    self[0x9f4] = 1;
}

// @decomp va=0x1403c6010 size=154 status=cleaned symbol=CMaterialSystem_vfunc154_w3g
extern "C" DECOMP_NOINLINE double CMaterialSystem_vfunc154_w3g() {
    MatQueryBuf_w3g buf;
    void* ctx = GetTlsRenderCtx_w3g();
    void** vt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*, MatQueryBuf_w3g*)>(vt[0x448 / 8])(ctx, &buf);
    return buf.values[buf.idxB & 0x1ff] - buf.values[buf.idxA & 0x1ff];
}

// @decomp va=0x1403d5dc0 size=99 status=cleaned symbol=MatSlot_GetOrCreate_w3g
extern "C" DECOMP_NOINLINE void* MatSlot_GetOrCreate_w3g() {
    u32 idx = g_TlsIdx20_w3g;
    void* obj = g_SlotObjs_w3g[idx];
    if (!obj) {
        obj = CreateSlotObj_w3g();
        g_SlotObjs_w3g[idx] = obj;
    }
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void (__fastcall*)(void*)>(vt[1])(obj);
    return obj;
}
