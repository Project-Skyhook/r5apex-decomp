// Source Engine networksystem/engine API: activates and toggles simulation execution state.
#include "tier0/platform.h"

namespace EngineSimulation
{
enum State
{
    Active = 1,
    Paused = 4
};

struct Engine;
struct EngineMethods
{
    void* reserved[3];
    void (*SetNextState)(Engine*, State);
    State (*GetState)(Engine*);
};

struct Engine
{
    EngineMethods* methods;
    FORCEINLINE State GetState() { return methods->GetState(this); }
    FORCEINLINE void SetNextState(State state) { methods->SetNextState(this, state); }
};

struct Screen
{
    int width, height;
};

struct Display
{
    Screen* (**vtable)(Display*);
};

struct Surface
{
    void (**vtable)(Surface*, int, int);
};

struct Input
{
    void (**vtable)(Input*, void*, bool);
};

struct Listener
{
    void (**vtable)(Listener*);
};

struct Window
{
    bool active, attached, initialized;
    byte reserved[13];
    void* handle;
};

extern "C" Engine g_Engine_141741BA0;
extern "C" Window g_Window_141741E88;
extern "C" Display* g_Display_14D40B378;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Input* g_Input_14D40B350;
extern "C" Listener* g_Listener_14B37C3C0;
extern "C" bool g_Notify_14B37D969;
extern "C" int g_Time_14B37C994;
extern "C" void (*g_Flush_14C1DF330)();
extern "C" void Detach_140299500();
extern "C" void Attach_1402993B0();
extern "C" int Time_140466C70();
extern "C" void Update_14024AE00();

static FORCEINLINE void ActivateSimulation(bool active)
{
    auto& engine = g_Engine_141741BA0;
    if (engine.GetState() != Active && engine.GetState() != Paused)
        return;
    bool currentlyActive = engine.GetState() != Paused;
    if (active == currentlyActive)
        return;
    if (!active)
    {
        engine.SetNextState(Paused);
        Detach_140299500();
        return;
    }

    engine.SetNextState(Active);
    auto& window = g_Window_141741E88;
    if (!window.initialized)
        return;

    Attach_1402993B0();
    auto* size = g_Display_14D40B378->vtable[48](g_Display_14D40B378);
    g_Surface_14D40B3B0->vtable[138](g_Surface_14D40B3B0, size->width, size->height);
    if (window.active != true)
    {
        g_Flush_14C1DF330();
        window.attached = false;
        if (g_Notify_14B37D969)
        {
            g_Time_14B37C994 = Time_140466C70();
            if (g_Listener_14B37C3C0)
                g_Listener_14B37C3C0->vtable[19](g_Listener_14B37C3C0);
            Update_14024AE00();
        }
        window.active = true;
        window.attached = true;
    }
    g_Input_14D40B350->vtable[13](g_Input_14D40B350, window.handle, true);
}
}
using namespace EngineSimulation;

// @decomp va=0x1403432a0 symbol=ActivateSimulation_1403432A0 status=cleaned name=CEngineAPI::ActivateSimulation subsys=network
extern "C" DECOMP_NOINLINE void ActivateSimulation_1403432A0(void*, bool active)
{
    ActivateSimulation(active);
}

// @decomp va=0x140345270 symbol=ToggleSimulation_140345270 status=cleaned name=ToggleSimulation subsys=network
extern "C" DECOMP_NOINLINE void ToggleSimulation_140345270()
{
    ActivateSimulation(g_Engine_141741BA0.GetState() == Paused);
}
