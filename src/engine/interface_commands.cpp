// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct CommandArgs
{
    int source;
    int count;
    byte pad08[0x410];
    const char* first;
    const char* second;
    const char* third;
};

static FORCEINLINE const char* CommandArgument(const char* text)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(text), 0, &address);
    return reinterpret_cast<const char*>(address);
}

struct Interface
{
    const void* const* methods;

    template<class... Args>
    FORCEINLINE void Invoke(size_t slot, Args... args)
    {
        using Method = void (*)(Interface*, Args...);
        reinterpret_cast<Method>(methods[slot])(this, args...);
    }
};
}
extern "C" Interface* g_FileSystem_14171A598;
extern "C" Interface g_EngineVGui_141741310;
extern "C" Interface g_Service_14172FF08;
extern "C" Interface g_Service_14172E1C8;
extern "C" Interface g_ClientService_1422E3280;
extern "C" void UpdateClientSettings_1405BB320();

// @decomp va=0x14021de40 size=23 symbol=DeleteEngineInterface status=cleaned
extern "C" DECOMP_NOINLINE void DeleteEngineInterface(void*, Interface* object)
{
    if (object)
        object->Invoke(0, 1);
}

// @decomp va=0x14021de60 size=8 symbol=GetEngineService_14172FF08 status=cleaned
extern "C" DECOMP_NOINLINE Interface* GetEngineService_14172FF08()
{
    return &g_Service_14172FF08;
}

// @decomp va=0x14021de70 size=8 symbol=GetEngineService_14172E1C8 status=cleaned
extern "C" DECOMP_NOINLINE Interface* GetEngineService_14172E1C8()
{
    return &g_Service_14172E1C8;
}

// @decomp va=0x140221f90 size=23 symbol=FileSystemCommand_50 status=cleaned
extern "C" DECOMP_NOINLINE void FileSystemCommand_50()
{
    if (g_FileSystem_14171A598)
        g_FileSystem_14171A598->Invoke(50);
}

// @decomp va=0x140221fb0 size=23 symbol=FileSystemCommand_49 status=cleaned
extern "C" DECOMP_NOINLINE void FileSystemCommand_49()
{
    if (g_FileSystem_14171A598)
        g_FileSystem_14171A598->Invoke(49);
}

// @decomp va=0x14023c9f0 size=56 symbol=EngineVGui_Command43 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_Command43(const CommandArgs* args)
{
    if (args->count >= 3)
    {
        const char* second = args->second;
        const char* first = args->count <= 1 ? "" : args->first;
        g_EngineVGui_141741310.Invoke(43, first, second);
    }
}

// @decomp va=0x14023ca30 size=21 symbol=EngineVGui_Command44 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_Command44()
{
    g_EngineVGui_141741310.Invoke(44);
}

// @decomp va=0x14023ca50 size=100 symbol=EngineVGui_Command45 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineVGui_Command45(const CommandArgs* args)
{
    if (args->count == 4)
    {
        const char* value = CommandArgument(args->third);
        const char* match = "true";
        const char* second = CommandArgument(args->second);
        const char* first = CommandArgument(args->first);
        g_EngineVGui_141741310.Invoke(45, first, second, strcmp(value, match) == 0);
    }
}

// @decomp va=0x14023cac0 size=21 symbol=EngineVGui_Command46 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_Command46()
{
    g_EngineVGui_141741310.Invoke(46);
}

// @decomp va=0x14023cae0 size=21 symbol=EngineVGui_Command47 status=cleaned
extern "C" DECOMP_NOINLINE void EngineVGui_Command47()
{
    g_EngineVGui_141741310.Invoke(47);
}

// @decomp va=0x1405bb2f0 size=24 symbol=ClientService_Notify status=cleaned
extern "C" DECOMP_NOINLINE void ClientService_Notify(void*, void* object)
{
    if (object)
        g_ClientService_1422E3280.Invoke(4, object);
}

// @decomp va=0x1405bb310 size=5 symbol=ClientService_Update status=cleaned
extern "C" DECOMP_NOINLINE void ClientService_Update()
{
    UpdateClientSettings_1405BB320();
}
