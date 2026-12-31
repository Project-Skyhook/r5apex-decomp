// @decomp-ltcg
#include "tier0/platform.h"
#include "tier1/stricmp.h"

namespace
{
struct ClassEntry
{
    void* (*createFn)();
    u32 pad08;
    char name[0x3c];
};
static_assert(sizeof(ClassEntry) == 0x48, "Class registry entry layout");

struct ClassMap
{
    byte pad00[0x10];
    byte* entries;
    byte pad18[0x12];
    u16 count;
};
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

// @decomp va=0x1405c5320 symbol=CreateMappedEntity_1405C5320 status=cleaned name=CClassMap::CreateEntity subsys=client_entities
extern "C" void* CreateMappedEntity_1405C5320(const ClassMap* self, const char* name)
{
    const s64 count = self->count;
    for (s64 index = 0; index < count; ++index)
    {
        const auto entries = reinterpret_cast<u64>(self->entries);
        constexpr u32 entryWords = sizeof(ClassEntry) / sizeof(u64);
        constexpr u32 headerWords = 2;
        const u32 offset = (static_cast<u16>(index) * entryWords + headerWords) * sizeof(u64);
        auto* entry = reinterpret_cast<const ClassEntry*>(entries + offset);
        if (entry && Compare_140466D30(entry->name, name) == 0)
        {
            auto create = entry->createFn;
            if (create)
                return create();
        }
    }
    return nullptr;
}
