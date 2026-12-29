// Source Engine: Engine core client accessors, trace wrappers, model info
// lookups, client state dispatch, and async file close helpers.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" {
    void JT_WaitForJobAndOnlyHelpWithJobTypes(s32 jobId, void* unused, u64 mask); // 0x14045bf20
    void* KeyValues_FindKey(void* kv, const char* key, bool create);              // 0x1404744e0
    u32 strtoul_11ade6c(const char* s, char** end, s32 radix);                    // 0x1411ade6c
    void EngineClient_SetCmd(void* dst, bool flag, const char* empty, u32 val);   // 0x1403338c0
    __declspec(dllimport) s32 CloseFileHandle(void* h);                           // 0x141296928
}

extern s32 g_ObjA_Enabled;            // 0x141860638
extern s32 g_ObjA_State;              // 0x1418604c0
extern s32 g_ObjB_Enabled;            // 0x141851260
extern s32 g_ObjB_State;              // 0x1418510e8
extern s32 g_WaitJobId;               // 0x141716e1c
extern void** g_ClientEntityList;     // 0x14b37bca8
extern void (*g_PreWaitCallback)();   // 0x14c1df340
extern s32 g_PendingJobId;            // 0x14b37d080
extern const char g_EmptyStr[];       // 0x141324120
extern void** g_ModelTable;           // 0x1634f13d8
extern void* g_ModelStringTable;      // 0x14173b210
extern const char g_EmptyModel[];     // 0x1413325e0
extern void* g_ClientModelTable;      // 0x14182ea78
extern u8 g_ClientMgr;                // 0x14180a080
extern s32 g_ClientThreshold;         // 0x141810388
extern float g_ClientVecBase;         // 0x141822da0
extern void* g_ClientEventSink;       // 0x14b37c3c0
extern u32 g_EngineFlags_23b540;      // 0x141739174
extern void* g_EngineSrc_23b540;      // 0x141732048
extern void* g_EngineDst_23b540;      // 0x141739188

// @decomp va=0x140200c20 symbol=CEngineClient_GetObjA status=cleaned name=CEngineClient::vfunc_426 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_GetObjA()
{
    if (g_ObjA_Enabled && g_ObjA_State == 1)
        return &g_ObjA_State;
    return nullptr;
}

// @decomp va=0x140200c40 symbol=CEngineClient_GetObjB status=cleaned name=CEngineClient::vfunc_427 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_GetObjB()
{
    if (g_ObjB_Enabled && g_ObjB_State == 1)
        return &g_ObjB_State;
    return nullptr;
}

// @decomp va=0x14022ca70 symbol=WaitAndResetJobId status=cleaned name=sub_14022ca70 subsys=engine_core
extern "C" DECOMP_NOINLINE void WaitAndResetJobId()
{
    JT_WaitForJobAndOnlyHelpWithJobTypes(g_WaitJobId, nullptr, ~0ull);
    g_WaitJobId = 0x3000;
}

struct KVNode
{
    u8 pad00[0x18];
    s32 iVal; // +0x18
    u8 pad1c[0x0c];
    u8 type;  // +0x28
};

// @decomp va=0x140229760 symbol=KeyValues_SetBool status=cleaned name=sub_140229760 subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_SetBool(void* kv, const char* key, bool value)
{
    KVNode* node = (KVNode*)KeyValues_FindKey(kv, key, true);
    if (node)
    {
        node->iVal = value ? 1 : 0;
        node->type = 2;
    }
}

// @decomp va=0x140220db0 symbol=CEngineTraceClient_GetWorldCollideable status=cleaned name=CEngineTraceClient::GetWorldCollideable subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineTraceClient_GetWorldCollideable()
{
    void* entList = g_ClientEntityList;
    void** vtbl = *(void***)entList;
    void* ent = ((void* (*)(void*, s32))vtbl[0x20 / 8])(entList, 0);
    if (ent)
    {
        void** evtbl = *(void***)ent;
        return ((void* (*)(void*))evtbl[0x10 / 8])(ent);
    }
    return nullptr;
}

struct RefObjMonitor
{
    void** vtbl;
    volatile long refCount; // +0x08
};

// @decomp va=0x1402a44e0 symbol=MonitorDeviceChanges_Release status=cleaned name=MonitorDeviceChanges::Release subsys=engine_core
extern "C" DECOMP_NOINLINE s32 MonitorDeviceChanges_Release(RefObjMonitor* self)
{
    s32 ref = _InterlockedDecrement(&self->refCount);
    if (ref == 0 && self)
        ((void (*)(RefObjMonitor*, s32))self->vtbl[0x40 / 8])(self, 1);
    return ref;
}

