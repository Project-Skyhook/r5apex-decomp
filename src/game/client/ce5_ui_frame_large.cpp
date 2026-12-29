#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: VScriptUiFrame.
// ---------------------------------------------------------------------------

namespace ClientUiFrame
{
struct VM { byte data[0x30]; u32 tick; };
struct Engine;
struct EngineMethods
{
    void* reserved[0x618/8];
    bool (*inGame)(Engine*);
    void* other;
    bool (*connected)(Engine*);
};
struct Engine { EngineMethods* methods; };
struct Listener
{
    virtual void Reserved() = 0;
    virtual void Update() = 0;
    bool active;
    Listener* next;
};

extern "C" bool g_Initialized_14D415267;
extern "C" void InitializeUi_1407A08B0();
extern "C" VM* g_UiVM_14D4151F0;
extern "C" VM* g_ClientVM_14D4D9700;
extern "C" Engine* g_Engine_14D415040;
extern "C" Listener* g_Listeners_14D4E6D00;
extern "C" void UpdateInput_1409A7770(int);
extern "C" volatile int g_Event_14D433B38;
extern "C" void* g_ClientCallback_141722208;
extern "C" int g_MenuCount_1647B5698;
extern "C" bool g_Blocked_14D46CBD9;
extern "C" void* g_MenuCallback_14171FF88;
extern "C" void* g_UiCallback_14171FFC8;
extern "C" void CallScript_141055BF0(VM*, void*, void*, int, void*, void*);
extern "C" void UpdateVm_140783F20(VM*);
extern "C" double GetTime_140466C00();
extern "C" u32 GetTick_140466C70();
extern "C" void RunFrame_14104C2B0(VM*, float);

static FORCEINLINE bool Connected()
{
    return g_Engine_14D415040->methods->connected(g_Engine_14D415040);
}

static FORCEINLINE bool InGame()
{
    return g_Engine_14D415040->methods->inGame(g_Engine_14D415040);
}

static FORCEINLINE void Notify(void* callback)
{
    if (callback)
        CallScript_141055BF0(g_UiVM_14D4151F0, callback, nullptr, 0, nullptr, nullptr);
}

static FORCEINLINE void Dispatch()
{
    if (!g_Event_14D433B38)
        return;
    int event = g_Event_14D433B38;
    g_Event_14D433B38 = 0;
    switch (event)
    {
    case 1:
        if (!Connected() || InGame())
            Notify(g_UiCallback_14171FFC8);
        break;
    case 2:
    case 3:
        if (InGame() && g_MenuCount_1647B5698 <= 0 && !g_Blocked_14D46CBD9)
            Notify(g_MenuCallback_14171FF88);
        break;
    case 4:
        if (InGame() && g_MenuCount_1647B5698 > 0 && !g_Blocked_14D46CBD9)
            Notify(g_MenuCallback_14171FF88);
        break;
    case 5:
        if (InGame() && g_ClientVM_14D4D9700 && g_ClientCallback_141722208)
            CallScript_141055BF0(g_ClientVM_14D4D9700, g_ClientCallback_141722208, nullptr, 0, nullptr, nullptr);
        break;
    }
}

// @decomp va=0x1407a0cf0 symbol=VScriptUiFrame_1407A0CF0 status=cleaned name=VScriptUiFrame subsys=client_entities
extern "C" DECOMP_NOINLINE void VScriptUiFrame_1407A0CF0()
{
    if (!g_Initialized_14D415267)
        InitializeUi_1407A08B0();
    if (!g_UiVM_14D4151F0)
        return;
    if (!Connected())
    {
        for (Listener* it = g_Listeners_14D4E6D00; it; it = it->next)
            if (it->active)
                it->Update();
    }
    UpdateInput_1409A7770(0);
    Dispatch();
    UpdateVm_140783F20(g_UiVM_14D4151F0);
    float time = float(GetTime_140466C00());
    u32 tick = GetTick_140466C70();
    VM* vm = g_UiVM_14D4151F0;
    vm->tick = tick;
    RunFrame_14104C2B0(vm, time);
}
}
