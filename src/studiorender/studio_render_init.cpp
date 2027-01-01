#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CpuFeatures { u32 size; u8 flags; };
struct MaterialSystem
{
    struct Methods
    {
        byte pad[0x90];
        void (*SetCallbacks)(MaterialSystem*, void*);
        byte pad98[8];
        bool (*IsStub)(MaterialSystem*);
        byte padA8[0x598 - 0xa8];
        void (*Precache)(MaterialSystem*, void*, int);
    }* methods;
};
struct Asset
{
    u64 guid;
    u64 type;
    void* data;
    u64 reserved;
};
struct AssetTable
{
    byte pad[0x1000];
    Asset entries[0x40000];
};
struct JobType
{
    void (*run)(void*);
    void* data;
    void* context;
    u64 stack;
    const char* label;
    u64 flags;
    unsigned count;
    bool serial;
    byte pad[11];
    u64 budget;
    byte tail[56];
};
static_assert(sizeof(JobType) == 128, "Job type size");

extern "C"
{
    const CpuFeatures* GetCpuFeatures_140463890();
    void ReportError_140464C60(const char*, ...);
    void InitGammaTables_1404271F0(float, float);
    void InitNoiseTables_140430DB0(u32);
    void ConVar_Register_14046F2A0(int, void*);
    void PrecacheMaterial_1404566F0(void*);
    void SetJobTypeAffinity_14045CD70(byte, u32, u32);
    extern bool g_TablesInitialized_14D403A2A;
    extern void* g_ConVars_14D40B348;
    extern MaterialSystem* g_Materials_14D40B320;
    extern void* g_Hardware_14D40B340;
    extern void* g_Callbacks_14C119A70[];
    extern AssetTable g_Registry_16723FB30;
    extern void* g_Defaults_167EDD8F0[2];
    extern void* g_ShaderAssets_1641E4368[2];
    extern volatile char g_TypeCount_167EDD977;
    extern volatile __int64 g_TypeMask_167EDD950;
    extern JobType g_JobTypes_167EE1E00[64];
    extern byte g_Queue_14D40B2D1;
    extern volatile __int64 g_Disabled_167F4C820;
}

static FORCEINLINE void* FindAsset(u64 guid)
{
    // Probe successive slots until the asset or an empty slot is found.
    u32 i = u32(guid) & 0x3ffff;
    while (g_Registry_16723FB30.entries[i].guid != guid)
    {
        if (!g_Registry_16723FB30.entries[i].guid)
            return nullptr;
        i = (i + 1) & 0x3ffff;
    }
    return g_Registry_16723FB30.entries[i].data;
}
}

// @decomp va=0x140456780 symbol=StudioRenderInit_140456780 status=cleaned name=CStudioRenderContext::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE int StudioRenderInit_140456780(void*)
{
    if (!g_TablesInitialized_14D403A2A)
    {
        if ((GetCpuFeatures_140463890()->flags & 0x18) != 0x18)
            ReportError_140464C60("SSE and SSE2 are required.");
        g_TablesInitialized_14D403A2A = true;
        InitGammaTables_1404271F0(2.2f, 2.2f);
        InitNoiseTables_140430DB0(0x31415926);
    }
    if (g_ConVars_14D40B348)
        ConVar_Register_14046F2A0(0, nullptr);
    if (!g_Materials_14D40B320 || !g_Hardware_14D40B340)
        return 0;
    g_Materials_14D40B320->methods->SetCallbacks(g_Materials_14D40B320, g_Callbacks_14C119A70);
    g_Defaults_167EDD8F0[0] = FindAsset(0xdbeceeff67cfaf2bULL);
    g_Defaults_167EDD8F0[1] = FindAsset(0x82d9b240c788f7b1ULL);
    void** next = g_Defaults_167EDD8F0;
    for (size_t left = 2; left; --left)
        g_Materials_14D40B320->methods->Precache(g_Materials_14D40B320, *next++, 16);

    // Each of the 64 job types owns one bit in the scheduler masks.
    const unsigned id = byte(_InterlockedExchangeAdd8(&g_TypeCount_167EDD977, 1));
    _InterlockedOr64(&g_TypeMask_167EDD950, 1ULL << id);
    JobType& type = g_JobTypes_167EE1E00[id];
    type.run = PrecacheMaterial_1404566F0;
    type.data = nullptr;
    type.context = nullptr;
    type.flags = 11;
    type.count = 0;
    type.serial = false;
    type.stack = 0x20000;
    type.label = "PrecacheMaterial";
    type.budget = 0x400000;
    g_Queue_14D40B2D1 = byte(id);
    SetJobTypeAffinity_14045CD70(byte(id), 1, 1);
    _InterlockedAnd64(&g_Disabled_167F4C820, ~(1ULL << g_Queue_14D40B2D1));

    const int result = g_Materials_14D40B320 && g_Hardware_14D40B340;
    if (result && !g_Materials_14D40B320->methods->IsStub(g_Materials_14D40B320))
    {
        g_ShaderAssets_1641E4368[0] = FindAsset(0x1cb415ea1e233c10ULL);
        g_ShaderAssets_1641E4368[1] = FindAsset(0x3f1e05ac469dc972ULL);
    }
    return result;
}
