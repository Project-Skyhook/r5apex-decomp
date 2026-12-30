// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct HudMessage
{
    u8 m_pad00[0x2D8];
    u8 m_buf[0x180];  // +0x2D8
    u8 m_pad458[0x58];
    s32 m_nCount;     // +0x4B0
    u8 m_pad4B4[0x04];
    void* m_pPtr;     // +0x4B8
    u8 m_bFlag;       // +0x4C0
};

extern "C" void RegisterHudMessage(const char*, void (*)());
extern "C" void HudText_MsgFunc_140725850();
extern "C" void HudMsg_MsgFunc_1407258C0();
extern "C" void* memset_14119FFD0(void*, int, size_t);

static DECOMP_NOINLINE void RegisterHudCmd_1408ACA20(void*, const char* name, void (*callback)())
{
    RegisterHudMessage(name, callback);
}
}

// @decomp va=0x140725cc0 symbol=InitializeHudMessages_140725CC0 status=cleaned name=InitializeHudMessages subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeHudMessages_140725CC0(HudMessage* self)
{
    RegisterHudCmd_1408ACA20(self, "HudText", &HudText_MsgFunc_140725850);
    RegisterHudCmd_1408ACA20(self, "HudMsg", &HudMsg_MsgFunc_1407258C0);
    memset_14119FFD0(self->m_buf, 0, 0x180);
    self->m_nCount = 0;
    self->m_pPtr = nullptr;
    self->m_bFlag = 0;
}

namespace
{
struct CommandLine
{
    struct Methods
    {
        void* reserved[11];
        int (*Find)(CommandLine*, const char*);
    }* methods;
};
struct ScreenSystem
{
    struct Methods
    {
        void (*Load)(ScreenSystem*, const char*);
    }* methods;
};
struct ClientUI
{
    u8 pad00[0x10];
    void* panel;
    u8 pad18[4];
    int active;
    u8 pad20[12];
    bool disableJoystick;
};

extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" void InitPanel_140A6D3F0(void*);
extern "C" void MenuMessage_1405CC8F0();
extern "C" void RumbleMessage_1405CC570();
extern "C" ScreenSystem* GetScreens_14072B670();
}

// @decomp va=0x1405ccd20 symbol=InitializeClientUI_1405CCD20 status=cleaned name=InitializeClientUI subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeClientUI_1405CCD20(ClientUI* self)
{
    InitPanel_140A6D3F0(self->panel);
    self->active = 1;
    RegisterHudCmd_1408ACA20(self, "VGUIMenu", &MenuMessage_1405CC8F0);
    RegisterHudCmd_1408ACA20(self, "Rumble", &RumbleMessage_1405CC570);
    CommandLine* line = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        line = nullptr;
    self->disableJoystick = line->methods->Find(line, "-nojoy") != 0;
    auto* screens = GetScreens_14072B670();
    screens->methods->Load(screens, "scripts/vgui_screens.txt");
}
