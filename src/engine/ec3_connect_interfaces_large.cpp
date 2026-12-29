// Source Engine engine: CEngineAPI__Connect implementation.
#include "tier0/platform.h"

namespace
{
struct Interface
{
    void** vtable;

    template<int Slot, class R, class... A>
    FORCEINLINE R Call(A... args)
    {
        return reinterpret_cast<R (*)(Interface*, A...)>(vtable[Slot])(this, args...);
    }
};

extern "C"
{
    extern void* g_Factory_14B383530;
    extern void* g_Log_14D40B300;
    extern byte g_DefaultLog_141F0EC60[8];
    extern int g_Connections_14D40B2D4;
    extern void* g_FileSystem_14D40B390;
    extern void* g_FullFileSystem_14171A598;
    extern Interface* g_Materials_14D40B378;
    extern u64 g_Config_14C1DF2F0;
    extern Interface g_CommandLine_141F07600;
    extern bool g_CommandLineReady_167208B0D;
    extern byte g_Callback_141731228[8];
    extern void* g_Hardware_14D40B340;
    extern void* g_DebugTextures_14D40B2E8;
    extern void* g_Interface_14D40B330;
    extern void* g_Interface_14D40B368;
    extern void* g_Interface_14D40B328;
    extern void* g_Interface_14D40B360;
    extern void* g_Interface_14D40B380;
    extern void* g_Engine_14C119B88;
    extern void* g_Client_14C119A60;
    extern void* g_Server_14C119A68;
    extern byte g_EngineImpl_141F0E6D0[8];
    extern byte g_ClientImpl_141746EE0[8];
    extern byte g_ServerImpl_160735450[8];
    extern Interface* g_Registry_14D40B320;
    extern byte g_Listener_14C119A70[8];
    void Sys_Error(const char*, ...);
    void Init_1402F4010();
}

FORCEINLINE void ConnectInterfaces()
{
    void* log = g_Log_14D40B300;
    if (!log)
        log = g_DefaultLog_141F0EC60;
    ++g_Connections_14D40B2D4;
    g_Log_14D40B300 = log;
}

FORCEINLINE Interface* CommandLine()
{
    Interface* commandLine = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        commandLine = nullptr;
    return commandLine;
}
}

// @decomp va=0x140342ba0 symbol=EngineAPI_Connect status=cleaned name=CEngineAPI__Connect subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineAPI_Connect(void*, void* factory)
{
    g_Factory_14B383530 = factory;
    ConnectInterfaces();
    g_FullFileSystem_14171A598 = g_FileSystem_14D40B390;
    if (!g_FullFileSystem_14171A598 || !g_Materials_14D40B378)
        return false;

    g_Config_14C1DF2F0 = 4;
    g_Materials_14D40B378->Call<21, void>(&g_Config_14C1DF2F0);
    int adapter = CommandLine()->Call<8, int>("-adapter", 0);
    int flags = 0;
    if (CommandLine()->Call<11, int>("-ref"))
        flags |= 4;
    g_Materials_14D40B378->Call<14, void>(adapter, flags);
    g_Materials_14D40B378->Call<91, void>(g_Callback_141731228);

    if (!g_Hardware_14D40B340)
        Sys_Error("Could not get the material system hardware config interface! (2)");
    if (!g_DebugTextures_14D40B2E8)
        Sys_Error("Could not get the debug texture info interface!");
    if (!g_Hardware_14D40B340 || !g_DebugTextures_14D40B2E8)
        return false;

    g_Engine_14C119B88 = g_EngineImpl_141F0E6D0;
    g_Client_14C119A60 = g_ClientImpl_141746EE0;
    g_Server_14C119A68 = g_ServerImpl_160735450;
    if (!g_Interface_14D40B330 || !g_Interface_14D40B368 || !g_Interface_14D40B328 ||
        !g_Interface_14D40B360 || !g_Interface_14D40B380)
        return false;
    g_Registry_14D40B320->Call<18, void>(g_Listener_14C119A70);
    Init_1402F4010();
    return true;
}
