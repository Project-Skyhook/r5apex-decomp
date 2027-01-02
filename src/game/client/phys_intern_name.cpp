#include "tier0/platform.h"

namespace PhysicsNames {
struct Symbol {
    u16 id;
};
struct SymbolTable {
    Symbol Find_140480190(const char*);
    Symbol Add_140480280(const char*);
};
struct PhysicsHook {
    struct Methods {
        void* reserved[65];
        void (*Register)(PhysicsHook*, const char*, u64);
    }* methods;
};
struct SymbolResult {
    Symbol symbol;
    u16 padding[3];
};
extern "C" {
extern SymbolTable g_PhysSymbols_141F10CD8;
extern PhysicsHook* g_PhysHook_14D40B2F0;
}
}

using namespace PhysicsNames;

// @decomp va=0x1405be010 size=97 status=cleaned symbol=Phys_InternName_1405BE010 subsys=client_entities
extern "C" DECOMP_NOINLINE void Phys_InternName_1405BE010(SymbolResult result, const char* name)
{
    result.symbol = g_PhysSymbols_141F10CD8.Find_140480190(name);
    if (result.symbol.id == 0xffffu)
    {
        g_PhysSymbols_141F10CD8.Add_140480280(name);
        PhysicsHook* hook = g_PhysHook_14D40B2F0;
        hook->methods->Register(hook, name, 0);
    }
}