// @decomp va=0x140236610 symbol=FlushPendingJob status=cleaned name=sub_140236610 subsys=engine_core
extern "C" DECOMP_NOINLINE void FlushPendingJob()
{
    g_PreWaitCallback();
    if (g_PendingJobId)
    {
        JT_WaitForJobAndOnlyHelpWithJobTypes(g_PendingJobId, nullptr, ~0ull);
        g_PendingJobId = 0;
    }
}

// @decomp va=0x1402009a0 symbol=CEngineClient_vfunc414 status=cleaned name=CEngineClient::vfunc_414 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc414(void* self, void* dst, const char* numStr)
{
    (void)self;
    u32 val = strtoul_11ade6c(numStr, nullptr, 10);
    EngineClient_SetCmd(dst, true, g_EmptyStr, val);
}

// @decomp va=0x140258c20 symbol=CModelInfoServer_vfunc2 status=cleaned name=CModelInfoServer::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CModelInfoServer_vfunc2()
{
    void* tbl = g_ModelTable;
    if (!tbl)
        return -1;
    void** vtbl = *(void***)tbl;
    s32 idx = ((s32 (*)(void*))vtbl[0x48 / 8])(tbl);
    return (idx == 0xffff) ? -1 : idx;
}

struct TraceHandleRef
{
    u64 pad00;
    u32 index; // +0x08
};

// @decomp va=0x14021de80 symbol=CEngineTraceClient_GetCollideable status=cleaned name=CEngineTraceClient::GetCollideable subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineTraceClient_GetCollideable(void* self, const TraceHandleRef* ref)
{
    (void)self;
    u32 idx = ref->index;
    void* entList = g_ClientEntityList;
    void** vtbl = *(void***)entList;
    void* ent = ((void* (*)(void*, const u32*))vtbl[0x18 / 8])(entList, &idx);
    void** evtbl = *(void***)ent;
    return ((void* (*)(void*))evtbl[0x10 / 8])(ent);
}

// @decomp va=0x140257df0 symbol=CModelInfoClient_vfunc4 status=cleaned name=CModelInfoClient::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CModelInfoClient_vfunc4(void* self)
{
    void** vtbl = *(void***)self;
    void* mod = ((void* (*)(void*))vtbl[0x08 / 8])(self);
    if (mod)
        return ((const char* (*)(void*, void*))(*(void***)&g_ModelStringTable)[0x20 / 8])(&g_ModelStringTable, mod);
    return g_EmptyModel;
}

// @decomp va=0x140258c90 symbol=CModelInfoClient_vfunc2 status=cleaned name=CModelInfoClient::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CModelInfoClient_vfunc2(void* self, const void* mod)
{
    (void)self;
    if (!mod)
        return -1;
    void* tbl = g_ClientModelTable;
    if (!tbl)
        return -1;
    void** vtbl = *(void***)tbl;
    s32 idx = ((s32 (*)(void*, const void*))vtbl[0x48 / 8])(tbl, mod);
    return (idx == 0xffff) ? -1 : idx;
}

#pragma pack(push, 1)
struct ClientSlot
{
    u8 pad00[0x171];
    u16 word171;     // +0x171
    u8 pad173[0x01];
    s32 dword174;    // +0x174
    s32 dword178;    // +0x178
    s32 dword17c;    // +0x17c
    u8 pad180[0x18b98];
    u8 flag18d18;    // +0x18d18
    u8 pad18d19[0x57];
    u8 flag18d70;    // +0x18d70
    u8 pad18d71[0x1bcb7];
};
#pragma pack(pop)
static_assert(sizeof(ClientSlot) == 0x34a28, "ClientSlot");

struct Vec3f_ec { float x, y, z; };

