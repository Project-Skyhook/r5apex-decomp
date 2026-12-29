// @decomp-ltcg
// Client entities (< 200 B): LTCG IPRA / dead-arg matches.
#include "tier0/platform.h"

namespace AgW1dLtcg
{

struct DtorObj715
{
    void* v0;
    u64 pad08;
    void* v10;
    u16 id;
};

extern "C"
{
    extern u8 g_Vtbl715A_14142A9B8[];
    extern u8 g_Vtbl715B_141428970[];
    extern u8 g_Vtbl715C_1413D6D30[];
    extern u8 g_Vtbl715D_1413CB5F0[];
    extern u8 g_HudMgr725_1422CAE10[];
    extern u8 g_Vtbl911_14147A830[];
    extern struct MemAlloc911* g_pMemAlloc_14D40B538;
    extern u8 g_bClientReady_168590B3B;
    extern void* g_pClientTarget_1417200A8;
    extern void* g_pClientMgr_14D4151F0;
    extern void* g_GlobalObj_141720348;
    extern struct ConVar138* g_pConVar_1422C0538;
    extern u8 g_bClientFlag_14D41474A;
    extern s32 g_nClientCount_14D4138D4;

    void Unreg715A_1405C8910(void* self, u16 id);
    void Unreg715B_Inner_1405C8870(u16 id);
    bool CheckStatusType_14089CB30(const char* name, void* self);
    u32 SetPause_Inner_14089D3A0(void* self, u32 val, u32 mask, bool paused);
    void* FindHud725_1406F1780(u8* mgr, const char* name);
    void ReadStr6F4_Inner_140479FE0(void* msg, char* buf, s32 maxLen, void* ctx);
    void ShowMsg725_1407270E0(void* hud, const char* msg);
    MemAlloc911* MemAlloc_Get_140462930();
    bool Client_CheckReady_1408DF7B0();
    void EntityList_Notify_Inner_141055BF0(void* mgr, void* target, void* args, s32 count, void* a5, void* a6);
    void FormatU64_1401DBD00(char* buf, const char* fmt, u64 id);
    void ScriptFireEvent_141055BF0(void* vm, void* evt, void* args, s32 count, void* a, void* b);
    void Client_BeginJob_14061DB80();
    s32 Client_GetJobHandle_Inner_140609E50();
    void JT_WaitForJobAndOnlyHelpWithJobTypes_14045BF20(s32 job, u64 flags, s64 timeout);
}

struct ConVar138
{
    u8 pad00[0x6c];
    s32 m_nValue;
};

static DECOMP_NOINLINE void Client_GetJobHandle_140609E50(s32* outJob)
{
    *outJob = Client_GetJobHandle_Inner_140609E50();
}

extern "C" __declspec(dllexport) void AgW1dKeep_GetJobHandle(s32* outJob)
{
    Client_GetJobHandle_140609E50(outJob);
}

struct SqArg131
{
    u64 val;
    u32 pad08;
    u32 type;
};

static DECOMP_NOINLINE void Script_Dispatch2c_1407A7EB0(void*, void* evt, void*, void*, void*, u64 a1, u64 a2)
{
    SqArg131 args[2];
    args[0].val = a1;
    args[0].type = 0x220000u;
    args[1].val = a2;
    args[1].type = 0x220000u;
    ScriptFireEvent_141055BF0(g_pClientMgr_14D4151F0, evt, args, 2, nullptr, nullptr);
}

extern "C" __declspec(dllexport) void AgW1dKeep_Dispatch2c(void* a, void* b, void* c, void* d, void* e, u64 f, u64 g)
{
    Script_Dispatch2c_1407A7EB0(a, b, c, d, e, f, g);
}

static DECOMP_NOINLINE void EntityList_Notify_141055BF0(
    void* mgr, void* target, void* args, s32 count, void* a5, void* a6,
    u64 dead7, u64 dead8, u64 dead9, u64 dead10)
{
    (void)dead7; (void)dead8; (void)dead9; (void)dead10;
    EntityList_Notify_Inner_141055BF0(mgr, target, args, count, a5, a6);
}

extern "C" __declspec(dllexport) void AgW1dKeep_Notify(
    void* mgr, void* target, void* args, s32 count, void* a5, void* a6,
    u64 d7, u64 d8, u64 d9, u64 d10)
{
    EntityList_Notify_141055BF0(mgr, target, args, count, a5, a6, d7, d8, d9, d10);
}

struct MemAllocVtbl911
{
    u8 pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc911
{
    MemAllocVtbl911* vtbl;
};

struct UtlMem911
{
    void* m_pMemory;
    u64 m_nAllocCount;
    s64 m_nGrowSize;

    DECOMP_FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                if (!g_pMemAlloc_14D40B538)
                    g_pMemAlloc_14D40B538 = MemAlloc_Get_140462930();
                g_pMemAlloc_14D40B538->vtbl->Free(g_pMemAlloc_14D40B538, m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

    DECOMP_FORCEINLINE ~UtlMem911()
    {
        Purge();
    }
};

struct Obj911
{
    void* m_pVtbl;
    UtlMem911 m_Memory;
    u32 m_nSize;

