// Input system: initializes input subsystem state from CVars and command-line flags.
#include "tier0/platform.h"

namespace
{
extern "C" void* g_CVar_14D40B348;
extern "C" void ConVar_Register_14046F2A0(int, void*);
extern "C" void** g_CommandLine_141F07600;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" unsigned Plat_MSTime();
extern "C" void InitKeyTranslation_1403A1620();
extern "C" void InitControllerKeys_1403A1C50();
extern "C" void* LoadModule_1404727B0(const char*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void CInputSystem_InitControllerSlot(void*, void*, int);
extern "C" void PollControllers_1403A0620(void*);
extern "C" __declspec(dllimport) unsigned RegisterWindowMessageA(const char*);
extern "C" __declspec(dllimport) void* CreateEventA(void*, int, int, const char*);
extern "C" __declspec(dllimport) void* LoadCursorA(void*, const char*);
extern "C" __declspec(dllimport) void* GetProcAddress(void*, const char*);
extern "C" void* memset(void*, int, u64);
extern "C" void* g_GetState_14C199FA0;
extern "C" void* g_SetState_14C199F98;
extern "C" void* g_GetCapabilities_14C199FA8;
extern "C" void* g_RegisterDevices_14C199F80;
extern "C" void* g_GetRawInput_14C199EB8;

__forceinline int FindArgument(const char* name)
{
    auto* line = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return reinterpret_cast<int(*)(void*, const char*)>((*line)[11])(line, name);
}

struct InputSystem
{
    byte reserved[0x1e];
    bool initialized;
    byte pad0[0xcd4 - 0x1f];
    unsigned time;
    byte pad1[0x10];
    unsigned wheelMessage;
    int controllerCount;
    byte pad2[0x1080 - 0xcf0];
    byte slots[4][0x1c0];
    byte pad3[4];
    bool rawInput;
    byte pad4[0x17c8 - 0x1785];
    void* event;
    void* cursors[14];
    byte pad5[0x80];
    void* xinput;
    void* user32;
    byte pad6[8];
    bool ignoreLocal;
};
}

// @decomp va=0x14039e9b0 symbol=InitInputSystem status=cleaned name=InitInputSystem subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int InitInputSystem(InputSystem* __restrict self)
{
    self->initialized = false;
    if (g_CVar_14D40B348)
        ConVar_Register_14046F2A0(0, nullptr);
    self->time = Plat_MSTime();
    self->wheelMessage = RegisterWindowMessageA("MSWHEEL_ROLLMSG");
    self->event = CreateEventA(nullptr, 0, 0, nullptr);
    if (!self->event)
        return 0;

    InitKeyTranslation_1403A1620();
    InitControllerKeys_1403A1C50();
    self->xinput = LoadModule_1404727B0("XInput1_3.dll");
    if (!self->xinput)
        Error_140464C60("Unable to load '%s'.\n", "XInput1_3.dll");
    self->controllerCount = 0;
    g_GetState_14C199FA0 = GetProcAddress(self->xinput, "XInputGetState");
    g_SetState_14C199F98 = GetProcAddress(self->xinput, "XInputSetState");
    g_GetCapabilities_14C199FA8 = GetProcAddress(self->xinput, "XInputGetCapabilities");
    if (g_GetState_14C199FA0 && g_SetState_14C199F98 && g_GetCapabilities_14C199FA8 && !FindArgument("-nojoy"))
    {
        self->ignoreLocal = FindArgument("-gamepad_ignore_local") != 0;
        auto* slot = self->slots;
        for (int i = 0; i < 4; ++i, ++slot)
            CInputSystem_InitControllerSlot(self, *slot, i);
    }
    memset(self->cursors, 0, sizeof(self->cursors));
    self->cursors[0] = nullptr;
    self->cursors[1] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f00));
    self->cursors[2] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f01));
    self->cursors[3] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f02));
    self->cursors[4] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f03));
    self->cursors[5] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f8a));
    self->cursors[6] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f04));
    self->cursors[7] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f82));
    self->cursors[8] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f83));
    self->cursors[9] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f84));
    self->cursors[10] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f85));
    self->cursors[11] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f86));
    self->cursors[12] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f88));
    self->cursors[13] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f89));

    self->rawInput = false;
    self->user32 = LoadModule_1404727B0("USER32.dll");
    if (self->user32)
    {
        g_RegisterDevices_14C199F80 = GetProcAddress(self->user32, "RegisterRawInputDevices");
        g_GetRawInput_14C199EB8 = GetProcAddress(self->user32, "GetRawInputData");
        if (g_RegisterDevices_14C199F80 && g_GetRawInput_14C199EB8)
            self->rawInput = true;
    }
    PollControllers_1403A0620(self);
    self->initialized = true;
    return 1;
}
