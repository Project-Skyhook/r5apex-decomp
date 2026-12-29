// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: CIVDebugOverlay::ClearExpiredTextOverlays implementation.
#include "tier0/platform.h"

namespace
{
struct TextOverlay
{
    byte reserved[0x40];
    char* text;
    float endTime;
    int endTick, endFrame;
    byte pad[0x14];
    TextOverlay* next;
};
struct RenderState
{
    void** methods;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" byte g_OverlayLock_160676D40[];
extern "C" TextOverlay* g_TextOverlays_14B37BE58;
extern "C" int g_OverlayTick_14B37C504, g_OverlayFrame_14B37BCC4;
extern "C" bool g_SkipLocalOverlay_14180A1F0, g_DebugOutput_14B37D969, g_OverlayEnabled_16073AEE8;
extern "C" RenderState g_RenderState_141741310;
extern "C" bool g_UseOverlayTicks_141822D48;
extern "C" float g_OverlayTickInterval_141740D60;
extern "C" int g_OverlayTick_14180A1D4;
extern "C" float g_OverlayTime_14180A140;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

static FORCEINLINE bool IsExpired(const TextOverlay* overlay)
{
    if (overlay->endTick != -1)
        return overlay->endTick < g_OverlayTick_14B37C504;
    if (overlay->endFrame != -1)
        return overlay->endFrame < g_OverlayFrame_14B37BCC4;
    if (overlay->endTime == 0.01023f)
        return false;
    if (g_SkipLocalOverlay_14180A1F0 || !g_DebugOutput_14B37D969 ||
        reinterpret_cast<bool (*)(RenderState*)>(g_RenderState_141741310.methods[0x128 / sizeof(void*)])(&g_RenderState_141741310))
    {
        if (!g_OverlayEnabled_16073AEE8)
            return false;
    }
    const float current = g_UseOverlayTicks_141822D48
        ? float(g_OverlayTick_14180A1D4) * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    return current >= overlay->endTime;
}
}

// @decomp va=0x140209230 symbol=ClearExpiredTextOverlays_140209230 status=cleaned name=CIVDebugOverlay::ClearExpiredTextOverlays subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearExpiredTextOverlays_140209230(void*)
{
    EnterCriticalSection(g_OverlayLock_160676D40);
    TextOverlay* previous = nullptr;
    auto* overlay = g_TextOverlays_14B37BE58;
    while (overlay)
    {
        if (IsExpired(overlay))
        {
            auto* next = overlay->next;
            if (previous)
            {
                previous->next = next;
                next = overlay->next;
            }
            else
                g_TextOverlays_14B37BE58 = next;
            if (auto* text = overlay->text)
            {
                auto* allocator = g_Allocator_14D40B538;
                if (!allocator)
                {
                    allocator = CreateAllocator_140462930();
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->Free(text);
                overlay->text = nullptr;
            }
            SizedDelete_14117FCF0(overlay, sizeof(TextOverlay));
            overlay = next;
        }
        else
        {
            previous = overlay;
            overlay = overlay->next;
        }
    }
    LeaveCriticalSection(g_OverlayLock_160676D40);
}
