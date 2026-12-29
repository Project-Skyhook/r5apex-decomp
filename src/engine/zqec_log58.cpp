#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct FS
{
    struct Methods
    {
        void* pad;
        s64 (*Write)(FS*, const char*, size_t, void*);
        void* (*Open)(FS*, const char*, const char*, const char*, int);
        void (*Close)(FS*, void*);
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
struct String
{
    char* data;
    s64 capacity, grow, length;
};
struct Message
{
    void* vtable;
    byte flags;
    char text[256];
    size_t length;
};
struct Node { int left, right, parent, color; String key; };
struct Tree
{
    bool (*less)(const String*, const String*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
extern "C"
{
extern Manager* g_Manager_14D40B390;
extern Memory* g_Memory_14D40B538;
extern bool g_Enabled_141F06E30;
extern Tree g_Names_141F06F38;
extern String g_Folder_141F06F70, g_Base_141F06F90;
extern char g_Root_167EDD7B0[];
const char* Find_14047C870(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
int FindName_140269990(Tree*, String*);
Memory* Init_140462930();
void NormalizeCase_1411C1878(char*);
Message* StudioLog_CtorFormat(Message*, const char*, ...);
void Set_14047FA30(String*, const char*, size_t);
void Insert_140269840(Tree*, String*);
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

static FORCEINLINE void InitString(String& key, const char* name)
{
    key.data = nullptr;
    key.capacity = 0;
    key.grow = 0;
    key.length = 0;
    Set_14047FA30(&key, name, name ? strlen(name) + 1 : 0);
}

static FORCEINLINE void FreeString(String& key)
{
    key.length = 0;
    if (key.grow >= 0)
        Free(key.data);
}
}

// @decomp va=0x14044acb0 symbol=LogName_14044ACB0 status=cleaned name=sub_14044acb0 subsys=engine_core
extern "C" DECOMP_NOINLINE void LogName_14044ACB0(const char* path)
{
    if (!g_Enabled_141F06E30)
        return;

    int index;
    {
        String key;
        InitString(key, path);
        index = FindName_140269990(&g_Names_141F06F38, &key);
        FreeString(key);
    }
    if (index != -1)
        return;
    {
        String key;
        InitString(key, path);
        Insert_140269840(&g_Names_141F06F38, &key);
        FreeString(key);
    }

    const char* start = Find_14047C870(path, g_Root_167EDD7B0);
    if (!start)
        return;
    char name[260];
    Copy_1411BD6D0(name, start + strlen(g_Root_167EDD7B0) + 1, sizeof(name));
    name[259] = 0;
    NormalizeCase_1411C1878(name);
    for (char* ptr = name; *ptr; ++ptr)
        if (*ptr == '/' || *ptr == '\\')
            *ptr = '/';
    Message message;
    const char* filename = StudioLog_CtorFormat(&message, "%s\\%s\\%s",
        g_Base_141F06F90.length ? g_Base_141F06F90.data : "",
        g_Folder_141F06F70.length ? g_Folder_141F06F70.data : "", "all.lst")->text;
    FS* fs = (FS*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)&g_Manager_14D40B390->fs));
    void* file = fs->methods->Open(fs, (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)filename)), "at", "GAME", 0);
    if (file)
    {
        g_Manager_14D40B390->fs.methods->Write(&g_Manager_14D40B390->fs, "\"", 1, file);
        g_Manager_14D40B390->fs.methods->Write(&g_Manager_14D40B390->fs, name, strlen(name), file);
        g_Manager_14D40B390->fs.methods->Write(&g_Manager_14D40B390->fs, "\"\n", 2, file);
        g_Manager_14D40B390->fs.methods->Close(&g_Manager_14D40B390->fs, file);
    }
}
