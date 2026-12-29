// Filesystem: initializes thread-safe filesystem logging state.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
union Lock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};
struct FileSystem
{
    byte pad[0x160];
    void* log;
    bool debug;
};
extern "C" Lock g_SymbolLock_1635A3C70;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" u8 g_PathSymbols_1635A3C10[];
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" u16 g_Bsp_14172DC8C;
extern "C" u16 g_Game_14172DA2C;
extern "C" void* g_CVar_14D40B348;
extern "C" void ConVar_Register_14046F2A0(int, void*);
extern "C" byte g_FileState_1635A3FC0[];
extern "C" void** g_CommandLine_141F07600;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" void InitializeFileState_1403993B0(void*);
extern "C" const char* GetEnvironment_1411BB8F0(const char*);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" void* OpenStream_1411B2A54(const char*, const char*);

__forceinline void InitializePathSymbol(u16& result, const char* name)
{
    auto& lock = g_SymbolLock_1635A3C70;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(g_PathSymbols_1635A3C10, &symbol, name);
    result = symbol;
    lock.word = 0;
}

__forceinline const char* GetOption(const char* name)
{
    auto* line = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return reinterpret_cast<const char*(*)(void*, const char*, const char*)>((*line)[9])(line, name, nullptr);
}
}

// @decomp va=0x14037ed60 symbol=InitializeFileSystemLog status=cleaned name=InitializeFileSystemLog subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int InitializeFileSystemLog(FileSystem* self)
{
    if (g_CVar_14D40B348)
        ConVar_Register_14046F2A0(0, nullptr);
    InitializePathSymbol(g_Bsp_14172DC8C, "BSP");
    InitializePathSymbol(g_Game_14172DA2C, "GAME");
    if (GetEnvironment_1411BB8F0("fs_debug") || GetOption("-fs_debug"))
        self->debug = true;
    if (const char* path = GetOption("-fs_log"))
    {
        self->log = OpenStream_1411B2A54(path, "w");
        if (!self->log)
            return 0;
        PrintStream_1401DBCB0(self->log, "@echo off\n");
        PrintStream_1401DBCB0(self->log, "setlocal\n");
        if (const char* target = GetOption("-fs_target"))
            PrintStream_1401DBCB0(self->log, "set fs_target=\"%s\"\n", target);
        PrintStream_1401DBCB0(self->log, "if \"%%fs_target%%\" == \"\" goto error\n");
        PrintStream_1401DBCB0(self->log, "@echo on\n");
    }
    InitializeFileState_1403993B0(g_FileState_1635A3FC0);
    return 1;
}
