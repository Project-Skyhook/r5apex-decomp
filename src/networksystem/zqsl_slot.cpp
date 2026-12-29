// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Entry
{
    float startTime;
    byte reserved[0x10];
    float endTime;
    int flags;
    int key;
    byte data[0x30];
};
static_assert(sizeof(Entry) == 80, "Entry layout");

struct Setting
{
    byte reserved[0x6c];
    int enabled;
};

extern "C" Entry g_Entries_16073A2D0[32];
extern "C" Setting* g_AllowReplacement_141808808;
extern "C" bool g_UseOverlayTicks_141822D48;
extern "C" float g_OverlayTickInterval_141740D60;
extern "C" int g_OverlayTick_14180A1D4;
extern "C" float g_OverlayTime_14180A140;
}

// @decomp va=0x1402c0980 symbol=FindOverlaySlot_1402C0980 status=cleaned name=FindOverlaySlot subsys=network
extern "C" DECOMP_NOINLINE int FindOverlaySlot_1402C0980(void*, void*, int key)
{
    if (key)
    {
        for (int i = 0; i < 32; ++i)
        {
            if (g_Entries_16073A2D0[i].key == key)
                return i;
        }
    }

    const float now = g_UseOverlayTicks_141822D48
        ? g_OverlayTick_14180A1D4 * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    for (int i = 0; i < 32; ++i)
    {
        if (g_Entries_16073A2D0[i].endTime < now)
            return i;
    }

    if (g_AllowReplacement_141808808->enabled && key < 0x64000000)
    {
        int oldest = -1;
        float time = 0;
        for (int i = 1; i < 32; ++i)
        {
            if (g_Entries_16073A2D0[i].key >= 0x64000000 && (time == 0 || g_Entries_16073A2D0[i].startTime < time))
            {
                time = g_Entries_16073A2D0[i].startTime;
                oldest = i;
            }
        }
        if (oldest != -1)
            return oldest;
    }
    return 0;
}
