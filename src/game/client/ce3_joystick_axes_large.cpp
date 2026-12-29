#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateJoystickAxes.
// ---------------------------------------------------------------------------

namespace
{
struct Axis
{
    int control;
    int flags;
    int reserved;
};
struct Input
{
    byte pad[10];
    bool initialized;
    byte reserved[61];
    Axis axes[6];
};
struct Setting
{
    struct Methods
    {
        void* reserved[16];
        void (*SetInt)(Setting*, int);
    }* methods;
    byte pad[100];
    int value;
};
struct InputSystem
{
    struct Methods
    {
        void* reserved[33];
        bool (*HasJoystick)(InputSystem*);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* reserved[23];
        void (*Execute)(Engine*, const char*);
    }* methods;
};
extern "C" Setting* g_SwapSticks_1422C9808;
extern "C" Setting* g_JoyX_1422CE978;
extern "C" Setting* g_JoyY_1422D16D8;
extern "C" Setting* g_JoyZ_1422CE5C8;
extern "C" Setting* g_JoyR_1422D4168;
extern "C" Setting* g_JoyU_1422C25B8;
extern "C" Setting* g_JoyV_1422D6C88;
extern "C" Setting* g_Joystick_1422D3DD8;
static InputSystem* g_Input_167F508D8;
extern "C" Engine* g_Engine_14D415040;

static FORCEINLINE void Bind(Axis& axis, int value)
{
    axis.control = value & 15;
    axis.flags = value & 16;
}
}

// @decomp va=0x1406fcef0 symbol=UpdateJoystickAxes_1406FCEF0 status=cleaned name=UpdateJoystickAxes subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateJoystickAxes_1406FCEF0(Input* input)
{
    input->initialized = true;
    for (int i = 0; i < 6; ++i)
    {
        Axis& axis = input->axes[i];
        axis.control = 0;
        axis.flags = 0;
    }

    bool swap = g_SwapSticks_1422C9808->value != 0;
    Bind(input->axes[0], swap ? g_JoyU_1422C25B8->value : g_JoyX_1422CE978->value);
    Bind(input->axes[1], swap ? g_JoyR_1422D4168->value : g_JoyY_1422D16D8->value);
    Bind(input->axes[2], g_JoyZ_1422CE5C8->value);
    Bind(input->axes[3], swap ? g_JoyY_1422D16D8->value : g_JoyR_1422D4168->value);
    Bind(input->axes[4], swap ? g_JoyX_1422CE978->value : g_JoyU_1422C25B8->value);
    Bind(input->axes[5], g_JoyV_1422D6C88->value);

    if (g_Input_167F508D8->methods->HasJoystick(g_Input_167F508D8))
    {
        if (!g_Joystick_1422D3DD8->value)
        {
            g_Engine_14D415040->methods->Execute(g_Engine_14D415040, "joystick_initialize\n");
            g_Joystick_1422D3DD8->methods->SetInt(g_Joystick_1422D3DD8, 1);
        }
    }
    else if (g_Joystick_1422D3DD8->value)
    {
        g_Joystick_1422D3DD8->methods->SetInt(g_Joystick_1422D3DD8, 0);
    }
}
