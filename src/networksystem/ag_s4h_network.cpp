// Source Engine: Network system tick synchronization, connection setup, and user identity updates.
#include "tier0/platform.h"
#include <string.h>

// ---- Shared ConVar / engine wrapper layouts ----
struct NetConVarInner
{
    u8 pad00[0x58];
    const char* strVal; // +0x58
    u8 pad60[0x08];
    float fVal;         // +0x68
    s32 iVal;           // +0x6c
};

struct NetConVarWrap
{
    u8 pad00[0x38];
    s32 flags;             // +0x38
    u8 pad3c[0x0c];
    NetConVarInner* inner; // +0x48
};

// ---- 0x1402d9b40: Net_FlushPendingTicks ----
struct NetTickClient
{
    u8 pad00[0xb0];
    float lastTime;       // +0xb0
    u8 history[0x90];     // +0xb4
    s32 tickInt;          // +0x144
    u8 pad148[0x18];
    u8 isDemo;            // +0x160
    u8 pad161[0x1a3];
    float curTickTime;    // +0x304
    float prevTickTime;   // +0x308
    u8 pad30c[0x189ac];
    u8 useTickInt;        // +0x18cb8
    u8 pad18cb9[3];
    s32 pendingTicks;     // +0x18cbc
    u8 pad18cc0[8];
    float interpAmount;   // +0x18cc8
};

struct NetClockVtbl
{
    u8 pad00[0x128];
    bool (*IsPaused)(void*);
};

struct NetClockObj
{
    NetClockVtbl* vtbl;
};

extern u8 g_netTickCritSec[];     // 0x16073ad28
extern float g_netTickInterval;   // 0x141740d60
extern float g_netClientTime;     // 0x141809db0
extern u8 g_netInterpEnabled;     // 0x14b37d969
extern NetClockObj g_netClockObj; // 0x141741310
extern float g_netInterpOut;      // 0x141809dd0

extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs); // __imp_EnterCriticalSection
    __declspec(dllimport) void LeaveCriticalSection(void* cs); // __imp_LeaveCriticalSection
    void Net_AdvanceHistory(void* h, s32 n);                   // 0x14020d030
}

// @decomp va=0x1402d9b40 symbol=Net_FlushPendingTicks status=cleaned name=sub_1402d9b40 subsys=network
extern "C" DECOMP_NOINLINE void Net_FlushPendingTicks(NetTickClient* self)
{
    EnterCriticalSection(g_netTickCritSec);
    s32 ticks = self->pendingTicks;
    self->pendingTicks = 0;
    LeaveCriticalSection(g_netTickCritSec);
    if (ticks <= 0)
        return;

    Net_AdvanceHistory(self->history, ticks);
    self->prevTickTime = self->curTickTime;
    self->curTickTime = (float)ticks * g_netTickInterval;
    if (self->useTickInt)
        g_netClientTime = (float)self->tickInt * g_netTickInterval;
    else
        g_netClientTime = self->lastTime;

    if (!self->isDemo && g_netInterpEnabled && !g_netClockObj.vtbl->IsPaused(&g_netClockObj))
        g_netInterpOut = self->interpAmount;
    else
        g_netInterpOut = 0.0f;
}

// ---- 0x140333300: Net_StartConnect ----
struct NetEngineVtbl
{
    u8 pad00[0x78];
    void (*SetFloat)(void*, float);
    void (*Cmd)(void*, s32);
};

struct NetEngineObj
{
    NetEngineVtbl* vtbl;
};

struct NetConnFlags
{
    u8 active;  // +0x00 (0x1418512e6)
    u8 busy;    // +0x01 (0x1418512e7)
    u8 pad02[2];
    u8 flag2ea; // +0x04 (0x1418512ea)
};

extern NetConnFlags g_connFlags; // 0x1418512e6
extern NetConVarWrap g_cvConnA;  // 0x14173e0d0
extern NetConVarWrap g_cvConnB;  // 0x141840550
extern u8 g_connBuf[];           // 0x1418510e8
extern s32 g_connField1f8;       // 0x1418511f8
extern s32 g_connState;          // 0x1418600c8
extern u64 g_connToken64;        // 0x1418510f0
extern float g_connTime;         // 0x14185125c
extern u8 g_connMode;            // 0x1418510ec
extern char g_connHost[0x40];    // 0x1418600cc
extern char g_connPass[0x40];    // 0x14186010c
extern s32 g_connCounterA;       // 0x14185fefc
extern s32 g_connCounterB;       // 0x14185ff00
extern NetEngineObj* g_pConnEng; // 0x14173e758

