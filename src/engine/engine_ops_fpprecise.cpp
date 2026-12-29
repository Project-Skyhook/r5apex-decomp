// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>

// --- Merged from engine_ops_fpprecise.cpp ---
namespace ag_u0 {
// Source Engine: Engine client model color check compiled with /fp:precise.

extern s32 g_ModelStrCount_201b00; // 0x14173b2d8
extern u8* g_EngineEntMgr_201b60;  // 0x141740d58

// @decomp va=0x140201b60 symbol=CEngineClient_HasModelColor status=cleaned name=CEngineClient::vfunc_13 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_HasModelColor(void* self, s32 idx)
{
    (void)self;
    if (idx == -1)
        return false;
    u8* mgr = g_EngineEntMgr_201b60;
    if (!mgr)
        return false;
    s32 base = *(s32*)(mgr + 0x14c);
    if (!base || !g_ModelStrCount_201b00)
        return false;
    u8* entry = *(u8**)(mgr + 0x140) + (s64)(base + idx) * 0x70;
    float sum = *(float*)(entry + 0x10) + *(float*)(entry + 0x0c) + *(float*)(entry + 0x14);
    return 0.0f != sum;
}
} // namespace ag_u0

// --- Merged from engine_ops_fpprecise_2.cpp ---
namespace ag_u1 {
// Source Engine: Engine core floating-point vector tolerance and perf-frequency helpers (/fp:precise).

struct EngineVec3
{
    float x, y, z;
};

struct PerfInfo
{
    u64 pad00;
    u64 freq; // +0x08
};

extern u64 g_PerfFreq; // 0x14d40bab8
extern f64 g_PerfToMs; // 0x14d40bac0
extern f64 g_PerfToUs; // 0x14d40bac8

extern "C" PerfInfo* Engine_GetPerfInfo(); // 0x140463890

// @decomp va=0x1401c8420 symbol=Engine_VectorsAreEqual status=cleaned name=sub_1401c8420 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_VectorsAreEqual(const EngineVec3* a, const EngineVec3* b, float tol)
{
    if ((float)fabs(a->x - b->x) > tol)
        return false;
    if ((float)fabs(a->y - b->y) > tol)
        return false;
    return (float)fabs(a->z - b->z) <= tol;
}

// @decomp va=0x1402299f0 symbol=Engine_InitPerfFreq status=cleaned name=sub_1402299f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_InitPerfFreq()
{
    u64 freq = Engine_GetPerfInfo()->freq;
    g_PerfFreq = freq;
    f64 df = (f64)freq;
    g_PerfToUs = 1000000.0 / df;
    g_PerfToMs = 1000.0 / df;
}
} // namespace ag_u1

// --- Merged from engine_ops_fpprecise_3.cpp ---
namespace ag_u2 {
// Source Engine: Engine core client callback queue update.

struct ConVarInt222
{
    u8 pad00[0x6c];
    s32 nValue; // +0x6c
};

struct TimeRef222
{
    u8 pad00[0x2c];
    s32 tick; // +0x2c
};

struct ClientCallbackVtbl222
{
    u8 pad00[0x40];
    void (__fastcall* Acquire)(void* self, s32 one);                 // +0x40
    void (__fastcall* Release)(void* self, s32 one, f32 z0, f32 z1); // +0x48
    u8 pad50[0x48];
    void* (__fastcall* GetBuffer)(void* self);                       // +0x98
};

struct ClientCallbackObj222
{
    ClientCallbackVtbl222* vtbl;
};

struct MsgHandler222
{
    u8 pad00[0x08];
    ClientCallbackObj222* (__fastcall* GetTarget)(void); // +0x08
    u8 pad10[0x08];
    void* userData;                                      // +0x18
};

struct MsgNode222
{
    u16 active;             // +0x00
    u16 pad02;
    f32 fireTime;           // +0x04
    u8 pad08[0x08];
    MsgHandler222* handler; // +0x10
    s32 bitCount;           // +0x18
    u32 pad1c;
    void* payload;          // +0x20
    u8 pad28[0x08];
    u8 cleanup[0x38];       // +0x30
    MsgNode222* next;       // +0x68
};

extern s32 g_ClientSignonState222;
extern u8 g_MsgQueue222[];
extern MsgNode222* g_pActiveMsgHead;
extern MsgNode222* g_pFreeMsgHead;
extern ConVarInt222* g_pDemoOrReplayVar;
extern ConVarInt222* g_pAltTimeVar;
extern TimeRef222* g_pTimeRefA;
extern TimeRef222* g_pTimeRefB;
extern f32 g_TickInterval222;

extern "C" void __fastcall MsgQueue_Enqueue(u8* queue, f32 time); // 0x1402c2f20
extern "C" void __fastcall MsgNode_Dispatch(void* payload, void* buf, void* userData, s32 byteCount); // 0x1402c2ca0
extern "C" void __fastcall MsgQueue_Unlink(u8* queue, MsgNode222* node); // 0x1402a1230
extern "C" void __fastcall Engine_FreeSized222(void* ptr, size_t size); // 0x14117fcf0
extern "C" void __fastcall MsgNode_Reset(void* cleanup); // 0x1401fb5b0

// @decomp va=0x140204850 symbol=CEngineClient_vfunc_222 status=cleaned name=CEngineClient::vfunc_222 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_222(void* /*self*/, f32 curTime)
{
    if (g_ClientSignonState222 != 8)
    {
        MsgQueue_Enqueue(g_MsgQueue222, curTime);
        return;
    }

    if (g_pDemoOrReplayVar->nValue)
    {
        TimeRef222* ref = g_pAltTimeVar->nValue ? g_pTimeRefB : g_pTimeRefA;
        if (ref)
        {
            curTime = (f32)(ref->tick - 1) * g_TickInterval222;
        }
    }

    MsgNode222* node = g_pActiveMsgHead;
    while (node)
    {
        MsgNode222* next = node->next;
        if (!node->active)
        {
            MsgQueue_Unlink(g_MsgQueue222, node);
            if (node->payload)
                Engine_FreeSized222(node->payload, 1);
            MsgNode_Reset(node->cleanup);
            node->next = g_pFreeMsgHead;
            g_pFreeMsgHead = node;
        }
        else if (node->fireTime > curTime)
        {
            node = next;
            continue;
        }
        else
        {
            ClientCallbackObj222* target = node->handler->GetTarget ? node->handler->GetTarget() : nullptr;
            if (target)
            {
                void* buf = target->vtbl->GetBuffer(target);
                target->vtbl->Acquire(target, 1);
                MsgNode_Dispatch(node->payload, buf, node->handler->userData, (node->bitCount + 7) / 8);
                target->vtbl->Release(target, 1, 0.0f, 0.0f);
            }
            MsgQueue_Unlink(g_MsgQueue222, node);
            if (node->payload)
                Engine_FreeSized222(node->payload, 1);
            MsgNode_Reset(node->cleanup);
            node->next = g_pFreeMsgHead;
            g_pFreeMsgHead = node;
        }
        node = next;
    }
}
} // namespace ag_u2
