// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise /d2SSAOptimizer-
// Material system TLS render-context wrappers and command enqueue helpers.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct CommandBuffer_w3f_rtls {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

struct CmdPair_w3f_rtls {
    void* fn;
    u32 a;
    u32 b;
};

struct CmdHandle_w3f_rtls {
    void* fn;
    u32 pad08;
    u32 pad0c;
    void* obj;
};

struct ConVarRef_w3f_rtls {
    u8 pad00[0x6c];
    s32 value;
};

using PlaybackFn_w3f_rtls = void (*)(CommandBuffer_w3f_rtls*);

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_RendTlsPrefix_w3f")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZA", long, read, write)
#pragma section(".tlsdata$ZZB", long, read, write)
#pragma section(".tlsdata$ZZC", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_RendTlsPrefix_w3f[0x10] = {};
#pragma comment(linker, "/include:g_TlsModeSlot_w3f")
#pragma comment(linker, "/alternatename:g_TlsMode_w3f=g_TlsModeSlot_w3f")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZA")) s32 g_TlsModeSlot_w3f = 0;
#pragma comment(linker, "/include:g_TlsFlagSlot_w3f")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZB")) s32 g_TlsFlagSlot_w3f = 0;
#pragma comment(linker, "/include:g_TlsCtxSlot_w3f")
#pragma comment(linker, "/alternatename:g_TlsCtx_w3f=g_TlsCtxSlot_w3f")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZC")) void* g_TlsCtxSlot_w3f = nullptr;

extern __declspec(thread) s32 g_TlsMode_w3f;
extern __declspec(thread) void* g_TlsCtx_w3f;

    extern u8 g_QueuedOnce_w3f_rtls;
    extern s32 g_RingWrite_w3f_rtls;
    extern s32 g_RingVals_w3f_rtls[64];
    extern s32 g_RingSrc_w3f_rtls;
    extern s32 g_RingPending_w3f_rtls;
    extern ConVarRef_w3f_rtls* g_pFlushConVar_w3f_rtls;
    extern s32 g_BoundTexId_w3f_rtls;
    extern u16 g_ClearWord_w3f_rtls;
    extern u8 g_ClearBuf_w3f_rtls[0x100];

    void __fastcall PreQueue_w3f_rtls();
    CommandBuffer_w3f_rtls* __fastcall AllocCmd_w3f_rtls(PlaybackFn_w3f_rtls fn, u32 bytes, u32 alignMask);
    void __fastcall CommitCmd_w3f_rtls(u32 bytes);
    void __fastcall PairCmd_Cb_w3f_rtls(CommandBuffer_w3f_rtls* buf);
    void __fastcall PairCmd_Exec_w3f_rtls(u32 a, u32 b);
    void __fastcall FlushA_w3f_rtls(u32 idx);
    void __fastcall FlushB_w3f_rtls();
    void __fastcall FlushC_w3f_rtls();
    void __fastcall BaseVfunc27_w3f_rtls(u8* self, s32 zero);
    void __fastcall ResetState_w3f_rtls();
    void __fastcall Cmd138_Cb_w3f_rtls(CommandBuffer_w3f_rtls* buf);
    void __fastcall Cmd138_Exec_w3f_rtls(void);
}

// @decomp va=0x1403fb040 size=135 status=cleaned symbol=RenderCtx_QueuePair_w3f
extern "C" DECOMP_NOINLINE void RenderCtx_QueuePair_w3f(u8* self) {
    if (g_TlsMode_w3f != 0 && !g_QueuedOnce_w3f_rtls) {
        g_QueuedOnce_w3f_rtls = 1;
        PreQueue_w3f_rtls();
        u32 b = *reinterpret_cast<u32*>(self + 0x1ac);
        u32 a = *reinterpret_cast<u32*>(self + 0x1a8);
        CommandBuffer_w3f_rtls* buf = AllocCmd_w3f_rtls(PairCmd_Cb_w3f_rtls, 0x10u, 7u);
        CmdPair_w3f_rtls* cmd = reinterpret_cast<CmdPair_w3f_rtls*>(buf->data + buf->writeOffset);
        cmd->fn = reinterpret_cast<void*>(&PairCmd_Exec_w3f_rtls);
        cmd->a = a;
        cmd->b = b;
        CommitCmd_w3f_rtls(0x10u);
    }
}

// @decomp va=0x1403c2530 size=162 status=cleaned symbol=CMaterialSystem_vfunc67_w3f
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc67_w3f(u8* self) {
    void* ctx = g_TlsCtx_w3f;
    void** vtbl = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*)>(vtbl[0x610 / 8])(ctx);
    s32 w = g_RingWrite_w3f_rtls;
    g_RingWrite_w3f_rtls = w + 1;
    g_RingVals_w3f_rtls[w & 0x3f] = g_RingSrc_w3f_rtls;
    FlushA_w3f_rtls(w);
    u8 active = (g_pFlushConVar_w3f_rtls->value != 0 || self[0x9f5] != 0) ? 1 : 0;
    *reinterpret_cast<volatile u8*>(&self[0x9f5]) = 0;
    *reinterpret_cast<volatile s32*>(&g_RingPending_w3f_rtls) = active;
    if (active) {
        FlushC_w3f_rtls();
    }
    FlushB_w3f_rtls();
    BaseVfunc27_w3f_rtls(self, 0);
    self[0x9f4] = 0;
}

// @decomp va=0x1403c96d0 size=162 status=cleaned symbol=CMaterialSystem_vfunc138_w3f
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc138_w3f(void* self) {
    if (g_TlsMode_w3f != 0) {
        struct LocalHeader {
            void* fn;
            u32 pad;
        } hdr;
        hdr.fn = reinterpret_cast<void*>(&Cmd138_Exec_w3f_rtls);
        hdr.pad = 0;
        CommandBuffer_w3f_rtls* buf = AllocCmd_w3f_rtls(Cmd138_Cb_w3f_rtls, 0x18u, 7u);
        CmdHandle_w3f_rtls* cmd = reinterpret_cast<CmdHandle_w3f_rtls*>(buf->data + buf->writeOffset);
        *reinterpret_cast<LocalHeader*>(cmd) = hdr;
        cmd->obj = self;
        CommitCmd_w3f_rtls(0x18u);
        return;
    }
    if (g_BoundTexId_w3f_rtls != -1) {
        g_BoundTexId_w3f_rtls = -1;
        ResetState_w3f_rtls();
    }
    g_ClearWord_w3f_rtls = 0;
    memset(g_ClearBuf_w3f_rtls, 0xff, sizeof(g_ClearBuf_w3f_rtls));
}
