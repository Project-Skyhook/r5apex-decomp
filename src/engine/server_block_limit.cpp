// @decomp-ltcg
#include "ratio_stats.h"

namespace
{
struct BlockClient
{
    u8 pad[0x3a0];
    RatioStats* stats;
};
struct BlockSender
{
    u8 pad00[0x80];
    BlockClient* client;
    u8 pad88;
    bool high;
    u8 pad8A[0x1e];
    float progress;
};
struct BlockSetting
{
    u8 pad00[0x68];
    float value;
};
extern "C" BlockSetting* g_BlockHigh_1418441B8;
extern "C" BlockSetting* g_BlockRatio_1418431F8;
extern "C" BlockSetting* g_BlockProgress_141841998;
extern "C" BlockSetting* g_BlockLow_1418413F8;
}

// @decomp va=0x140308530 symbol=ServerDataBlockSender_GetLimit status=cleaned subsys=network
extern "C" DECOMP_NOINLINE u32 ServerDataBlockSender_GetLimit(BlockSender* sender)
{
    if (sender->client && sender->client->stats)
    {
        if (sender->high)
            return (u32)g_BlockHigh_1418441B8->value;
        if (RatioStats_GetRatio(sender->client->stats) >= g_BlockRatio_1418431F8->value)
            return (u32)g_BlockHigh_1418441B8->value;
        if (g_BlockProgress_141841998->value < sender->progress)
            return (u32)g_BlockHigh_1418441B8->value;
    }
    return (u32)g_BlockLow_1418413F8->value;
}
