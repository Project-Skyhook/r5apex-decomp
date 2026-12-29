#include "tier0/platform.h"
#include <string.h>

namespace
{
struct GameInfo
{
    char game[260];
    bool directory, tools, editor, steam, reserved;
    char path[512];
};

struct Startup
{
    void* instance;
    char base[260];
    char game[260];
    char defaultGame[260];
    void* group;
};

struct Game
{
    struct Methods
    {
        void (*SetDirectory)(Game*, const char*, const char*);
        void* reserved[2];
        void (*Initialize)(Game*);
    } *methods;
};

struct FileSystem
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual bool IsSteam() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void AddSearchPath(const char*, const char*, int) = 0;
};

struct Interface
{
    virtual void SetDirectory(const char*, const char*);
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Initialize();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual bool Start(Startup*);
    virtual const char* Get(const char*, const char*);
};

extern "C"
{
    extern Interface* g_Console_14D40B300;
    extern Interface g_DefaultConsole_141F0EC60;
    extern int g_Connections_14D40B2D4;
    extern FileSystem* g_FileSystem_14D40B390;
    extern Interface* g_Materials_14D40B320;
    extern Interface g_CommandLine_141F07600;
    extern bool g_CommandLineReady_167208B0D;
    extern Game g_Game_141F06FB0;
    extern char g_BaseDir_167EDD7B0[];
    extern void* g_Instance_1428B3B90;
    extern Interface* g_Engine_14D40B2D8;
    void InitCvars_14046F2A0(int, int);
    void FileSystem_InitGameInfoFilename();
    void Error_140464C60(const char*, ...);
    int LocateGame_14044A150(GameInfo*, char*);
    int InitPaths_14044A440(FileSystem*);
    char* CopyText_1411BD6D0(char*, const char*, size_t);
    void InitGame_14044A8D0();
    char* NormalizeCase_1411C1878(char*);
}

FORCEINLINE const char* Option(const char* key)
{
    Interface* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    return cmd->Get(key, "R2");
}
}

// @decomp va=0x14044b3c0 symbol=SourceGroup_PreInit status=cleaned name=CSourceAppSystemGroup__PreInit subsys=engine_core
extern "C" DECOMP_NOINLINE bool SourceGroup_PreInit(void* group)
{
    if (!g_Console_14D40B300)
        g_Console_14D40B300 = &g_DefaultConsole_141F0EC60;
    ++g_Connections_14D40B2D4;
    InitCvars_14046F2A0(0, 0);
    if (!g_FileSystem_14D40B390 || !g_Materials_14D40B320)
        return false;

    // Startup requires an initialized command line and game paths shorter than 260 bytes.
    GameInfo info;
    info.game[0] = 0;
    info.directory = info.tools = false;
    info.steam = info.reserved = false;
    info.editor = false;
    info.steam = g_FileSystem_14D40B390->IsSteam();
    info.directory = true;
    info.game[0] = 0;
    if (const char* game = Option("-game"))
        strcpy(info.game, game);
    if (!info.game[0])
    {
        const char* dir = Option("-defaultgamedir");
        if (!dir)
            Error_140464C60("FileSystem_LoadFileSystemModule: no -defaultgamedir or -game specified.");
        strcpy(info.game, dir);
    }
    FileSystem_InitGameInfoFilename();
    if (LocateGame_14044A150(&info, info.path))
        return false;
    FileSystem* fs = g_FileSystem_14D40B390;
    if (InitPaths_14044A440(fs))
        return false;
    fs->AddSearchPath("platform", "PLATFORM", 1);
    auto* methods = g_Game_141F06FB0.methods;
    methods->SetDirectory(&g_Game_141F06FB0, g_BaseDir_167EDD7B0, Option("-game"));
    g_Game_141F06FB0.methods->Initialize(&g_Game_141F06FB0);
    InitGame_14044A8D0();

    Startup startup;
    startup.instance = g_Instance_1428B3B90;
    startup.base[0] = 0;
    CopyText_1411BD6D0(startup.base, g_BaseDir_167EDD7B0, 260);
    startup.base[259] = 0;
    startup.game[0] = 0;
    if (const char* game = Option("-game"))
    {
        CopyText_1411BD6D0(startup.game, game, 260);
        startup.game[259] = 0;
        NormalizeCase_1411C1878(startup.game);
    }
    startup.defaultGame[0] = 0;
    if (const char* dir = Option("-defaultgamedir"))
    {
        CopyText_1411BD6D0(startup.defaultGame, dir, 260);
        startup.defaultGame[259] = 0;
    }
    startup.group = group;
    return g_Engine_14D40B2D8->Start(&startup);
}
