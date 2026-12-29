// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CHudMenu::vfunc_6, CHudMenu::vfunc_106, and 2 more.
// ---------------------------------------------------------------------------

namespace
{
struct MenuPanel
{
    byte reserved[0x2a8];
    bool showingHint;
    byte hintPadding[0x17];
    float hintStartTime;
    byte menuPadding[0x24];
    int validSlots;
    s64 textHandle;
    bool displayed;
    int pendingSlots;
    float shutoffTime;
    int selection;
    int itemCount;
    bool waitingForMore;
};

struct MessagePanel
{
    byte reserved[0x4c0];
    bool hasMessages;
    byte messagePadding[0x37];
    int activeTitles;
};

struct ClientTime
{
    double realTime;
    double frameTime;
    float currentTime;
};

extern "C" ClientTime* g_ClientTime_14171F448;
extern "C" bool g_MenuActive_14D46CBE0;
extern "C" bool HudElement_ShouldDraw_1406F0D40(void*);
}

// @decomp va=0x140724830 symbol=HudMenu_Reset_140724830 status=cleaned name=CHudMenu::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMenu_Reset_140724830(MenuPanel* menu)
{
    g_MenuActive_14D46CBE0 = false;
    menu->selection = 0;
}

// @decomp va=0x140724850 symbol=HudMenu_UpdateHint_140724850 status=cleaned name=CHudMenu::vfunc_106 subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMenu_UpdateHint_140724850(MenuPanel* menu)
{
    if (menu->showingHint && g_ClientTime_14171F448->currentTime - menu->hintStartTime > 5.0f)
        menu->showingHint = false;
}

// @decomp va=0x140724880 symbol=HudMenu_ShouldDraw_140724880 status=cleaned name=CHudMenu::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE bool HudMenu_ShouldDraw_140724880(MenuPanel* menu)
{
    if (!HudElement_ShouldDraw_1406F0D40(menu) || !menu->displayed)
        return false;

    if (menu->shutoffTime > 0.0f && g_ClientTime_14171F448->realTime >= menu->shutoffTime)
    {
        menu->displayed = false;
        return false;
    }

    return true;
}

// @decomp va=0x140726a00 symbol=HudMessage_ShouldDraw_140726A00 status=cleaned name=CHudMessage::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE bool HudMessage_ShouldDraw_140726A00(MessagePanel* panel)
{
    if (HudElement_ShouldDraw_1406F0D40(panel) && (panel->hasMessages || panel->activeTitles))
        return true;
    return false;
}

