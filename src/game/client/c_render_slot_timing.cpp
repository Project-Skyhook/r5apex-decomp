// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <float.h>

namespace
{
struct Slot
{
    u32 mode : 5;
    u32 flags : 27;
    u32 reserved;
    float start;
    float duration;
};
struct Globals { byte pad[16]; float time; };
extern "C" Globals* g_Globals_14171F448;
}

// @decomp va=0x1405c5430 symbol=UpdateRenderSlot_1405C5430 status=cleaned name=UpdateRenderSlot subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateRenderSlot_1405C5430(Slot* slot, int mode, float start, float duration)
{
    bool automatic = start == FLT_MAX;
    int previous = slot->mode;
    switch (mode)
    {
    case 15:
    case 16:
        if (automatic)
            start = g_Globals_14171F448->time;
        break;
    case 5:
    case 7:
        if (automatic)
            start = g_Globals_14171F448->time;
        duration = 4.0f;
        break;
    case 6:
    case 8:
        if (automatic)
            start = g_Globals_14171F448->time;
        duration = 1.0f;
        break;
    }
    slot->mode = mode;
    if (previous != mode || !automatic)
    {
        slot->start = start;
        slot->duration = duration;
    }
}
