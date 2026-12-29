// Client entities (< 200 B): LTCG IPRA-matched init, broadcast, and job submission helpers.
// @decomp-ltcg
#include "tier0/platform.h"

namespace AgW1cLtcg2
{

struct Node6F4
{
    u8 pad00[0x31c];
    u32 val31C;
    u8 pad320[0x10];
    Node6F4* next;
};

static volatile u64 g_Sink;

extern "C"
{
    extern Node6F4* g_List6F4_14D415190;
    extern u8 g_JobByte912_14D413E62;
    extern u8 g_JobArr912_167EE3E00[];
    extern u8 g_JobCtx912_14D414738[];

    void RegisterHudCmd_Inner(void* self, const char* name, void (*cb)());
    void ShakeCb_14076ED20();
    void FadeCb_14076F1A0();
    void UpdateNode6F4_1406F3F70(Node6F4* node, const char* buf, s32 zero, u32 val);
    u32 JT_AllocateJob_14045CDF0();
}

static DECOMP_NOINLINE void RegisterHudCmd_1408ACA20(void* self, const char* name, void (*cb)())
{
    (void)self;
    RegisterHudCmd_Inner(nullptr, name, cb);
}

static DECOMP_NOINLINE void Init8CC_140C5BED0(void* self, void* a, void* b, void* c, void* d, void* e)
{
    g_Sink = reinterpret_cast<u64>(self) + reinterpret_cast<u64>(a) + reinterpret_cast<u64>(b)
           + reinterpret_cast<u64>(c) + reinterpret_cast<u64>(d) + reinterpret_cast<u64>(e);
}

static DECOMP_NOINLINE bool ReadBuf6F4_140479FE0(void* self, char* buf, u32 maxLen, s32 r9, u64 z)
{
    (void)r9;
    g_Sink = reinterpret_cast<u64>(self) + reinterpret_cast<u64>(buf) + maxLen + z;
    return g_Sink != 0;
}

static DECOMP_NOINLINE s32 JT_SubmitJob_14045AB90(u8 flag, s32 zero, s32 r8, void* self, s32 a, s32 b, void* ctx, u32 jobId, void* slot, u8 z)
{
    (void)a;
    g_Sink = flag + zero + r8 + reinterpret_cast<u64>(self) + b + reinterpret_cast<u64>(ctx) + jobId + reinterpret_cast<u64>(slot) + z;
    return static_cast<s32>(g_Sink);
}

} // namespace AgW1cLtcg2

using namespace AgW1cLtcg2;

// @decomp va=0x14076f980 symbol=CViewEffects_Init_14076F980 status=cleaned name=CViewEffects::Init subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewEffects_Init_14076F980(u8* self, bool flag)
{
    RegisterHudCmd_1408ACA20(self, "Shake", ShakeCb_14076ED20);
    RegisterHudCmd_1408ACA20(self, "Fade", FadeCb_14076F1A0);
    self[8] = flag;
}

// @decomp va=0x1408cc5f0 symbol=WrapInit8CC_1408CC5F0 status=cleaned name=sub_1408cc5f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* WrapInit8CC_1408CC5F0(void* self, void* a, void* b, void* c, void* d, void* e)
{
    Init8CC_140C5BED0(self, a, b, c, d, e);
    return self;
}

// @decomp va=0x1406f4a20 symbol=BroadcastBuf6F4_1406F4A20 status=cleaned name=sub_1406f4a20 subsys=client_entities
extern "C" DECOMP_NOINLINE void BroadcastBuf6F4_1406F4A20(void* self)
{
    char buf[0x100];
    if (!ReadBuf6F4_140479FE0(self, buf, sizeof(buf), 0, 0))
        return;
    for (Node6F4* n = g_List6F4_14D415190; n; n = n->next)
        UpdateNode6F4_1406F3F70(n, buf, 0, n->val31C);
}

// @decomp va=0x140912280 symbol=StartJob912_140912280 status=cleaned name=sub_140912280 subsys=client_entities
extern "C" DECOMP_NOINLINE void StartJob912_140912280(u8* self)
{
    u8 flag = g_JobByte912_14D413E62;
    u32 jobId = JT_AllocateJob_14045CDF0();
    void* slot = g_JobArr912_167EE3E00 + (static_cast<u64>(jobId) << 6);
    *reinterpret_cast<s32*>(self + 0x20c) = JT_SubmitJob_14045AB90(flag, 0, 0, self, 0, 2, g_JobCtx912_14D414738, jobId, slot, 0);
}

extern "C" __declspec(dllexport) void AgW1cLtcg2_Keeper(void* p, void* a, void* b, void* c, void* d, void* e, s32 k, u64 z)
{
    RegisterHudCmd_1408ACA20(p, "", ShakeCb_14076ED20);
    Init8CC_140C5BED0(p, a, b, c, d, e);
    ReadBuf6F4_140479FE0(p, static_cast<char*>(a), static_cast<u32>(k), k, z);
    JT_SubmitJob_14045AB90(static_cast<u8>(k), k, k, p, k, k, a, static_cast<u32>(k), b, static_cast<u8>(k));
}
