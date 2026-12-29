#include "tier0/platform.h"

namespace {
struct Button;
struct Menu;

template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}

struct Button
{
    void** methods;
    byte reserved[0x468];
    Menu* menu;
    int initialX;
    int initialY;
    byte flags;
    byte reserved2[7];
    void* image;
};

struct Input;
struct PanelManager;

extern "C" Input* g_Input_14D40B3B8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void ResetButton_140497E90(Button*);
extern "C" void SetSelected_140497C50(Button*, bool);

static FORCEINLINE void ScreenToLocal(Button* button, int& x, int& y)
{
    auto manager = g_PanelManager_14D40B358;
    auto managerMethods = *reinterpret_cast<void***>(manager);
    auto handle = Invoke<0, void*>(button);
    int panelX, panelY;
    reinterpret_cast<void (*)(PanelManager*, void*, int*, int*)>(managerMethods[19])(manager, handle, &panelX, &panelY);
    x -= panelX;
    y -= panelY;
}

static FORCEINLINE int Width(Button* button)
{
    int panelWidth, panelHeight;
    auto manager = g_PanelManager_14D40B358;
    auto managerMethods = *reinterpret_cast<void***>(manager);
    auto handle = Invoke<0, void*>(button);
    reinterpret_cast<void (*)(PanelManager*, void*, int*, int*)>(managerMethods[12])(manager, handle, &panelWidth, &panelHeight);
    return panelWidth;
}

static_assert(offsetof(Button, image) == 0x488, "button image offset");
}

// @decomp va=0x1404bbbc0 symbol=FrameSystemButton_Activate_1404BBBC0 status=cleaned name=vgui::FrameSystemButton::DoClick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameSystemButton_Activate_1404BBBC0(Button* button)
{
    if ((button->flags & 1) && button->image)
    {
        int x, y;
        Invoke<8, void>(g_Input_14D40B3B8, &x, &y);

        ScreenToLocal(button, x, y);
        auto image = button->image;
        int imageWidth;
        int imageHeight;
        Invoke<2, void>(image, &imageWidth, &imageHeight);
        int panelWidth = Width(button);
        if (x <= panelWidth - imageWidth - 2 || Invoke<323, int>(button) <= 1)
        {
            ResetButton_140497E90(button);
            return;
        }
    }
    auto menu = button->menu;
    if (!menu)
        return;
    if (Invoke<39, bool>(menu))
    {
        Invoke<325, void>(button);
        return;
    }
    if (!Invoke<63, bool>(button->menu))
        return;
    Invoke<139, void>(button->menu);
    Invoke<239, void>(button->menu, button, button->initialX, button->initialY, false);
    Invoke<65, void>(button);
    Invoke<321, void>(button, button->menu);
    SetSelected_140497C50(button, true);
    Invoke<38, void>(button->menu, true);
    Invoke<15, void>(button->menu, false);
}
