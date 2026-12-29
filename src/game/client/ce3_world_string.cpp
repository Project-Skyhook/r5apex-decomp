#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_World::vfunc_24 (UpdateWorldResource).
// ---------------------------------------------------------------------------

namespace
{
struct WorldString
{
    byte reserved[0x58];
    const char* value;
};

extern "C" u32 g_WorldVarFlags_141F338E8;
extern "C" WorldString* g_WorldVarString_141F338F8;
extern "C" void* g_WorldResource_14D4138F8;
extern "C" u64 HashAlignedResourceName_14046CD60(const char*);
extern "C" u64 HashUnalignedResourceName_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);
}

// @decomp va=0x1406e70c0 symbol=UpdateWorldResource status=cleaned name=C_World::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateWorldResource()
{
    const char* name;
    if (g_WorldVarFlags_141F338E8 & 0x1000)
        name = "FCVAR_NEVER_AS_STRING";
    else
    {
        const char* value = g_WorldVarString_141F338F8->value;
        name = value ? value : "";
        if (!name[0])
            return;
    }

    auto hashName = (reinterpret_cast<uintptr_t>(name) & 3) ?
        HashUnalignedResourceName_14046CD70 : HashAlignedResourceName_14046CD60;
    const u64 hash = hashName(name);
    if (!hash)
        g_WorldResource_14D4138F8 = nullptr;
    else
        g_WorldResource_14D4138F8 = Pak_HashTableLookup(reinterpret_cast<void*>(hash));
}
