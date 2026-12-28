#include "tier0/platform.h"

namespace vgui
{

typedef u64 VPANEL;

struct KeyValues;

struct VGuiAppDependency
{
    const char* m_pAppSystemName;
    const char* m_pInterfaceName;
};

class IVPanelObj
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual u64 GetHandle() = 0;                                               // 0x20
};

class IInputSystem
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual int VirtualKeyToButtonCode(int virtualKey) = 0;                    // 0xE0
};

class IKeyValuesSystemVGui
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void FreeKeyValuesMemory(void* pMem) = 0;                          // 0x10
};

struct CVGui
{
    void* vftable;
    u8 m_pad08[0x54];
    u8 m_Flags;                        // 0x5C (bit 0: running, bit 1: sleep, bit 2: in dispatch)
    u8 m_pad5D[0x11B];
    VPANEL m_CurrentMenuPanel;         // 0x178
};

class CSystem
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual double GetCurrentTime() = 0;                                       // 0x28
    virtual int GetTimeMillis() = 0;                                           // 0x30
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual const char* GetCommandLine() = 0;                                  // 0xB8

    bool m_bWatchForComputerUse;       // 0x08
    u8 m_pad09[0x17];
    double m_flLastComputerUseTime;    // 0x20
    int m_nLastCursorX;                // 0x28
    int m_nLastCursorY;                // 0x2C
    double m_flFrameTime;              // 0x30
    KeyValues* m_pUserConfigData;      // 0x38
};

struct SystemTime
{
    u16 wYear;
    u16 wMonth;
    u16 wDayOfWeek;
    u16 wDay;
    u16 wHour;
    u16 wMinute;
    u16 wSecond;
    u16 wMilliseconds;
};

} // namespace vgui

extern "C"
{
extern void* g_pFocusChangedCallback;
extern vgui::VGuiAppDependency g_VGuiDependencies[];
extern vgui::IInputSystem* g_pInputSystem;
extern u8 g_KeyValuesSystemVGui[];

extern void CVGui_DispatchMessages(vgui::CVGui* self);
extern int V_snprintf_vgui(char* dest, int destLen, const char* fmt, ...);
extern void KeyValues_Destroy(vgui::KeyValues* kv);
extern vgui::KeyValues* KeyValues_FindKey(vgui::KeyValues* kv, const char* name, bool bCreate);
extern char* strstr(const char* str, const char* substr);

__declspec(dllimport) void* __stdcall ShellExecuteA(void* hwnd, const char* op, const char* file, const char* params, const char* dir, int nShowCmd);
__declspec(dllimport) void __stdcall GetLocalTime(vgui::SystemTime* lpSystemTime);
}

// @decomp va=0x140527880 symbol=CVGui_IsRunning status=cleaned name=CVGui::IsRunning subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CVGui_IsRunning(vgui::CVGui* self)
{
    return (self->m_Flags & 1) != 0;
}

// @decomp va=0x1405278b0 symbol=CVGui_SetCurrentMenuPanel status=cleaned name=CVGui::SetCurrentMenuPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_SetCurrentMenuPanel(vgui::CVGui* self, vgui::VPANEL panel)
{
    self->m_CurrentMenuPanel = panel;
}

// @decomp va=0x1405278c0 symbol=CVGui_GetCurrentMenuPanel status=cleaned name=CVGui::GetCurrentMenuPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CVGui_GetCurrentMenuPanel(vgui::CVGui* self)
{
    return self->m_CurrentMenuPanel;
}

// @decomp va=0x1405284f0 symbol=CVGui_SetFocusChangedCallback status=cleaned name=CVGui::SetFocusChangedCallback subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_SetFocusChangedCallback(vgui::CVGui* self, void* callback)
{
    (void)self;
    g_pFocusChangedCallback = callback;
}

// @decomp va=0x140529a80 symbol=CVGui_GetDependencies status=cleaned name=CVGui::GetDependencies subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VGuiAppDependency* CVGui_GetDependencies(vgui::CVGui* self)
{
    (void)self;
    return g_VGuiDependencies;
}

// @decomp va=0x1405278a0 symbol=CVGui_GetShouldVGuiControlSleep status=cleaned name=CVGui::GetShouldVGuiControlSleep subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CVGui_GetShouldVGuiControlSleep(vgui::CVGui* self)
{
    return ((self->m_Flags >> 1) & 1) != 0;
}

// @decomp va=0x140527890 symbol=CVGui_SetSleep status=cleaned name=CVGui::SetSleep subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_SetSleep(vgui::CVGui* self, bool state)
{
    self->m_Flags = (u8)((self->m_Flags & ~2) | ((u8)state << 1));
}

// @decomp va=0x140528b30 symbol=CVGui_ConsiderDispatchMessages status=cleaned name=CVGui::ConsiderDispatchMessages subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_ConsiderDispatchMessages(vgui::CVGui* self)
{
    if (!(self->m_Flags & 4))
    {
        CVGui_DispatchMessages(self);
    }
}

