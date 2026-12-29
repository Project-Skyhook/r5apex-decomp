// Source Engine engine: CEngineVGui::DispatchVGuiInput implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct InputEvent
{
    unsigned type;
    int time;
    int code;
};
struct ClientState
{
    byte reserved[0x3d1];
    bool inputDisabled;
};
struct Game
{
    struct Methods
    {
        void* reserved[163];
        const ClientState* (*GetInputState)(Game*);
    }* methods;
};
struct VGuiInput
{
    struct Methods
    {
        void* reserved[206];
        bool (*Dispatch)(VGuiInput*, const InputEvent*);
    }* methods;
};
struct InputSystem
{
    struct Methods
    {
        void* reserved[18];
        bool (*IsDown)(InputSystem*, int);
    }* methods;
};
struct CommandClient
{
    struct Methods
    {
        void* reserved[23];
        void (*RunCommand)(CommandClient*, const char*);
    }* methods;
};
extern "C" const int g_AlwaysForwardKeys_1412FF7E0[9];
extern "C" const char* const g_AllowedBindings_1412FE558[1];
extern "C" Game* g_Game_14B37C3C0;
extern "C" VGuiInput* g_VGuiInput_14D40B360;
extern "C" InputSystem* g_InputSystem_14D40B3B8;
extern "C" CommandClient* g_CommandClient_14D415040;
extern "C" bool IsInputActive_1406F4CE0();
extern "C" const char* GetKeyBinding_140241F00(int, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x140283680 symbol=DispatchVGuiInput_140283680 status=cleaned name=CEngineVGui::DispatchVGuiInput subsys=engine_core
extern "C" DECOMP_NOINLINE bool DispatchVGuiInput_140283680(void*, const InputEvent* event)
{
    const int code = event->code;
    unsigned index = 0;
    for (; index < 9; ++index)
    {
        if (code == g_AlwaysForwardKeys_1412FF7E0[index])
            goto dispatch;
    }
    if (g_Game_14B37C3C0)
    {
        const ClientState* state = g_Game_14B37C3C0->methods->GetInputState(g_Game_14B37C3C0);
        if (state && state->inputDisabled && !IsInputActive_1406F4CE0())
            return false;
    }
dispatch:
    if (!g_VGuiInput_14D40B360 || !g_VGuiInput_14D40B360->methods->Dispatch(g_VGuiInput_14D40B360, event))
        return false;
    if (code == 0x39)
    {
        if (!g_InputSystem_14D40B3B8)
            return false;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x18))
            goto handled;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x19))
            goto handled;
        if (!g_InputSystem_14D40B3B8)
            return false;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x1a))
            goto handled;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x1b))
            goto handled;
        return false;
    }
    if (!IsInputActive_1406F4CE0() && event->type <= 1)
    {
        const char* command = GetKeyBinding_140241F00(code, 0);
        for (unsigned i = 0; i < 1; ++i)
        {
            const char* allow = g_AllowedBindings_1412FE558[i];
            if (strcmp(command, allow) != 0)
                continue;

            char binding[64];
            CopyText_1411BD6D0(binding, command, sizeof(binding));
            binding[sizeof(binding) - 1] = 0;
            if (event->type != 0)
            {
                if (binding[0] != '+' || event->type != 1)
                    break;
                binding[0] = '-';
            }
            g_CommandClient_14D415040->methods->RunCommand(g_CommandClient_14D415040, binding);
            break;
        }
    }
handled:
    return true;
}
