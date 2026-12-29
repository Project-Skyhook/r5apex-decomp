// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: UpdateOverlayEndTimes implementation.
#include "tier0/platform.h"

namespace
{
struct Overlay
{
    byte reserved[8];
    float endTime;
    Overlay* next;
};
struct TextOverlay
{
    byte reserved[0x48];
    float endTime;
    byte padding[0x1c];
    TextOverlay* next;
};

extern "C" byte g_OverlayLock_160676D40[];
extern "C" Overlay* g_Overlays_14B37BE50;
extern "C" TextOverlay* g_TextOverlays_14B37BE58;
extern "C" bool g_UseOverlayTicks_141822D48;
extern "C" float g_OverlayTickInterval_141740D60;
extern "C" int g_OverlayTick_14180A1D4;
extern "C" float g_OverlayTime_14180A140;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

FORCEINLINE float GetNextOverlayTime()
{
    const float current = g_UseOverlayTicks_141822D48
        ? float(g_OverlayTick_14180A1D4) * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    return g_OverlayTickInterval_141740D60 + current;
}
}

// @decomp va=0x140208510 symbol=UpdateOverlayEndTimes_140208510 status=cleaned name=UpdateOverlayEndTimes subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateOverlayEndTimes_140208510()
{
    EnterCriticalSection(g_OverlayLock_160676D40);
    constexpr float nextFrame = 0.01023f;
    for (auto* item = g_Overlays_14B37BE50; item; item = item->next)
    {
        if (item->endTime == nextFrame)
            item->endTime = GetNextOverlayTime();
    }
    for (auto* item = g_TextOverlays_14B37BE58; item; item = item->next)
    {
        if (item->endTime == nextFrame)
            item->endTime = GetNextOverlayTime();
    }
    LeaveCriticalSection(g_OverlayLock_160676D40);
}


