#include "tier0/platform.h"
#include <intrin.h>

struct HashEntry_3F9790
{
    u64 key;
    u64 pad_08;
    void* value;
    u64 pad_18;
};
struct HashTable_3F9790
{
    u8 pad_00[0x1000];
    HashEntry_3F9790 entries[0x40000];
};

extern "C" HashTable_3F9790 g_assetHash_16723FB30;
extern "C" void* g_plData_1671FB828;
extern "C" void* g_plPS_1671FB800;
extern "C" void* g_plVS_1671FB7F8;
extern "C" u64 HashStrAligned_14046CD60(const char* s);
extern "C" u64 HashStrUnaligned_14046CD70(const char* s);
extern "C" void* AssetHash_Find_140442170(u64 key);

static FORCEINLINE u64 HashStr_3F9790(const char* s)
{
    auto hash = (reinterpret_cast<uintptr_t>(s) & 3) ? HashStrUnaligned_14046CD70 : HashStrAligned_14046CD60;
    return hash(s);
}

static FORCEINLINE void* FindLightingData()
{
    const u64 k = 0x801ddf5308c66bc6ull;
    u32 idx = static_cast<u32>(k) & 0x3ffffu;
    u64 cur = g_assetHash_16723FB30.entries[idx].key;
    while (cur != k)
    {
        if (cur == 0)
            return nullptr;
        idx = (idx + 1u) & 0x3ffffu;
        cur = g_assetHash_16723FB30.entries[idx].key;
    }
    void* data = g_assetHash_16723FB30.entries[idx].value;
    _WriteBarrier();
    return data;
}

// @decomp va=0x1403f9790 symbol=ParticleLighting_InitShaders_1403F9790 status=cleaned name=ParticleLighting_InitShaders subsys=rendering
extern "C" DECOMP_NOINLINE void ParticleLighting_InitShaders_1403F9790()
{
    g_plData_1671FB828 = FindLightingData();
    u64 psKey = HashStr_3F9790("shader/particle_lighting_ps.rpak");
    g_plPS_1671FB800 = !psKey ? nullptr : AssetHash_Find_140442170(psKey);
    u64 vsKey = HashStr_3F9790("shader/particle_lighting_vs.rpak");
    g_plVS_1671FB7F8 = !vsKey ? nullptr : AssetHash_Find_140442170(vsKey);
}