// @decomp va=0x1405287e0 symbol=CVGui_PanelToHandle status=cleaned name=CVGui::PanelToHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 CVGui_PanelToHandle(vgui::CVGui* self, vgui::IVPanelObj* panel)
{
    (void)self;
    if (panel)
        return panel->GetHandle();
    return (u64)-1;
}

// @decomp va=0x140511c60 symbol=CSystem_GetFrameTime status=cleaned name=CSystem::GetFrameTime subsys=vgui_and_input
extern "C" DECOMP_NOINLINE double CSystem_GetFrameTime(vgui::CSystem* self)
{
    return self->m_flFrameTime;
}

// @decomp va=0x140512650 symbol=CSystem_SetWatchForComputerUse status=cleaned name=CSystem::SetWatchForComputerUse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CSystem_SetWatchForComputerUse(vgui::CSystem* self, bool state)
{
    if (state != self->m_bWatchForComputerUse)
        self->m_bWatchForComputerUse = state;
    return true;
}

// @decomp va=0x140512a30 symbol=CSystem_KeyCode_VirtualKeyToVGUI status=cleaned name=CSystem::KeyCode_VirtualKeyToVGUI subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CSystem_KeyCode_VirtualKeyToVGUI(vgui::CSystem* self, int key)
{
    (void)self;
    if (!g_pInputSystem)
        return 0;
    return g_pInputSystem->VirtualKeyToButtonCode(key);
}

// @decomp va=0x140511c70 symbol=CSystem_GetTimeMillis status=cleaned name=CSystem::GetTimeMillis subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CSystem_GetTimeMillis(vgui::CSystem* self)
{
    return (int)(self->GetCurrentTime() * 1000.0);
}

// @decomp va=0x140511cc0 symbol=CSystem_ShellExecuteExA status=cleaned name=CSystem::ShellExecuteExA subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSystem_ShellExecuteExA(vgui::CSystem* self, const char* command, const char* file, const char* pParams)
{
    (void)self;
    ShellExecuteA(nullptr, command, file, pParams, nullptr, 1);
}

// @decomp va=0x140511c90 symbol=CSystem_ShellExecute status=cleaned name=CSystem::ShellExecute subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSystem_ShellExecute(vgui::CSystem* self, const char* command, const char* file)
{
    (void)self;
    ShellExecuteA(nullptr, command, file, nullptr, nullptr, 1);
}

// @decomp va=0x140512960 symbol=CSystem_CommandLineParamExists status=cleaned name=CSystem::CommandLineParamExists subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CSystem_CommandLineParamExists(vgui::CSystem* self, const char* paramName)
{
    const char* cmdLine = self->GetCommandLine();
    return strstr(cmdLine, paramName) != nullptr;
}

#pragma float_control(precise, on, push)
// @decomp va=0x140512660 symbol=CSystem_GetTimeSinceLastUse status=cleaned name=CSystem::GetTimeSinceLastUse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE double CSystem_GetTimeSinceLastUse(vgui::CSystem* self)
{
    if (self->m_bWatchForComputerUse)
        return (self->GetTimeMillis() / 1000.0) - self->m_flLastComputerUseTime;
    return 0.0;
}
#pragma float_control(pop)

// @decomp va=0x140511b90 symbol=CSystem_Shutdown status=cleaned name=CSystem::Shutdown subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSystem_Shutdown(vgui::CSystem* self)
{
    vgui::KeyValues* kv = self->m_pUserConfigData;
    if (kv)
    {
        KeyValues_Destroy(kv);
        reinterpret_cast<vgui::IKeyValuesSystemVGui*>(g_KeyValuesSystemVGui)->FreeKeyValuesMemory(kv);
        self->m_pUserConfigData = nullptr;
    }
}

// @decomp va=0x140512740 symbol=CSystem_GetUserConfigFileData status=cleaned name=CSystem::GetUserConfigFileData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::KeyValues* CSystem_GetUserConfigFileData(vgui::CSystem* self, const char* dialogName, int dialogID)
{
    vgui::KeyValues* kv = self->m_pUserConfigData;
    if (!kv)
        return nullptr;

    char buf[256];
    if (dialogID != 0)
    {
        V_snprintf_vgui(buf, sizeof(buf), "%s_%d", dialogName, dialogID);
        dialogName = buf;
        kv = self->m_pUserConfigData;
    }
    return KeyValues_FindKey(kv, dialogName, true);
}

// @decomp va=0x140512a50 symbol=CSystem_GetCurrentTimeAndDate status=cleaned name=CSystem::GetCurrentTimeAndDate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CSystem_GetCurrentTimeAndDate(vgui::CSystem* self, int* year, int* month, int* dayOfWeek, int* day, int* hour, int* minute, int* second)
{
    (void)self;
    vgui::SystemTime st;
    GetLocalTime(&st);
    if (year)
        *year = st.wYear;
    if (month)
        *month = st.wMonth;
    if (dayOfWeek)
        *dayOfWeek = st.wDayOfWeek;
    if (day)
        *day = st.wDay;
    if (hour)
        *hour = st.wHour;
    if (minute)
        *minute = st.wMinute;
    if (second)
        *second = st.wSecond;
    return true;
}
