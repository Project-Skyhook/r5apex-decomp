// @decomp-flags /fp:fast
// Source Engine: Fullscreen viewport panel show/hide dispatcher (all/active/by-name).
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct ViewportPanel
{
    void** vtable;
};

struct ViewportHost
{
    void** vtable;
    uint8_t pad_0008[0x50];
    ViewportPanel** m_ppPanels; // 0x58
    uint8_t pad_0060[0x10];
    int32_t m_numPanels;        // 0x70
    uint8_t pad_0074[0x0c];
    ViewportPanel* m_pActive;   // 0x80
};

struct FocusMgr
{
    void** vtable;
};
} // namespace

extern "C" FocusMgr* g_pFocusMgr_1693EF490;

// @decomp va=0x140a6c7b0 symbol=FullscreenViewport_ShowPanel_140A6C7B0 status=cleaned name=FullscreenViewport_ShowPanel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FullscreenViewport_ShowPanel_140A6C7B0(
    ViewportHost* self,
    const char* name,
    bool show)
{
    void* basePtr = reinterpret_cast<uint8_t*>(self) - 0x2d0;
    ViewportHost* adjusted = !basePtr ? nullptr : self;
    if (adjusted != reinterpret_cast<ViewportHost*>(g_pFocusMgr_1693EF490))
        reinterpret_cast<void(*)(FocusMgr*)>(g_pFocusMgr_1693EF490->vtable[0x10 / 8])(g_pFocusMgr_1693EF490);

    if (strcmp(name, "all") == 0)
    {
        for (int i = 0; i < self->m_numPanels; ++i)
        {
            reinterpret_cast<void(*)(ViewportHost*, ViewportPanel*, bool)>(self->vtable[0x08 / 8])(
                self, self->m_ppPanels[i], show);
        }
        return;
    }

    ViewportPanel* panel;
    if (strcmp(name, "active") == 0)
        panel = self->m_pActive;
    else
        panel = reinterpret_cast<ViewportPanel*(*)(ViewportHost*, const char*)>(self->vtable[0x28 / 8])(self, name);

    if (panel)
    {
        reinterpret_cast<void(*)(ViewportHost*, ViewportPanel*, bool)>(self->vtable[0x08 / 8])(
            self, panel, show);
    }
}
