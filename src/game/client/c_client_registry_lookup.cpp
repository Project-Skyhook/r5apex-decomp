#include "tier0/platform.h"
#include <intrin.h>

namespace
{
using Factory = void* (*)();
struct Registry
{
    byte reserved[8];
    Factory* entries;
    byte padding[0x18];
    byte lookup[8];
};
extern "C" u16* Lookup_140480190(void*, u16*, const char*);
}

// @decomp va=0x140707280 symbol=CreateByName_140707280 status=cleaned name=CreateByName subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateByName_140707280(Registry* registry, const char* name)
{
    u16 id;
    {
        u16 result;
        id = *Lookup_140480190(registry->lookup, &result, name);
    }
    if (id == 0xffff)
        return nullptr;
    Factory create = registry->entries[id];
    return create();
}
