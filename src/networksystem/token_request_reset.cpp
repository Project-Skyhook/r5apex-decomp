#include "tier0/platform.h"

namespace OriginRefreshServerToken
{
extern "C"
{
void Matchmaking_AbortSearchHandle(u32);
extern u32 g_Handle1_1634F1710;
extern u32 g_Handle2_1634F1B70;
extern u8 g_Ready1_1634F30D8;
extern double g_RequestTimes_1634F16C8[2];
extern u8 g_RequestFlags_1634F169C[3];
extern char g_NucleusToken_1634F31D8[];
extern int g_Interval_1634F16D8;
}

// @decomp va=0x1403301d0 symbol=ResetTokenRequests_1403301D0 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void ResetTokenRequests_1403301D0()
{
    Matchmaking_AbortSearchHandle(g_Handle1_1634F1710);
    Matchmaking_AbortSearchHandle(g_Handle2_1634F1B70);
    g_Ready1_1634F30D8 = 0;
    g_RequestTimes_1634F16C8[0] = g_RequestTimes_1634F16C8[1] = 0;
    g_RequestFlags_1634F169C[2] = g_RequestFlags_1634F169C[1] = g_RequestFlags_1634F169C[0] = 0;
    g_NucleusToken_1634F31D8[0] = 0;
    g_Interval_1634F16D8 = 0;
}
}
