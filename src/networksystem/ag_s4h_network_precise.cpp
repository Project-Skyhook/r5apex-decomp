// @decomp-flags /fp:precise
// Source Engine: Network authentication request helper compiled with /fp:precise.
#include "tier0/platform.h"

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
