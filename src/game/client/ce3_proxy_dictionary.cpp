#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CMaterialProxyDict::vfunc_2 (RegisterMaterialProxy).
// ---------------------------------------------------------------------------

namespace
{
using ProxyCreator = void* (*)();

struct Creators
{
    ProxyCreator* entries;
    s64 capacity;
    s64 growSize;
    int count;
};

struct ProxyDictionary
{
    void* methods;
    Creators creators;
    byte names[1];
};

extern "C" u16* AddSymbol_140480280(void*, u16*, const char*);
extern "C" void GrowCreators_140226BF0(Creators*, int, int);
}

// @decomp va=0x140707160 symbol=RegisterMaterialProxy status=cleaned name=CMaterialProxyDict::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterMaterialProxy(ProxyDictionary* dictionary, const char* name, ProxyCreator creator)
{
    auto* creators = &dictionary->creators;
    u16 result;
    constexpr size_t nameOffset = offsetof(ProxyDictionary, names) - offsetof(ProxyDictionary, creators);
    AddSymbol_140480280(reinterpret_cast<byte*>(creators) + nameOffset, &result, name);
    const int symbol = result;
    if (creators->count <= symbol)
    {
        const int requested = symbol + 1;
        if (creators->count < requested)
            GrowCreators_140226BF0(creators, creators->count, requested - creators->count);
    }
    creators->entries[symbol] = creator;
}
