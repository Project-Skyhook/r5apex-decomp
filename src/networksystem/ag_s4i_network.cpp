// Source Engine: networking initialization, matchmaking filter, and hibernation state updates.
#include "tier0/platform.h"
#include <string.h>

// =========================================================================
// 0x1405b9d10 (282 B) - CHLClient::Init
// =========================================================================
struct CPUInfo_s4i
{
    u8 pad00[0x04];
    u8 flags; // +0x04
};

struct IRegObjVtbl_s4i
{
    u8 pad00[0x50];
    void (*Register)(void*, void*, s32); // +0x50
};
struct IRegObj_s4i { IRegObjVtbl_s4i* vtbl; };

struct IPredObjVtbl_s4i
{
    u8 pad00[0xa8];
    void (*SetCallback)(void*, void*); // +0xa8
};
struct IPredObj_s4i { IPredObjVtbl_s4i* vtbl; };

struct IHookObjVtbl_s4i
{
    u8 pad00[0x140];
    void (*AddHook)(void*, void*); // +0x140
};
struct IHookObj_s4i { IHookObjVtbl_s4i* vtbl; };

extern u8 g_bMathInit_s4i;          // 0x14d403a2a
extern void* g_pCvar_s4i;           // 0x14d40b300
extern void* g_defaultCvar_s4i;     // 0x141f0ec60
extern void* g_pGameGlobals_s4i;    // 0x14171f448
extern s32 g_nInitCount_s4i;        // 0x14d40b2d4
extern IRegObj_s4i* g_pRegObj_s4i;  // 0x14d40b2f8
extern u8 g_bRegDone_s4i;           // 0x168590dfe
extern void* g_regItems_s4i[4];     // 0x14d4eb6c0
extern IPredObj_s4i* g_pPredObj_s4i;// 0x14d40b378
extern u64 g_predCallbackData_s4i;  // 0x14c1df2f0
extern IHookObj_s4i* g_pHookObj_s4i;// 0x14d40b330

extern "C" {
    CPUInfo_s4i* GetCPUInfo_s4i();                  // 0x140463890
    void Error_SSE_s4i(const char* fmt, ...);       // 0x140464c60
    void MathLib_Init_s4i(float a, float b);        // 0x1404271f0
    void RandomSeed_s4i(s32 seed);                  // 0x140430db0
    void Client_HookFn_s4i();                       // 0x1405b9cf0
    void Thread_SetMode_s4i(s32 mode, s32 arg);     // 0x14046f2a0
}

// @decomp va=0x1405b9d10 symbol=CHLClient__Init status=cleaned name=CHLClient__Init subsys=network
extern "C" DECOMP_NOINLINE s32 CHLClient__Init(void* self, void* factory, void* globals)
{
    if (!g_bMathInit_s4i)
    {
        if ((GetCPUInfo_s4i()->flags & 0x18) != 0x18)
            Error_SSE_s4i("SSE and SSE2 are required.");
        g_bMathInit_s4i = 1;
        MathLib_Init_s4i(2.2f, 2.2f);
        RandomSeed_s4i(0x31415926);
    }

    g_pGameGlobals_s4i = globals;
    if (!g_pCvar_s4i)
        g_pCvar_s4i = &g_defaultCvar_s4i;
    g_nInitCount_s4i++;

    if (g_pRegObj_s4i && !g_bRegDone_s4i)
    {
        for (s32 i = 0; i < 4; ++i)
            g_pRegObj_s4i->vtbl->Register(g_pRegObj_s4i, g_regItems_s4i[i], i);
        g_bRegDone_s4i = 1;
    }

    g_predCallbackData_s4i = 4;
    g_pPredObj_s4i->vtbl->SetCallback(g_pPredObj_s4i, &g_predCallbackData_s4i);
    g_pHookObj_s4i->vtbl->AddHook(g_pHookObj_s4i, (void*)&Client_HookFn_s4i);
    Thread_SetMode_s4i(8, 0);
    return 1;
}

// =========================================================================
// 0x1402477b0 (249 B) - Matchmaking_RemoveRejectedServer
// =========================================================================
struct NetConVar_s4i
{
    u8 pad00[0x6c];
    s32 value; // +0x6c
};

struct NetAdrMatch_s4i
{
    s32 type;   // +0x00
    u8 ip[16];  // +0x04
    u16 port;   // +0x14
    u8 pad16;
    u8 flag;    // +0x17
};

#pragma pack(push, 1)
struct RejectedEntry_s4i
{
    u8 active;          // +0x00
    u8 pad01[3];
    NetAdrMatch_s4i adr;// +0x04
    u8 pad1c[0x34];
}; // size 0x50

struct MatchSession_s4i
{
    u8 active;                  // +0x00
    u8 pad01[0xf513];
    RejectedEntry_s4i list[10]; // +0xf514
    s32 count;                  // +0xf834
    u8 padf838[0x08];
}; // size 0xf840
#pragma pack(pop)

extern MatchSession_s4i g_matchSessions_s4i[0x82];  // 0x162c612e8
extern NetConVar_s4i* g_matchDebugVar_s4i;          // 0x141735178

