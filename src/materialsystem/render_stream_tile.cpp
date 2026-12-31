#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct TileRegion
{
    byte reserved[0x10];
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
};

struct StreamSlot
{
    int region;
    byte reserved[4];
    const u16* data;
    u32 stamp;
    bool busy;
    byte pad[3];
};

struct StreamSample
{
    const TileRegion* region;
    u32 regionIndex;
    StreamSlot* slot;
    const u16* tileData;
    u16 tileCount;
    int x;
    int y;
};

static_assert(sizeof(TileRegion) == 0x18, "Region stride");
static_assert(sizeof(StreamSlot) == 0x18, "Stream slot stride");

extern "C" float Floor_141201848(float);
extern "C" float g_RenderPositionX_1635A7900;
extern "C" float g_RenderPositionY_1635A7904;
extern "C" float g_TileSizeX_1635A76C4;
extern "C" float g_TileSizeY_1635A76C8;
extern "C" u64 g_RegionCount_1635A7798;
extern "C" TileRegion* g_StreamIndex_1635A7830;
extern "C" StreamSlot g_Slots_1635A7850[4];
}

// @decomp va=0x1403ea200 symbol=FindStreamTile_1403EA200 status=cleaned name=FindStreamTile subsys=rendering
extern "C" DECOMP_NOINLINE void FindStreamTile_1403EA200(StreamSample* sample)
{
    const int x = static_cast<int>(Floor_141201848(g_RenderPositionX_1635A7900 / g_TileSizeX_1635A76C4));
    const int y = static_cast<int>(Floor_141201848(g_RenderPositionY_1635A7904 / g_TileSizeY_1635A76C8));
    sample->x = x;
    sample->y = y;

    u32 index = 0;
    const auto count = static_cast<u32>(static_cast<volatile u64&>(g_RegionCount_1635A7798));
    if (count)
    {
        auto* regions = g_StreamIndex_1635A7830;
        do
        {
            auto* region = &regions[index];
            if (x >= IndexOps::ThroughSimd(region->left) && x < region->right && y >= region->top && y < region->bottom)
            {
                sample->regionIndex = index;
                sample->region = region;
                for (u32 i = 0; i != 4; ++i)
                {
                    auto* slot = &g_Slots_1635A7850[i];
                    sample->slot = slot;
                    if (!slot->busy && slot->region == index)
                    {
                        const u16* cursor = slot->data;
                        int row = region->top;
                        const int bottom = region->bottom;
                        if (row != bottom)
                        {
                            const int left = region->left;
                            const int right = region->right;
                            for (; row != bottom; ++row)
                            {
                                for (int column = IndexOps::ThroughCarry(left); column != right; ++column)
                                {
                                    const u16 num = *cursor++;
                                    const u16* payload = cursor;
                                    _ReadWriteBarrier();
                                    cursor += num * 2;
                                    if (column == x && row == y)
                                    {
                                        sample->tileData = payload;
                                        sample->tileCount = num;
                                        return;
                                    }
                                }
                            }
                        }
                        sample->tileData = nullptr;
                        return;
                    }
                }
                sample->slot = nullptr;
                return;
            }
        } while (++index != count);
    }

    sample->region = nullptr;
    sample->regionIndex = ~0u;
}
