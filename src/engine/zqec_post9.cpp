// Engine core: performs post-shutdown cleanup and resource list output.
#include "tier0/platform.h"

namespace
{
struct Registry
{
    struct Methods
    {
        void* reserved[11];
        void (*Remove)(Registry*, int);
    }* methods;
};
struct CommandLine
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Find)(CommandLine*, const char*, const char*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[54];
        void (*Detach)(FileSystem*, void(*)());
    }* methods;
};
struct Service
{
    struct Methods
    {
        void* reserved;
        void (*Shutdown)(Service*);
    }* methods;
};
struct String
{
    const char* data;
    byte reserved[16];
    size_t length;
    FORCEINLINE const char* Get() const { return length ? data : ""; }
};
struct Path
{
    byte header[9];
    char text[279];
};
extern "C"
{
    extern bool g_Record_141F06E30;
    extern bool g_Ready_167208B0D;
    extern CommandLine g_Command_141F07600;
    extern FileSystem* g_Files_14D40B390;
    extern String g_Folder_141F06F70;
    extern String g_Root_141F06F90;
    extern byte g_List_141F06F38[];
    extern Service g_Service_141F06FB0;
    extern Registry* g_Registry_14D40B348;
    extern bool g_Registered_14D40BB0A;
    extern int g_Index_14171C19C;
    void Shutdown_1402BAEC0();
    void FileCallback_14044ACB0();
    Path* StudioLog_CtorFormat(Path*, const char*, ...);
    void SaveList_14044D810(const char*);
    void ClearList_14026A680(void*);
}
}

// @decomp va=0x14044b6e0 symbol=PostShutdown_14044B6E0 status=cleaned name=CSourceAppSystemGroup::PostShutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void PostShutdown_14044B6E0(void*)
{
    Shutdown_1402BAEC0();
    if (g_Record_141F06E30)
    {
        g_Record_141F06E30 = false;
        CommandLine* cmd = &g_Command_141F07600;
        if (!g_Ready_167208B0D)
            cmd = nullptr;
        if (cmd->methods->Find(cmd, "-makereslists", nullptr))
            g_Files_14D40B390->methods->Detach(g_Files_14D40B390, FileCallback_14044ACB0);

        Path path;
        SaveList_14044D810(StudioLog_CtorFormat(&path, "%s\\%s\\%s", g_Root_141F06F90.Get(), g_Folder_141F06F70.Get(), "all.lst")->text);
        SaveList_14044D810(StudioLog_CtorFormat(&path, "%s\\%s\\%s", g_Root_141F06F90.Get(), g_Folder_141F06F70.Get(), "engine.lst")->text);
        ClearList_14026A680(g_List_141F06F38);
    }
    g_Service_141F06FB0.methods->Shutdown(&g_Service_141F06FB0);
    if (g_Registry_14D40B348 && g_Registered_14D40BB0A)
    {
        g_Registry_14D40B348->methods->Remove(g_Registry_14D40B348, g_Index_14171C19C);
        g_Index_14171C19C = -1;
        g_Registered_14D40BB0A = false;
    }
}
