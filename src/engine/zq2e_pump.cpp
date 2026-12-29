#define WIN32_LEAN_AND_MEAN
#include "tier0/platform.h"
#include <windows.h>

namespace
{
struct Setting
{
    byte pad[0x6c];
    int value;
};
struct Input
{
    struct Methods
    {
        void* slots[17];
        void (*Dispatch)(Input*, void (*)(void*));
    }* methods;
};
struct Button
{
    u64 reserved;
    u64 binding;
    u64 unknown;
    unsigned downTime;
    byte flags[6];
    bool held;
};
struct Event
{
    u64 binding;
    int button;
    bool held;
};
static_assert(sizeof(Button) == 40, "Button size");
extern "C" Setting* g_Setting_141743FE8;
extern "C" void (*g_Pump_14C1DF310)();
extern "C" Input* g_Input_14D40B380;
extern "C" void HandleEvent_140298120(void*);
extern "C" unsigned Milliseconds_140466C70();
extern "C" u16 g_Count_14B37C970;
extern "C" int g_Active_14B37CA70[];
extern "C" Button g_Buttons_160676EE0[];
extern "C" void SendEvent_1402427A0(Event*);
}

// @decomp va=0x1403433d0 symbol=EngineAPI_PumpMessages_1403433D0 status=cleaned name=CEngineAPI::PumpMessages subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineAPI_PumpMessages_1403433D0()
{
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_Setting_141743FE8->value)
        g_Pump_14C1DF310();
    g_Input_14D40B380->methods->Dispatch(g_Input_14D40B380, HandleEvent_140298120);
    unsigned now = Milliseconds_140466C70();
    for (int i = 0; i < g_Count_14B37C970; ++i)
    {
        int index = g_Active_14B37CA70[i];
        auto& button = g_Buttons_160676EE0[index];
        Event event = {};
        float delay = index == 121 ? 1.0f : 0.2f;
        if (!button.held && (now - g_Buttons_160676EE0[index].downTime) * 0.001f >= delay)
        {
            event.binding = g_Buttons_160676EE0[index].binding;
            event.button = index;
            event.held = true;
            SendEvent_1402427A0(&event);
            g_Buttons_160676EE0[index].held = true;
        }
    }
}