// @decomp va=0x140204070 symbol=CEngineClient_vfunc58 status=cleaned name=CEngineClient::vfunc_58 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc58(void* self, Vec3f_ec* out)
{
    (void)self;
    void** vtbl = *(void***)&g_ClientMgr;
    s32 slot = ((s32 (*)(void*))vtbl[0x28 / 8])(&g_ClientMgr);
    const Vec3f_ec* src = (const Vec3f_ec*)((u8*)&g_ClientVecBase + (s64)slot * 0x34a28);
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

// @decomp va=0x1402027e0 symbol=CEngineClient_vfunc36 status=cleaned name=CEngineClient::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc36(void* self)
{
    (void)self;
    void** vtbl = *(void***)&g_ClientMgr;
    s32 slot = ((s32 (*)(void*))vtbl[0x28 / 8])(&g_ClientMgr);
    ClientSlot* c = &((ClientSlot*)&g_ClientMgr)[slot];
    if (c->dword178 > g_ClientThreshold || c->flag18d18)
        return c->dword17c + 1;
    return c->dword178;
}

struct EngineClient370State
{
    u8 pad00[0x6c];
    s32 val6c; // +0x6c
};

extern void* g_ViewRenderA;                // 0x141739ef8
extern EngineClient370State* g_ViewStateA; // 0x141737ea8
extern EngineClient370State* g_ViewStateB; // 0x14173b718
extern void* g_ViewRenderB;                // 0x14173ccb8
extern __m128 g_ViewClearVec;              // 0x14b37c980

// @decomp va=0x1401fffd0 symbol=CEngineClient_vfunc370 status=cleaned name=CEngineClient::vfunc_370 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc370(void* self, bool clear)
{
    (void)self;
    if (clear)
    {
        void* a = g_ViewRenderA;
        ((void (*)(void*, s32))(*(void***)a)[0x80 / 8])(a, 0);
        EngineClient370State* st = g_ViewStateA;
        g_ViewClearVec = _mm_setzero_ps();
        void* b = g_ViewRenderB;
        ((void (*)(void*, s32))(*(void***)b)[0x80 / 8])(b, st->val6c);
    }
    else
    {
        EngineClient370State* st = g_ViewStateB;
        void* b = g_ViewRenderB;
        ((void (*)(void*, s32))(*(void***)b)[0x80 / 8])(b, st->val6c);
    }
}

struct ClientEventMsg
{
    u8 pad00[0x20];
    s32 a20;      // +0x20
    s32 a24;      // +0x24
    s32 a28;      // +0x28
    s32 a2c;      // +0x2c
    s32 a30;      // +0x30
    u8 data34[1]; // +0x34
};

struct ClientState18
{
    u8 pad00[0x88];
    s32 state; // +0x88
};

// @decomp va=0x14028e840 symbol=CClientState_vfunc18 status=cleaned name=CClientState::vfunc_18 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_vfunc18(ClientState18* self, ClientEventMsg* msg)
{
    if (self->state < 2)
        return false;
    void* sink = g_ClientEventSink;
    void** vtbl = *(void***)sink;
    ((void (*)(void*, s32, s32, void*, s32, s32, s32))vtbl[0x158 / 8])(
        sink, msg->a20, msg->a24, msg->data34, msg->a28, msg->a2c, msg->a30);
    return true;
}

struct ConVarHolder
{
    u8 pad00[0x58];
    const char* strVal; // +0x58
};

extern ConVarHolder* g_ConVar_23b540; // 0x141739188

// @decomp va=0x14023b540 symbol=Engine_ForwardIfActive status=cleaned name=sub_14023b540 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ForwardIfActive()
{
    if (g_EngineFlags_23b540 & 0x1000)
        return;
    const char* s = g_ConVar_23b540->strVal;
    if (!s)
        s = g_EmptyStr;
    if (s[0] != 0)
        return;
    void* src = g_EngineSrc_23b540;
    void* res = ((void* (*)(void*))(*(void***)src)[0x78 / 8])(src);
    void* dst = g_EngineDst_23b540;
    ((void (*)(void*, void*))(*(void***)dst)[0x70 / 8])(dst, res);
}

struct NetStrTableObj
{
    u8 pad00[0x48];
    void* primary;   // +0x48
    void* secondary; // +0x50
};

// @decomp va=0x14025d0f0 symbol=CNetworkStringTable_vfunc10 status=cleaned name=CNetworkStringTable::vfunc_10 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CNetworkStringTable_vfunc10(NetStrTableObj* self, s32 idx)
{
    void* tbl = self->primary;
    if (self->secondary && idx < -1)
    {
        tbl = self->secondary;
        idx = -idx;
    }
    void** vtbl = *(void***)tbl;
    if (((bool (*)(void*, s32))vtbl[0x20 / 8])(tbl, idx))
        return ((void* (*)(void*, s32))(*(void***)tbl)[0x18 / 8])(tbl, idx);
    return nullptr;
}

struct HandleSlot1f1660
{
    u8 valid;     // +0x00
    u8 pad01[0x07];
    void* handle; // +0x08
};

struct AsyncObj1f1660
{
    HandleSlot1f1660* slot;                 // +0x00
    s32 state;                              // +0x08
    u32 pad0c;
    u64 pad10;
    void (*callback)(u32 code, void* data); // +0x18
    u8 pad20[0x40];
    u32 code;                               // +0x60
    u8 data[1];                             // +0x64
};

// @decomp va=0x1401f1660 symbol=AsyncObj_Close status=cleaned name=sub_1401f1660 subsys=engine_core
extern "C" DECOMP_NOINLINE void AsyncObj_Close(AsyncObj1f1660* self)
{
    if (self->callback && (self->state == 1 || self->state == 3))
        self->callback(self->code, self->data);
    HandleSlot1f1660* s = self->slot;
    CloseFileHandle(s->handle);
    s->handle = (void*)-1;
    s->valid = 0;
    self->state = 0;
}
