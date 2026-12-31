// @decomp va=0x140249430 symbol=InitDedicatedServerConfig_140249430 status=cleaned subsys=engine_core
#include "tier0/platform.h"

namespace
{
struct CommandLine
{
    void** vtable;
    s32 CheckParm(const char* name)
    {
        return reinterpret_cast<s32 (*)(CommandLine*, const char*)>(vtable[0x58 / 8])(this, name);
    }
};

struct NetIdentity
{
    u8 bytes[24];
};

extern "C" void* g_RngProvider_1696A9C88;
extern "C" u8 g_RngCS_141731318[];
extern "C" u32 g_RngSeed_141731310;
extern "C" u8 g_HostCS_1641E4900[];
extern "C" const char* g_DatacenterRegion_1666ED028;
extern "C" char g_DatacenterFile_1666ED250[128];
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" u8 g_CommandLineReady_167208B0D;
extern "C" NetIdentity g_ServerIdentity_1606868C8;
extern "C" u8 g_PartyDediOnly_14B37C844;
extern "C" u8 g_TrainingDedi_14B37C845;
extern "C" u8 g_StagingDedi_14B37CA23;
extern "C" u8 g_FiringRangeDedi_14B37C52E;

extern "C" __declspec(dllimport) long __stdcall BCryptOpenAlgorithmProvider(void**, const wchar_t*, const wchar_t*, unsigned long);
extern "C" __declspec(dllimport) long __stdcall BCryptGenRandom(void*, unsigned char*, unsigned long, unsigned long);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" const char* GetDatacenterRegion_140465100();
extern "C" void FormatBuffer_14047CBE0(char*, size_t, const char*, ...);
extern "C" NetIdentity* GetServerIdentity_140463890();

static FORCEINLINE CommandLine* GetCommandLine()
{
    CommandLine* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    return cmd;
}
} // namespace

extern "C" DECOMP_NOINLINE void InitDedicatedServerConfig_140249430()
{
    if (!g_RngProvider_1696A9C88)
    {
        if (BCryptOpenAlgorithmProvider(&g_RngProvider_1696A9C88, L"RNG", nullptr, 0) < 0)
            Error_140464C60("Failed to open rng algorithm");
    }
    u32 seed;
    if (BCryptGenRandom(g_RngProvider_1696A9C88, reinterpret_cast<unsigned char*>(&seed), 4, 0) < 0)
        Error_140464C60("Failed to generate random data");
    u32 val = seed;
    EnterCriticalSection(g_RngCS_141731318);
    g_RngSeed_141731310 = val;
    LeaveCriticalSection(g_RngCS_141731318);

    EnterCriticalSection(g_HostCS_1641E4900);
    const char* region = GetDatacenterRegion_140465100();
    LeaveCriticalSection(g_HostCS_1641E4900);

    g_DatacenterRegion_1666ED028 = region;
    FormatBuffer_14047CBE0(g_DatacenterFile_1666ED250, 0x80, "datacenters_v3_%s.txt", region);

    NetIdentity* id = GetServerIdentity_140463890();
    g_ServerIdentity_1606868C8 = *id;

    g_PartyDediOnly_14B37C844 = GetCommandLine()->CheckParm("-partyDediOnly") != 0;
    g_TrainingDedi_14B37C845 = GetCommandLine()->CheckParm("-trainingDedi") != 0;
    g_StagingDedi_14B37CA23 = GetCommandLine()->CheckParm("-stagingDedi") != 0;
    g_FiringRangeDedi_14B37C52E = GetCommandLine()->CheckParm("-firingRangeDedi") != 0;
}
