// Engine Core: Advance reslist generation state machine and rebuild command line.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace
{
struct UtlString
{
    char* str;
    int capacity;
    int growSize;
    int64_t pad10;
    int64_t length;

    __forceinline const char* Get() const;
};

struct CommandLineObj;
struct CommandLineVTable
{
    void* pad00;
    void (*CreateCmdLine)(CommandLineObj*, const char*);
    void* pad10[2];
    bool (*CheckParm)(CommandLineObj*, const char*, const char**);
    void (*RemoveParm)(CommandLineObj*, const char*);
    void (*AppendParm)(CommandLineObj*, const char*, const char*);
};
struct CommandLineObj
{
    CommandLineVTable* vt;
};

struct FileSystem;
struct FileSystemVTable
{
    void* pad00[22];
    void (*CreateDirHierarchy)(FileSystem*, const char*, const char*);
};
struct FileSystem
{
    FileSystemVTable* vt;
};

struct MapEntry
{
    UtlString name;
    UtlString extra;
};
static_assert(sizeof(MapEntry) == 0x40, "MapEntry size");

struct ResListGenerator
{
    uint8_t pad00[9];
    bool active;
    bool xboxResList;
    uint8_t pad0b[0x45];
    UtlString baseDir;     // 0x50
    UtlString gameDir;     // 0x70
    UtlString resDir;      // 0x90
    UtlString extraArgs;   // 0xb0
    UtlString resListDir;  // 0xd0
    uint8_t padF0[0x20];
    int currentMap;        // 0x110
    int pad114;
    MapEntry* maps;        // 0x118
    uint8_t pad120[0x10];
    int mapCount;          // 0x130
    uint8_t pad134[0x24];
    int state;             // 0x158
};
} // namespace

extern "C" {
extern const char g_EmptyString_141324120[];
extern CommandLineObj g_CommandLine_141F07600;
extern bool g_bCommandLineInit_167208B0D;
extern FileSystem* g_pFullFileSystem_14D40B390;
extern void ResListGen_FinishMaps_14044E240(ResListGenerator*);
extern int V_snprintf_14047CBE0(char*, size_t, const char*, ...);
}

__forceinline const char* UtlString::Get() const
{
    const char* s = g_EmptyString_141324120;
    if (length)
        s = str;
    return s;
}

static __forceinline CommandLineObj* CommandLine()
{
    if (g_bCommandLineInit_167208B0D) return &g_CommandLine_141F07600; return nullptr;
}

// @decomp va=0x14044e350 symbol=ResListGen_TickAndFixupCommandLine_14044E350 status=cleaned name=CResListGenerator::TickAndFixupCommandLine subsys=engine_core
extern "C" bool ResListGen_TickAndFixupCommandLine_14044E350(ResListGenerator* self)
{
    if (!self->active)
        return true;

    switch (self->state)
    {
    case 0:
        self->state = 1;
        break;
    case 1:
        CommandLine()->vt->RemoveParm(CommandLine(), "-startmap");
        ++self->currentMap;
        if (self->currentMap >= self->mapCount)
        {
            ResListGen_FinishMaps_14044E240(self);
            ++self->state;
        }
        break;
    case 2:
        self->state = 3;
        break;
    default:
        self->active = false;
        break;
    }

    switch (self->state)
    {
    case 1:
    {
        const MapEntry& map = self->maps[self->currentMap];
        char resDirBuf[0x200];
        V_snprintf_14047CBE0(resDirBuf, sizeof(resDirBuf), "%s\\%s", self->resDir.Get(), map.name.Get());
        char fullDir[0x104];
        V_snprintf_14047CBE0(fullDir, sizeof(fullDir), "%s\\%s", self->baseDir.Get(), resDirBuf);
        g_pFullFileSystem_14D40B390->vt->CreateDirHierarchy(g_pFullFileSystem_14D40B390, fullDir, "GAME");

        const char* startMap = nullptr;
        CommandLine()->vt->CheckParm(CommandLine(), "-startmap", &startMap);
        char startMapBuf[0x104];
        memset(startMapBuf, 0, sizeof(startMapBuf));
        if (startMap)
        {
            strncpy(startMapBuf, startMap, sizeof(startMapBuf));
            startMapBuf[sizeof(startMapBuf) - 1] = '\0';
        }

        char cmdBuf[0x200];
        V_snprintf_14047CBE0(cmdBuf, sizeof(cmdBuf), "%s %s %s -reslistdir %s",
            self->resListDir.Get(), self->extraArgs.Get(), map.extra.Get(), resDirBuf);
        CommandLine()->vt->CreateCmdLine(CommandLine(), cmdBuf);
        CommandLine()->vt->AppendParm(CommandLine(), "-norebuildaudio", nullptr);
        if (startMapBuf[0])
            CommandLine()->vt->AppendParm(CommandLine(), "-startmap", startMapBuf);
        if (self->xboxResList)
            CommandLine()->vt->AppendParm(CommandLine(), "-xboxreslist", nullptr);
        break;
    }
    case 2:
    {
        if (self->xboxResList)
        {
            self->active = false;
            break;
        }
        char cmdBuf[0x200];
        V_snprintf_14047CBE0(cmdBuf, sizeof(cmdBuf), "%s -reslistdir %s -rebuildaudio",
            self->resListDir.Get(), self->gameDir.Get());
        CommandLine()->vt->CreateCmdLine(CommandLine(), cmdBuf);
        CommandLine()->vt->RemoveParm(CommandLine(), "-norebuildaudio");
        CommandLine()->vt->RemoveParm(CommandLine(), "-makereslists");
        break;
    }
    default:
        self->active = false;
        break;
    }

    if (!self->active)
    {
        CommandLine()->vt->RemoveParm(CommandLine(), "-makereslists");
        CommandLine()->vt->AppendParm(CommandLine(), "-autoquit", nullptr);
    }

    return self->active;
}
