#include "tier0/platform.h"

namespace {
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct Panel
{
    void** methods;
    byte reserved[0xe0];
    u32 delegate;
};
struct VGui;
struct PanelManager;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" s64 g_DraggingSlider_1417386C8;
extern "C" bool IsInputTarget_1404C5740(void*);

static FORCEINLINE Panel* ResolveDraggedPanel(s64 handle)
{
    if (handle != -1)
    {
        auto resolved = Invoke<19, void*>(g_VGui_14D40B3C0, handle);
        if (resolved)
            return Invoke<78, Panel*>(g_PanelManager_14D40B358, resolved, g_Module_167F4FAF0);
    }
    return nullptr;
}
struct HandleEntry
{
    u32 serial;
    u32 reserved;
    Panel* panel;
};

extern "C" HandleEntry* g_GroupEntries_1641E4F28;
extern "C" u32 g_GroupCapacity_1641E4F40;

static FORCEINLINE Panel* ResolvePanel(u32 handle)
{
    if (handle != 0xffffffff)
    {
        const auto index = handle & 0xfffff;
        if (index < g_GroupCapacity_1641E4F40)
        {
            const auto& entry = g_GroupEntries_1641E4F28[index];
            const u32 serial = entry.serial;
            if ((serial & 0x7fffffff) == handle >> 20 && static_cast<int>(serial) >= 0)
                return entry.panel;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1404c5b30 symbol=Panel_OnKeyPressed_1404C5B30 status=cleaned name=vgui::Panel::OnKeyPressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_OnKeyPressed_1404C5B30(Panel* panel, int key)
{
    if (ResolveDraggedPanel(g_DraggingSlider_1417386C8))
    {
        auto dragging = ResolveDraggedPanel(g_DraggingSlider_1417386C8);
        const auto* state = Invoke<164, const byte*>(dragging);
        const bool active = state[3] != 0;
        dragging = ResolveDraggedPanel(g_DraggingSlider_1417386C8);
        Invoke<208, void>(dragging, true, key, false);
        if (active)
            return;
    }
    if (!IsInputTarget_1404C5740(Invoke<0, void*>(panel)) ||
        Invoke<84, bool>(panel) ||
        !Invoke<144, bool>(panel))
        return;
    if (Invoke<83, bool>(panel))
    {
        auto target = ResolvePanel(panel->delegate);
        if (Invoke<13, bool>(target, key, panel))
            return;
    }
    Invoke<112, void>(panel, key);
}

