// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise
// Material system TLS deferred cache clear helper.

#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct CommandBuffer_w3f_rtls3 {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using PlaybackFn_w3f_rtls3 = void (*)(CommandBuffer_w3f_rtls3*);
using AllocCmdFn_w3f_rtls3 = CommandBuffer_w3f_rtls3* (__fastcall*)(PlaybackFn_w3f_rtls3, u32, u32);
using CommitCmdFn_w3f_rtls3 = void (__fastcall*)(u32);

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_RendTls3Prefix_w3f")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_RendTls3Prefix_w3f[0x10] = {};
#pragma comment(linker, "/alternatename:g_Tls3Mode_w3f=g_Tls3_ModeSlot")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) s32 g_Tls3_ModeSlot = 0;
extern __declspec(thread) s32 g_Tls3Mode_w3f;

    extern AllocCmdFn_w3f_rtls3 g_pAllocCmd_w3f_rtls3;
    extern CommitCmdFn_w3f_rtls3 g_pCommitCmd_w3f_rtls3;
    extern u8 g_bClearPending_w3f_rtls3;
    extern u8 g_bClearDirty_w3f_rtls3;
    extern __declspec(align(16)) u64 g_ClearSlots_w3f_rtls3[8];
    extern u8 g_ClearStateObj_w3f_rtls3[];

    void __fastcall CmdVoid_Cb_w3f_rtls3(CommandBuffer_w3f_rtls3* buf);
    void __fastcall ClearState_w3f_rtls3(void* state);
}

// @decomp va=0x1403fa780 size=218 status=cleaned symbol=MatQueue_ClearCache_w3f
extern "C" DECOMP_NOINLINE void MatQueue_ClearCache_w3f() {
    if (g_Tls3Mode_w3f != 0) {
        if (g_bClearPending_w3f_rtls3 != 0) {
            g_bClearPending_w3f_rtls3 = 0;
            CommandBuffer_w3f_rtls3* buf = g_pAllocCmd_w3f_rtls3(CmdVoid_Cb_w3f_rtls3, 8u, 7u);
            void** cmd = reinterpret_cast<void**>(buf->data + buf->writeOffset);
            *cmd = reinterpret_cast<void*>(&MatQueue_ClearCache_w3f);
            g_pCommitCmd_w3f_rtls3(8u);
        }
        return;
    }
    g_bClearDirty_w3f_rtls3 = 0;
    ClearState_w3f_rtls3(g_ClearStateObj_w3f_rtls3);
    struct ZeroPair {
        u64 a;
        u64 b;
    };
    __declspec(align(16)) ZeroPair z[4];
    z[0].a = 0; z[0].b = 0;
    __m128 v0 = *reinterpret_cast<__m128*>(&z[0]);
    z[1].a = 0; z[1].b = 0;
    __m128 v1 = *reinterpret_cast<__m128*>(&z[1]);
    *reinterpret_cast<__m128*>(&g_ClearSlots_w3f_rtls3[0]) = v0;
    *reinterpret_cast<__m128*>(&g_ClearSlots_w3f_rtls3[2]) = v1;
    z[2].a = 0; z[2].b = 0;
    __m128 v2 = *reinterpret_cast<__m128*>(&z[2]);
    z[3].a = 0; z[3].b = 0;
    __m128 v3 = *reinterpret_cast<__m128*>(&z[3]);
    *reinterpret_cast<__m128*>(&g_ClearSlots_w3f_rtls3[4]) = v2;
    *reinterpret_cast<__m128*>(&g_ClearSlots_w3f_rtls3[6]) = v3;
}
