#include "tier0/platform.h"

namespace
{
struct StateMgr
{
    u8 pad00[0xf0];
    void* defaultState;   // +0xf0
    u8 padf8[0x10];
    void* ssrShaders[2];  // +0x108
    u8 pad118[0x08];
    u64 initCount;        // +0x120
};
struct ShaderHashEntry
{
    u64 key;    // +0x00
    u64 pad08;  // +0x08
    void* val;  // +0x10
    u64 pad18;  // +0x18
};
static_assert(sizeof(ShaderHashEntry) == 0x20, "ShaderHashEntry");
struct ShaderHashTable
{
    u8 pad00[0x1000];
    ShaderHashEntry entries[0x40000];
};
extern "C" StateMgr* g_pStateMgr_14D3F7E88;
extern "C" ShaderHashTable g_shaderTable_16723FB30;
extern "C" void Render_InitDefaultState_1403FDE40();
extern "C" u64 HashStrAligned_14046CD60(const char* s);
extern "C" u64 HashStrUnaligned_14046CD70(const char* s);

FORCEINLINE void* LookupShader(u64 h)
{
    if (!h)
        return nullptr;
    u32 idx = static_cast<u32>(h) & 0x3ffffu;
    while (g_shaderTable_16723FB30.entries[idx].key != h)
    {
        if (!g_shaderTable_16723FB30.entries[idx].key)
            return nullptr;
        idx = (idx + 1) & 0x3ffffu;
    }
    return g_shaderTable_16723FB30.entries[idx].val;
}

}

// @decomp va=0x1403fea80 symbol=SSR_EnsureShaders_1403FEA80 status=cleaned name=SSR_EnsureShaders subsys=rendering
extern "C" DECOMP_NOINLINE void SSR_EnsureShaders_1403FEA80()
{
    auto* state = g_pStateMgr_14D3F7E88;
    ++state->initCount;
    if (!state->defaultState)
    {
        Render_InitDefaultState_1403FDE40();
        state = g_pStateMgr_14D3F7E88;
    }
    if (state->ssrShaders[0])
        return;
    const char* names[2] = {
        "shader/ssreflections_raytrace.rpak",
        "shader/ssreflections_composite.rpak"
    };
    size_t i = 0;
    size_t remaining = 2;
    do
    {
        const char* name = names[i];
        auto hash = (reinterpret_cast<uintptr_t>(name) & 3u)
            ? HashStrUnaligned_14046CD70 : HashStrAligned_14046CD60;
        u64 h = hash(name);
        void* found = LookupShader(h);
        g_pStateMgr_14D3F7E88->ssrShaders[i++] = found;
    } while (--remaining);
}
