#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Buffer
{
    byte* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tab;
    s64 maximum, offset;
    void (*read)();
    bool (*write)(Buffer*, int);
    unsigned state : 2;
};
struct FS
{
    struct Methods
    {
        void* pad[10];
        bool (*Exists)(FS*, const char*, const char*);
        void* pad2[3];
        bool (*Read)(FS*, const char*, const char*, Buffer*, size_t, size_t, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Memory*, void*);
    }* methods;
};
struct Cmd
{
    struct Methods
    {
        void* pad[4];
        const char* (*Check)(Cmd*, const char*, const char**);
        void (*Remove)(Cmd*, const char*);
    }* methods;
};
struct Caps { byte pad[20]; byte flags; };
struct Device
{
    struct Methods { void* pad[48]; Caps* (*Get)(Device*); }* methods;
};
extern "C"
{
extern Device* g_Device_14D40B378;
extern Cmd g_Command_141F07600;
extern bool g_Ready_167208B0D, g_Timer_1696CC5B9, g_Skip_14D40BAD6, g_Playing_14B37DEA1;
extern unsigned (*BeginPeriod_141296DE0)(unsigned);
extern void (*Sleep_1412968F8)(unsigned);
extern int (*ShowCursor_141296AD0)(int);
void Play_140299590(const char*);
extern Manager* g_Manager_14D40B390;
extern Memory* g_Memory_14D40B538;
void Read_1401F9930();
bool Write_14047F000(Buffer*, int);
Memory* Init_140462930();
s64 Next_14047E8C0(Buffer*, byte*, char*, s64);
}
static FORCEINLINE Cmd* Command()
{
    Cmd* cmd = &g_Command_141F07600;
    if (!g_Ready_167208B0D)
        cmd = nullptr;
    return cmd;
}
static FORCEINLINE bool Check(const char* option)
{
    Cmd* cmd = Command();
    return cmd->methods->Check(cmd, option, nullptr) != nullptr;
}
template <class T> static FORCEINLINE void Free(T*& data)
{
    if (data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, data);
    }
}
}

// @decomp va=0x140299ba0 symbol=Videos_140299BA0 status=matched name=sub_140299ba0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Videos_140299BA0()
{
    if (g_Skip_14D40BAD6)
        return;
    if (!(g_Device_14D40B378->methods->Get(g_Device_14D40B378)->flags & 1))
    {
        if (!g_Timer_1696CC5B9)
        {
            g_Timer_1696CC5B9 = true;
            BeginPeriod_141296DE0(1);
        }
        Sleep_1412968F8(1000);
    }
    bool end = Check("-endgamevid");
    bool recap = Check("-recapvid");
    if (!g_Manager_14D40B390->fs.methods->Exists(&g_Manager_14D40B390->fs, "media/HealthWarning.txt", nullptr)
        && !end && !recap && (Check("-dev") || Check("-allowdebug") || Check("-toconsole")))
        return;
    const char* path = "media/startupvids.txt";
    if (end)
    {
        Cmd* cmd = Command();
        cmd->methods->Remove(cmd, "+map");
        cmd = Command();
        cmd->methods->Remove(cmd, "+load");
        path = "media/EndGameVids.txt";
    }
    else if (recap)
        path = "media/RecapVids.txt";
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    FS* fs = &g_Manager_14D40B390->fs;
    auto* methods = fs->methods;
    g_Playing_14B37DEA1 = true;
    if (methods->Read(fs, path, "GAME", &buffer, 0, 0, nullptr))
    {
        ShowCursor_141296AD0(0);
        byte breaks[256] = {};
        char name[260];
        while (int(Next_14047E8C0(&buffer, breaks, name, sizeof(name))) > 0)
            Play_140299590(name);
        ShowCursor_141296AD0(1);
    }
    if (buffer.grow >= 0)
        Free(buffer.data);
    g_Playing_14B37DEA1 = false;
}
