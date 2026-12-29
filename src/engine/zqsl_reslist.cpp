#include <string.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct String
{
    const char* data;
    s64 capacity, grow, length;
    const char* Get() const { return length ? data : ""; }
};
struct Path { void* methods; byte flags; char name[256]; size_t length; };
struct Files;
extern "C"
{
    extern Object g_CommandLine_141F07600;
    extern bool g_Ready_167208B0D;
    extern bool g_Enabled_141F06E30;
    extern char g_Current_141F06E31[260];
    extern char g_Root_167EDD7B0[];
    extern Object* g_FileSystem_14D40B390;
    extern String g_Directory_141F06F70;
    extern String g_Game_141F06F90;
    extern Files g_Files_141F06F38;
    char* Copy_1411BD6D0(char*, const char*, size_t);
    char* Cat_1411C1A80(char*, const char*, size_t);
    void Lower_1411C1878(char*);
    void SetString_14047FA30(String*, const char*, size_t);
    void Format_14047CBE0(char*, size_t, const char*, ...);
    Path* FormatPath_140222110(Path*, const char*, ...);
    void OnAccess_14044ACB0(const char*, const char*);
    void Clear_14026B460(Files*);
    __declspec(dllimport) unsigned long GetCurrentDirectoryA(unsigned long, char*);
}

static FORCEINLINE Object* Command()
{
    return !g_Ready_167208B0D ? nullptr : &g_CommandLine_141F07600;
}

static FORCEINLINE void Normalize(char* path)
{
    for (; *path; ++path)
        if (*path == '/' || *path == '\\')
            *path = '\\';
}
}

// @decomp va=0x14044a8d0 symbol=InitResourceList_14044A8D0 status=cleaned name=InitResourceList subsys=engine_core
extern "C" DECOMP_NOINLINE void InitResourceList_14044A8D0(const char* directory)
{
    if (Call<0x20, const char*>(Command(), "-edit", nullptr) ||
        !Call<0x20, const char*>(Command(), "-makereslists", nullptr))
        return;
    g_Enabled_141F06E30 = true;
    // Reuse the incoming argument slot for the directory returned by the command line.
    directory = nullptr;
    if (Call<0x20, const char*>(Command(), "-reslistdir", &directory) && directory)
    {
        char path[260];
        Copy_1411BD6D0(path, directory, sizeof(path));
        path[259] = 0;
        ptrdiff_t len = strlen(path);
        if (len > 0 && (path[len - 1] == '\\' || path[len - 1] == '/'))
            path[len - 1] = 0;
        Lower_1411C1878(path);
        Normalize(path);
        if (ptrdiff_t(strlen(path)) > 0)
        {
            _ReadWriteBarrier();
            SetString_14047FA30(&g_Directory_141F06F70, path, strlen(path) + 1);
        }
    }
    const char* game = Call<0x48, const char*>(Command(), "-game", "R2");
    char gamePath[260], output[260];
    Format_14047CBE0(gamePath, sizeof(gamePath), "%s/%s", g_Root_167EDD7B0, game);
    Normalize(gamePath);
    Lower_1411C1878(gamePath);
    SetString_14047FA30(&g_Game_141F06F90, gamePath, strlen(gamePath) + 1);
    Format_14047CBE0(output, sizeof(output), "%s\\%s", g_Game_141F06F90.Get(), g_Directory_141F06F70.Get());
    Call<0xb0, void>(g_FileSystem_14D40B390, output, "GAME");
    Call<0x1a8, void>(g_FileSystem_14D40B390, OnAccess_14044ACB0);
    if (!Call<0x58, int>(Command(), "-startmap") && !Call<0x58, int>(Command(), "-startstage"))
    {
        Clear_14026B460(&g_Files_141F06F38);
        Path temp;
        Path* result = FormatPath_140222110(&temp, "%s\\%s\\%s", g_Game_141F06F90.Get(), g_Directory_141F06F70.Get(), "all.lst");
        Call<0xa0, void>(g_FileSystem_14D40B390, result->name, "GAME");
    }
    GetCurrentDirectoryA(260, g_Current_141F06E31);
    size_t len = strlen(g_Current_141F06E31);
    size_t add = 1;
    if (len + add >= 260)
        add = 259 - len;
    if (add)
        Cat_1411C1A80(g_Current_141F06E31, "\\", add)[259] = 0;
    Lower_1411C1878(g_Current_141F06E31);
}
