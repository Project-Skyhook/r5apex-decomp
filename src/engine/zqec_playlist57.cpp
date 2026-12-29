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
struct Cmd
{
    struct Methods { void* pad[4]; const char* (*Check)(Cmd*, const char*, const char**); }* methods;
};
struct FS
{
    struct Methods
    {
        void* pad[6];
        u64 (*Size)(FS*, const char*, const char*);
        void* pad2[7];
        bool (*Read)(FS*, const char*, const char*, Buffer*, u64, u64, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* pad;
        byte* (*Alloc)(Memory*, size_t);
        void* pad2[3];
        void (*Free)(Memory*, void*);
    }* methods;
};
extern "C"
{
extern Cmd g_Command_141F07600;
extern bool g_Ready_167208B0D;
extern Manager* g_Manager_14171A598;
extern Memory* g_Memory_14D40B538;
extern byte* g_Playlist_16705BA30;
extern u32 g_Length_16705B98C;
void Read_1401F9930();
bool Write_14047F000(Buffer*, int);
Memory* Init_140462930();
void SetExternal_140480C50(Buffer*, byte*, size_t);
}
}

// @decomp va=0x140277a20 symbol=LoadPlaylist_140277A20 status=cleaned name=LoadPlaylist subsys=engine_core
extern "C" DECOMP_NOINLINE bool LoadPlaylist_140277A20()
{
    const char* argument = nullptr;
    Cmd* command = &g_Command_141F07600;
    if (!g_Ready_167208B0D)
        command = nullptr;
    const char* filename = "playlists_r5.txt";
    if (command->methods->Check(command, "-playlistFile", &argument) && argument)
        filename = argument;

    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    u64 length = g_Manager_14171A598->fs.methods->Size(&g_Manager_14171A598->fs, filename, "GAME");
    g_Length_16705B98C = u32(length) + 1;
    if (g_Playlist_16705BA30)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, g_Playlist_16705BA30);
    }
    size_t size = g_Length_16705B98C;
    if (!g_Memory_14D40B538)
        g_Memory_14D40B538 = Init_140462930();
    g_Playlist_16705BA30 = g_Memory_14D40B538->methods->Alloc(g_Memory_14D40B538, size);
    SetExternal_140480C50(&buffer, g_Playlist_16705BA30, g_Length_16705B98C);
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.error = 0;
    buffer.flags = 0;
    buffer.offset = 0;
    buffer.maximum = -1;
    if (buffer.capacity < 1 && !buffer.write(&buffer, 1))
    {
        byte error;
        _addcarry_u8(0, buffer.error | 1, 0, &error);
        buffer.error = error & ~1;
    }
    else
        buffer.data[-buffer.offset] = 0;
    buffer.maximum = 0;
    bool ok;
    if (g_Manager_14171A598->fs.methods->Read(&g_Manager_14171A598->fs, filename, "GAME", &buffer, g_Length_16705B98C, 0, nullptr))
    {
        g_Playlist_16705BA30[u32(length)] = 0;
        ok = true;
    }
    else
        ok = false;
    if (buffer.grow >= 0 && buffer.data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, buffer.data);
    }
    return ok;
}
