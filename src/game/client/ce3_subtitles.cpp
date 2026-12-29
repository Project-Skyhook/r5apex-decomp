#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CHudSubtitles::vfunc_8 (ShouldDrawHudSubtitles).
// ---------------------------------------------------------------------------

namespace
{
struct SubtitlePanel
{
    byte reserved[0x283];
    bool paused;
    byte reserved2[0xc];
    float pausedAt;
    float adjustedTime;
    byte reserved3[0x41c - 0x298];
    bool active;
};

struct HudSubtitles
{
    byte reserved[0x328];
    SubtitlePanel* panel;
    bool paused;
};

struct Engine
{
    struct Methods
    {
        void* reserved[246];
        bool (*IsPaused)(Engine*);
    }* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" double Plat_FloatTime();
extern "C" bool ShouldDrawHudElement_1406F0D40(HudSubtitles*);
}

// @decomp va=0x1406fa940 symbol=ShouldDrawHudSubtitles status=cleaned name=CHudSubtitles::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldDrawHudSubtitles(HudSubtitles* hud)
{
    const bool paused = g_Engine_14D415040->methods->IsPaused(g_Engine_14D415040);
    if (hud->paused != paused)
    {
        auto* panel = hud->panel;
        _ReadWriteBarrier();
        hud->paused = paused;
        if (panel && panel->paused != paused)
        {
            panel->paused = paused;
            const double time = Plat_FloatTime();
            if (!paused)
            {
                const double adjusted = panel->adjustedTime;
                const double began = panel->pausedAt;
                panel->adjustedTime = static_cast<float>(time - began + adjusted);
            }
            else
                panel->pausedAt = static_cast<float>(time);
        }
    }

    auto* panel = hud->panel;
    const bool active = panel && panel->active;
    const bool allowed = ShouldDrawHudElement_1406F0D40(hud);
    return !allowed ? false : active;
}

