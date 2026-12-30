#include "tier0/platform.h"

extern "C" __declspec(dllimport) char* GetCommandLineA();
extern "C" __declspec(dllimport) unsigned long GetLogicalDriveStringsA(unsigned long, char*);
extern "C" __declspec(dllimport) void* GetKeyboardLayout(u32);

// @decomp va=0x140512a20 symbol=System_GetFullCommandLine_140512A20 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* System_GetFullCommandLine_140512A20(void*)
{
    return GetCommandLineA();
}

// @decomp va=0x1405126a0 symbol=System_GetAvailableDrives_1405126A0 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int System_GetAvailableDrives_1405126A0(void*, char* buffer, int size)
{
    return GetLogicalDriveStringsA(size, buffer);
}

// @decomp va=0x140520150 symbol=Input_GetKeyboardLayout_140520150 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Input_GetKeyboardLayout_140520150(void*)
{
    return GetKeyboardLayout(0);
}
