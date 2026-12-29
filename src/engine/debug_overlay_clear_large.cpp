// Source Engine: Clears and frees all active geometry and text debug overlays.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);

FORCEINLINE void FreeData(void* data)
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    g_allocator_14D40B538->free(data);
}

struct Overlay
{
    byte pad[16];
    Overlay* next;
};

struct TextOverlay
{
    byte pad[0x40];
    char* text;
    byte reserved[0x20];
    TextOverlay* next;
};

extern "C" Overlay* g_Overlays_14B37BE50;
extern "C" TextOverlay* g_TextOverlays_14B37BE58;
extern "C" bool g_Grid_14B37B887;
extern "C" byte g_OverlayLock_160676D40[];
extern "C" void (*g_Lock_1412969C0)(void*);
extern "C" void (*g_Unlock_1412969B0)(void*);
extern "C" void DestroyOverlay_140208230(Overlay*);
}

// @decomp va=0x1402085f0 symbol=DebugOverlay_ClearAllOverlays_1402085F0 status=cleaned name=DebugOverlay_ClearAllOverlays subsys=engine_core
extern "C" DECOMP_NOINLINE void DebugOverlay_ClearAllOverlays_1402085F0()
{
    g_Lock_1412969C0(g_OverlayLock_160676D40);
    while (g_Overlays_14B37BE50)
    {
        auto* overlay = g_Overlays_14B37BE50;
        g_Overlays_14B37BE50 = overlay->next;
        DestroyOverlay_140208230(overlay);
    }
    while (g_TextOverlays_14B37BE58)
    {
        auto* __restrict overlay = g_TextOverlays_14B37BE58;
        g_TextOverlays_14B37BE58 = overlay->next;
        if (overlay->text)
        {
            FreeData(overlay->text);
            overlay->text = nullptr;
        }
        SizedDelete_14117FCF0(overlay, sizeof(TextOverlay));
    }
    g_Grid_14B37B887 = false;
    g_Unlock_1412969B0(g_OverlayLock_160676D40);
}
