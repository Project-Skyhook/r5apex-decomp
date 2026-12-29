// @decomp-flags /fp:precise
// Source Engine: Engine core client callback queue update.
#include "tier0/platform.h"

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
