// @decomp-flags /fp:precise
// Source Engine: Network tick send check with precise FP comparisons.
#include "tier0/platform.h"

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