extern "C" {
    void* Net_Memset(void* dst, s32 val, size_t len);        // 0x14119ffd0
    u64 Net_Strtoull(const char* s, char** end, s32 base);   // 0x1411adddc
    char* Net_Strncpy(char* dst, const char* src, size_t n); // 0x1411bd6d0
}

// @decomp va=0x140333300 symbol=Net_StartConnect status=cleaned name=sub_140333300 subsys=network
extern "C" DECOMP_NOINLINE void Net_StartConnect(const char* host)
{
    if (g_connFlags.active && g_connFlags.busy)
        return;

    const char* pass;
    if (g_cvConnA.flags & 0x1000)
        pass = "FCVAR_NEVER_AS_STRING";
    else
        pass = g_cvConnA.inner->strVal ? g_cvConnA.inner->strVal : "";

    Net_Memset(g_connBuf, 0, 0xf3d0);
    g_connField1f8 = 0;
    g_connState = 3;

    const char* tokenStr;
    if (g_cvConnB.flags & 0x1000)
        tokenStr = "FCVAR_NEVER_AS_STRING";
    else
        tokenStr = g_cvConnB.inner->strVal ? g_cvConnB.inner->strVal : "";

    g_connToken64 = Net_Strtoull(tokenStr, nullptr, 0);
    g_connTime = 0.0f;
    g_connMode = 2;
    Net_Strncpy(g_connHost, host, 0x40);
    g_connHost[0x3f] = '\0';
    Net_Strncpy(g_connPass, pass, 0x40);
    g_connPass[0x3f] = '\0';
    g_connCounterA++;
    g_connCounterB++;
    *(s32*)g_connBuf = 0;
    g_connFlags.active = 1;
    g_connFlags.busy = 1;
    g_connFlags.flag2ea = 0;
    g_pConnEng->vtbl->Cmd(g_pConnEng, 0);
}

// ---- 0x14034d450: Net_SyncUserIdentity ----
struct NetUserEngVtbl
{
    u8 pad00[0x70];
    void (*SetString)(void*, const char*);
};

struct NetUserEngObj
{
    NetUserEngVtbl* vtbl;
};

struct NetResetObjVtbl
{
    u8 pad00[0x18];
    void (*SetString)(void*, const char*);
};

struct NetResetObj
{
    u8 pad00[0x40];
    NetResetObjVtbl* vtbl; // +0x40
    u8 pad48[0x08];
    const char* defVal;    // +0x50
};

extern NetConVarWrap g_cvUserIdA;     // 0x141840550
extern NetConVarWrap g_cvUserIdB;     // 0x1418404b0
extern char g_userIdBuf[0x24];        // 0x16710a748
extern char g_userTagBuf[0x18];       // 0x14c18f028
extern NetUserEngObj* g_pUserIdEng;   // 0x1418708e8
extern s32 g_userIdDirtyFlag;         // 0x141845e68
extern NetResetObj* g_pUserResetObj;  // 0x141735468
extern NetConVarInner* g_cvCooldown;  // 0x14173f668
extern float g_userRetryTime;         // 0x141716e58

extern "C" {
    s32 Net_Snprintf(char* dst, size_t sz, const char* fmt, ...); // 0x14047cbe0
    void Net_DisconnectAndClear();                                // 0x140334430
}

// @decomp va=0x14034d450 symbol=Net_SyncUserIdentity status=cleaned name=sub_14034d450 subsys=network
extern "C" DECOMP_NOINLINE void Net_SyncUserIdentity()
{
    const char* idStr;
    if (g_cvUserIdA.flags & 0x1000)
        idStr = "FCVAR_NEVER_AS_STRING";
    else
        idStr = g_cvUserIdA.inner->strVal ? g_cvUserIdA.inner->strVal : "";

    char buf[0x24];
    Net_Snprintf(buf, 0x24, idStr);

    if (strcmp(buf, g_userIdBuf) == 0)
        return;

    Net_Strncpy(g_userIdBuf, buf, 0x24);
    g_userIdBuf[0x23] = '\0';

    const char* tagStr;
    if (g_cvUserIdB.flags & 0x1000)
        tagStr = "FCVAR_NEVER_AS_STRING";
    else
        tagStr = g_cvUserIdB.inner->strVal ? g_cvUserIdB.inner->strVal : "";

    Net_Strncpy(g_userTagBuf, tagStr, 0x18);
    g_userTagBuf[0x17] = '\0';
    g_userIdDirtyFlag = 0;
    g_pUserIdEng->vtbl->SetString(g_pUserIdEng, "");
    g_pUserResetObj->vtbl->SetString(&g_pUserResetObj->vtbl, g_pUserResetObj->defVal);
    g_userRetryTime = -g_cvCooldown->fVal;
    if (strcmp(g_userIdBuf, "0") == 0)
        Net_DisconnectAndClear();
}