    DECOMP_NOINLINE ~Obj911();
};

static DECOMP_NOINLINE void Unreg715B_1405C8870(void*, u16 id)
{
    Unreg715B_Inner_1405C8870(id);
}

static DECOMP_NOINLINE u32 SetPause_14089D3A0(void* self, u32 val, u32 mask, bool paused, u64 dead)
{
    (void)dead;
    return SetPause_Inner_14089D3A0(self, val, mask, paused);
}

static DECOMP_NOINLINE void ReadStr6F4_140479FE0(void* msg, char* buf, s32 maxLen, u64 deadR9, void* ctx)
{
    (void)deadR9;
    ReadStr6F4_Inner_140479FE0(msg, buf, maxLen, ctx);
}

extern "C" __declspec(dllexport) void AgW1dKeep_Unreg715B(void* s, u16 id)
{
    Unreg715B_1405C8870(s, id);
}

extern "C" __declspec(dllexport) u32 AgW1dKeep_SetPause(void* s, u32 v, u32 m, bool p, u64 d)
{
    return SetPause_14089D3A0(s, v, m, p, d);
}

extern "C" __declspec(dllexport) void AgW1dKeep_ReadStr6F4(void* msg, char* buf, s32 maxLen, u64 d9, void* ctx)
{
    ReadStr6F4_140479FE0(msg, buf, maxLen, d9, ctx);
}

} // namespace AgW1dLtcg

using namespace AgW1dLtcg;

// @decomp va=0x140715bb0 symbol=Dtor715_140715BB0 status=cleaned name=sub_140715bb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Dtor715_140715BB0(DtorObj715* self)
{
    self->v0 = g_Vtbl715A_14142A9B8;
    self->v10 = g_Vtbl715B_141428970;
    if (self->id != 0xffffu)
    {
        Unreg715A_1405C8910(self, self->id);
        Unreg715B_1405C8870(self, self->id);
        self->id = 0xffffu;
    }
    self->v10 = g_Vtbl715C_1413D6D30;
    self->v0 = g_Vtbl715D_1413CB5F0;
}

// @decomp va=0x14089d5d0 symbol=StatusEffect_SetPauseState_14089D5D0 status=cleaned name=sub_14089d5d0 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 StatusEffect_SetPauseState_14089D5D0(void* self, u32 type, bool paused)
{
    if (!CheckStatusType_14089CB30("StatusEffect_SetPauseStateForAllOfType", self))
        return 0;
    return SetPause_14089D3A0(self, type << 25, 0xfe000000u, paused, 0);
}

// @decomp va=0x140725850 symbol=ShowHudMessage725_140725850 status=cleaned name=sub_140725850 subsys=client_entities
extern "C" DECOMP_NOINLINE void ShowHudMessage725_140725850(void* msg)
{
    void* hud = FindHud725_1406F1780(g_HudMgr725_1422CAE10, "CHudMessage");
    if (hud)
    {
        char buf[0x800];
        ReadStr6F4_140479FE0(msg, buf, 0x800, 0, nullptr);
        ShowMsg725_1407270E0(hud, buf);
    }
}

// @decomp va=0x140911480 symbol=??1Obj911@AgW1dLtcg@@QEAA@XZ status=cleaned name=sub_140911480 subsys=client_entities
DECOMP_NOINLINE Obj911::~Obj911()
{
    m_pVtbl = g_Vtbl911_14147A830;
    m_nSize = 0;
    m_Memory.Purge();
}

// @decomp va=0x1405c2e90 symbol=CHLClient_CheckAndNotify_1405C2E90 status=cleaned name=CHLClient::vfunc_158 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_CheckAndNotify_1405C2E90()
{
    if (!g_bClientReady_168590B3B)
        g_bClientReady_168590B3B = Client_CheckReady_1408DF7B0() ? 1 : g_bClientReady_168590B3B;
    if (g_pClientTarget_1417200A8)
        EntityList_Notify_141055BF0(g_pClientMgr_14D4151F0, g_pClientTarget_1417200A8, nullptr, 0, nullptr, nullptr, 0, 0, 0, 0);
}

// @decomp va=0x1405c2a30 symbol=CHLClient_vfunc131_1405C2A30 status=cleaned name=CHLClient::vfunc_131 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_vfunc131_1405C2A30(void* self, void* target, u64 id)
{
    char buf[20] = {};
    FormatU64_1401DBD00(buf, "%llu", id);
    if (target && g_GlobalObj_141720348)
        Script_Dispatch2c_1407A7EB0(self, g_GlobalObj_141720348, nullptr, nullptr, nullptr,
            reinterpret_cast<u64>(target), reinterpret_cast<u64>(buf));
}

// @decomp va=0x1405c2de0 symbol=CHLClient_vfunc138_1405C2DE0 status=cleaned name=CHLClient::vfunc_138 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_vfunc138_1405C2DE0(void*)
{
    if (g_pConVar_1422C0538->m_nValue != 0)
    {
        g_bClientFlag_14D41474A = 1;
        Client_BeginJob_14061DB80();
        ++g_nClientCount_14D4138D4;
        s32 job;
        Client_GetJobHandle_140609E50(&job);
        JT_WaitForJobAndOnlyHelpWithJobTypes_14045BF20(job, 0, -1);
    }
}