extern "C" {
    void Match_LogRemoved_s4i(const NetAdrMatch_s4i* adr);  // 0x140264300
    void Match_DumpRejected_s4i(MatchSession_s4i* sess);    // 0x1402476e0
}

static inline bool NetAdr_Eq_s4i(const NetAdrMatch_s4i* a, const NetAdrMatch_s4i* b)
{
    if (b->type != a->type)
        return false;
    if (a->flag != b->flag)
        return false;
    if (a->type == 1)
        return true;
    if (a->type != 2)
        return false;
    if (a->port != b->port)
        return false;
    if (memcmp(a->ip, b->ip, 16) != 0)
        return false;
    return true;
}

// @decomp va=0x1402477b0 symbol=Matchmaking_RemoveRejectedServer status=cleaned name=Matchmaking_RemoveRejectedServer subsys=network
extern "C" DECOMP_NOINLINE void Matchmaking_RemoveRejectedServer(const NetAdrMatch_s4i* adr)
{
    MatchSession_s4i* found = nullptr;
    for (u32 i = 0; i < 0x82; ++i)
    {
        if (g_matchSessions_s4i[i].active)
        {
            found = &g_matchSessions_s4i[i];
            break;
        }
    }
    if (!found)
        return;

    for (s32 i = 0; i < found->count; ++i)
    {
        if (found->list[i].active && NetAdr_Eq_s4i(adr, &found->list[i].adr))
        {
            if (i >= 0)
            {
                Match_LogRemoved_s4i(adr);
                found->list[i].active = 0;
                if (g_matchDebugVar_s4i->value != 0)
                    Match_DumpRejected_s4i(found);
            }
            return;
        }
    }
}

// =========================================================================
// 0x140312a90 (319 B) - Update server hibernation state
// =========================================================================
struct ClientHib_s4i
{
    u8 pad00[0x3b0];
    s32 nSignonState;   // +0x3b0
    u8 pad3b4[0x1ec];
    u8 bIsBot;          // +0x5a0
    u8 pad5a1[0x49f1f];
}; // size 0x4a4c0

struct EngineHibVtbl_s4i
{
    u8 pad00[0x28];
    void (*Flush)(void*, s32);           // +0x28
    u8 pad30[0xa8];
    void (*SetHibernating)(void*, bool); // +0xd8
};
struct EngineHibObj_s4i { EngineHibVtbl_s4i* vtbl; };

extern u8 g_bCanHibernate_s4i;                  // 0x162c61208
extern u8 g_bHibFlag_s4i;                       // 0x14b3cb767
extern u8 g_bHibFlush_s4i;                      // 0x1634de419
extern bool g_bHibernating_s4i;                 // 0x1634f13e0
extern s32 g_nHibMaxClients_s4i;                // 0x16073b1bc
extern s32 g_nServerState_s4i;                  // 0x141736124
extern ClientHib_s4i g_hibClients_s4i[];        // 0x16073b200
extern NetConVar_s4i* g_sv_hibernate_when_empty_s4i; // 0x141844438
extern u8 g_hibObj_s4i[1];                      // 0x16073ae00
extern u8 g_hibArg_s4i[1];                      // 0x16073ae15
extern EngineHibObj_s4i* g_pEngineHib_s4i;      // 0x141732048

extern "C" {
    void Client_Disconnect_s4i(ClientHib_s4i* c, s32 reason, const char* msg); // 0x1403049c0
    void Hib_Notify_s4i(void* obj, void* arg);                                 // 0x140312bd0
}

// @decomp va=0x140312a90 symbol=SV_UpdateHibernation status=cleaned name=sub_140312a90 subsys=network
extern "C" DECOMP_NOINLINE void SV_UpdateHibernation()
{
    if (!g_bCanHibernate_s4i)
        return;

    bool hasHuman = false;
    for (s32 i = 0; i < g_nHibMaxClients_s4i; ++i)
    {
        if (g_hibClients_s4i[i].nSignonState >= 2 && !g_hibClients_s4i[i].bIsBot)
        {
            hasHuman = true;
            break;
        }
    }

    bool shouldHibernate = (g_sv_hibernate_when_empty_s4i->value != 0) && !hasHuman;
    if (g_bHibernating_s4i == shouldHibernate)
        return;

    g_bHibernating_s4i = shouldHibernate;
    if (shouldHibernate)
    {
        ClientHib_s4i* c = g_hibClients_s4i;
        for (s32 i = 0; i < g_nHibMaxClients_s4i; ++i, ++c)
        {
            if (c->bIsBot && c->nSignonState >= 2)
                Client_Disconnect_s4i(c, 2, "Punting bot, server is hibernating");
        }
        if (g_bHibFlag_s4i)
            g_nServerState_s4i = 6;
        Hib_Notify_s4i(g_hibObj_s4i, g_hibArg_s4i);
    }

    if (g_bHibFlush_s4i)
        g_pEngineHib_s4i->vtbl->Flush(g_pEngineHib_s4i, 0);
    g_pEngineHib_s4i->vtbl->SetHibernating(g_pEngineHib_s4i, g_bHibernating_s4i);
}
