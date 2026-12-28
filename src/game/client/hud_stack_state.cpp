#include "tier0/platform.h"

namespace HudState
{
struct Entry { u8 data[0xb8]; };

extern "C" volatile int g_hudIndex_1656DD2B4;
extern "C" int g_hudKeys_1656DD2B8[1024];
extern "C" Entry g_hudEntries_1656DE2B8[1024];

}

using namespace HudState;

// @decomp va=0x14098f930 symbol=Hud_ReserveEntry_98F930 status=cleaned name=sub_14098f930 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Entry* Hud_ReserveEntry_98F930(int key)
{
    int index = g_hudIndex_1656DD2B4;
    g_hudKeys_1656DD2B8[index] = key;
    g_hudIndex_1656DD2B4 = (g_hudIndex_1656DD2B4 + 1) % 1024;
    return &g_hudEntries_1656DE2B8[index];
}
