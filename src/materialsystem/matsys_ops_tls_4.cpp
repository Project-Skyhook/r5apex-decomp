// @decomp-ltcg
// @decomp-remove-flags /GT
// Rendering command-queue TLS dispatch helper.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct RingEntry_w3ht {
    u64 pad00;
    u8* base;
    u32 writeOff;
};

struct DrawSlot_w3ht {
    void* obj;
    void* items;
    u8 flag10;
    u8 pad11;
    u16 arg12;
};

static volatile u64 g_sink_w3ht;

static DECOMP_NOINLINE void DrawSlot_Fast_w3ht(void* obj, s32 /*unused*/, s32 z1, s32 z2) {
    g_sink_w3ht += reinterpret_cast<u64>(obj) + z1 + z2;
}

static DECOMP_NOINLINE void DrawSlot_Full_w3ht(
    void* obj, void* /*unused1*/, void* items, s32 /*unused2*/, void* z1, s32 z2, u16 arg) {
    g_sink_w3ht += reinterpret_cast<u64>(obj) + reinterpret_cast<u64>(items) + reinterpret_cast<u64>(z1) + z2 + arg;
}

extern "C" __declspec(dllexport) void Keep_w3ht() {
    DrawSlot_Fast_w3ht(nullptr, 0, 1, 1);
    DrawSlot_Full_w3ht(nullptr, nullptr, nullptr, 0, reinterpret_cast<void*>(1), 1, 1);
}

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_RendTlsPrefix_w3ht")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZA", long, read, write)
#pragma section(".tlsdata$ZZB", long, read, write)
#pragma section(".tlsdata$ZZC", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_RendTlsPrefix_w3ht[0x10] = {};
#pragma comment(linker, "/include:g_TlsModeSlot_w3ht")
#pragma comment(linker, "/alternatename:g_TlsMode_w3ht=g_TlsModeSlot_w3ht")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZA")) s32 g_TlsModeSlot_w3ht = 0;
#pragma comment(linker, "/include:g_TlsQueueModeSlot_w3ht")
#pragma comment(linker, "/alternatename:g_TlsQueueMode_w3ht=g_TlsQueueModeSlot_w3ht")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZB")) s32 g_TlsQueueModeSlot_w3ht = 0;
#pragma comment(linker, "/include:g_TlsCtxSlot_w3ht")
#pragma comment(linker, "/alternatename:g_TlsCtx_w3ht=g_TlsCtxSlot_w3ht")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZC")) void* g_TlsCtxSlot_w3ht = nullptr;

extern __declspec(thread) s32 g_TlsMode_w3ht;

RingEntry_w3ht* __fastcall CmdQueue_Alloc_w3ht(void* fn, s32 size, s32 align);
void __fastcall CmdQueue_Commit_w3ht(s32 size);
extern u8 g_CmdCbA_w3ht;
extern DrawSlot_w3ht g_DrawSlots_w3ht[];
}

// @decomp va=0x1403f0e90 size=172 status=cleaned symbol=Rend_QueueOrDraw_w3h
extern "C" DECOMP_NOINLINE void Rend_QueueOrDraw_w3h(u32 idx) {
    if (g_TlsMode_w3ht != 0) {
        RingEntry_w3ht* e = CmdQueue_Alloc_w3ht(&g_CmdCbA_w3ht, 0x10, 7);
        u8* dst = e->base + e->writeOff;
        *reinterpret_cast<u64*>(dst + 8) = 0;
        *reinterpret_cast<void**>(dst) = reinterpret_cast<void*>(&Rend_QueueOrDraw_w3h);
        *reinterpret_cast<u32*>(dst + 8) = idx;
        CmdQueue_Commit_w3ht(0x10);
        return;
    }
    DrawSlot_w3ht* s = &g_DrawSlots_w3ht[idx];
    if (s->flag10 != 0) {
        DrawSlot_Fast_w3ht(s->obj, 0, 0, 0);
    } else {
        DrawSlot_Full_w3ht(s->obj, nullptr, s->items, 0, nullptr, 0, s->arg12);
    }
}
