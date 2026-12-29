// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from net_ops_fpprecise.cpp ---
namespace ag_u0 {
// Source Engine: Network authentication request helper compiled with /fp:precise.

struct NetConVarP
{
    u8 pad00[0x6c];
    s32 value; // +0x6c
};

extern u8 g_originEnabled;      // 0x1634f1690
extern s32 g_originAuthHandle;  // 0x1634f16a8
extern float g_originNextAuth;  // 0x14c06363c
extern u8 g_originCbFlagA;      // 0x1634f1699
extern u8 g_originCbFlagB;      // 0x1634f169a
extern void* g_originSession;   // 0x1634f16b0
extern u8 g_originRequesting;   // 0x1634f169c
extern u8 g_originHasToken;     // 0x1634f30d8
extern NetConVarP* g_originVar; // 0x141871d58

extern "C" {
    double Plat_FloatTime();                                                                            // 0x140466c00
    void Origin_RegisterEvent(s32 id, void* cb, u8* outFlag);                                           // 0x1410a2ee0
    void Origin_EventHandler();                                                                         // 0x14032ede0
    void Origin_AuthCallback();                                                                         // 0x14032e900
    s32 Origin_RequestAuthAsync(void* sess, const char* id, void* cb, s32 flags, u32 timeout, s64 zero); // 0x1410a3920
    void Net_LogStat(const char* fmt, const char* name, s32 code);                                      // 0x140234980
}

// @decomp va=0x14032f120 symbol=Origin_RequestAuthCode status=cleaned name=sub_14032f120 subsys=network
extern "C" DECOMP_NOINLINE void Origin_RequestAuthCode()
{
    if (!g_originEnabled || g_originAuthHandle != 0)
        return;
    if (g_originNextAuth != 0.0f && (double)g_originNextAuth > Plat_FloatTime())
        return;

    Origin_RegisterEvent(2, (void*)Origin_EventHandler, &g_originCbFlagA);
    Origin_RegisterEvent(3, (void*)Origin_EventHandler, &g_originCbFlagB);

    if (!g_originSession || g_originRequesting || g_originHasToken)
        return;

    g_originRequesting = 1;
    s32 err = Origin_RequestAuthAsync(g_originSession, "TITANFALL2-PC-SERVER", (void*)Origin_AuthCallback, 0, 30000, 0);
    if (err != 0)
    {
        g_originAuthHandle = err;
        if (g_originVar->value != 0)
            Net_LogStat("s_origin.errorLevel.%s.%d:1|c\n", "OriginRequestAuthCode", err);
    }
}
} // namespace ag_u0

// --- Merged from net_ops_fpprecise_2.cpp ---
namespace ag_u1 {
// Source Engine: Network tick send check with precise FP comparisons.

struct INetClient
{
    void** vtable;
};

struct CvarIntNet
{
    u8 pad00[0x6c];
    s32 value; // +0x6c
};

extern INetClient* g_pNetClient;    // 0x141732048
extern u8 g_DisableThrottle;        // 0x163442368
extern CvarIntNet* g_pTickRateCvar; // 0x1418437b8
extern s32 g_TickNum;               // 0x16073ae10
extern f32 g_TickInterval;          // 0x16073b1d0
extern f64 g_NextTickTime;          // 0x14c05f500
extern f64 g_NetCurTime;            // 0x14c01bb08
extern f64 g_NetNextSend;           // 0x141845060
extern "C" s32 __fastcall Net_GetTickDivisor(void); // 0x140309ed0

// @decomp va=0x140309f20 symbol=Net_ShouldSendTick status=cleaned name=Net_ShouldSendTick subsys=network
extern "C" DECOMP_NOINLINE bool Net_ShouldSendTick(bool checkThrottle, s32 frame)
{
    if (checkThrottle && g_pNetClient)
    {
        typedef bool (__fastcall* IsPausedFn)(INetClient*);
        if (!reinterpret_cast<IsPausedFn>(g_pNetClient->vtable[0x90 / 8])(g_pNetClient) && !g_DisableThrottle)
        {
            if (g_pTickRateCvar->value != 0)
            {
                s32 div = Net_GetTickDivisor();
                return (frame % div) == 0;
            }
            if (g_NextTickTime > (f64)((f32)g_TickNum * g_TickInterval))
                return false;
            goto ok;
        }
    }
    if (g_NetCurTime > g_NetNextSend)
        return false;
ok:
    return true;
}
} // namespace ag_u1
