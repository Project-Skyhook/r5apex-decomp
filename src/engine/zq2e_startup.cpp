// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace
{
extern "C" void TraceInitImpl_14029A1D0(const char*, const char*);
static DECOMP_NOINLINE void TraceInit_14029A1D0(void*, const char* init, const char* shutdown)
{
    TraceInitImpl_14029A1D0(init, shutdown);
}
extern "C" __declspec(dllexport) void KeepStartupTrace(const char* init, const char* shutdown)
{
    TraceInit_14029A1D0(nullptr, init, shutdown);
}

struct StartupInfo
{
    void* instance;
    char baseDirectory[260];
    char initialMod[260];
    char initialGame[260];
    int flags;
    void* context;
};
static_assert(sizeof(StartupInfo) == 800, "StartupInfo size");

struct EngineAPI
{
    byte pad[24];
    StartupInfo info;
};

struct FileInterface
{
    void** vtable;
    template<int Slot, class R, class... A>
    FORCEINLINE R Call(A... args)
    {
        return reinterpret_cast<R (*)(FileInterface*, A...)>(vtable[Slot])(this, args...);
    }
};

extern "C" FileInterface* g_FileSystem_14D40B390;
extern "C" bool g_StartupSet_1696A9E88;
extern "C" char g_BaseDir_1699EDD00[260];
extern "C" char* g_BaseDirectory_160676EC0;
extern "C" void InitFilesystem_140210F70(const char*);
}

// @decomp va=0x140342da0 symbol=EngineAPI_SetStartupInfo_140342DA0 status=cleaned name=CEngineAPI::SetStartupInfo subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineAPI_SetStartupInfo_140342DA0(EngineAPI* self, const StartupInfo* info)
{
    if (!g_StartupSet_1696A9E88)
    {
        strncpy(g_BaseDir_1699EDD00, info->baseDirectory, 260);
        g_BaseDir_1699EDD00[259] = 0;
        g_BaseDirectory_160676EC0 = g_BaseDir_1699EDD00;
        self->info = *info;
        char path[260];
        auto fs = *reinterpret_cast<FileInterface* volatile*>(&g_FileSystem_14D40B390);
        if (!fs->Call<40, bool>(path, 260))
            path[0] = 0;
        size_t length = strlen(path);
        size_t append = 15;
        if (length + append >= sizeof(path))
            append = sizeof(path) - 1 - length;
        if (append)
            strncat(path, "/vpk/enable.txt", append)[259] = 0;
        for (char* p = path; *p; ++p)
            if (*p == '/' || *p == '\\')
                *p = '/';
        if (g_FileSystem_14D40B390[1].Call<10, bool>(path, nullptr))
        {
            g_FileSystem_14D40B390->Call<78, void>();
            g_FileSystem_14D40B390->Call<12, void>(".", "MAIN", 1);
            g_FileSystem_14D40B390->Call<92, void>("vpk/client_frontend.bsp");
        }
        TraceInit_14029A1D0(nullptr, "COM_InitFilesystem( m_StartupInfo.m_szInitialMod )", "COM_ShutdownFileSystem()");
        InitFilesystem_140210F70(self->info.initialMod);
        g_StartupSet_1696A9E88 = true;
    }
    return true;
}
