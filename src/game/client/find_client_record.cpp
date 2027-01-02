// @decomp-ltcg
#include "tier1/stricmp.h"
#include "tier0/wide_bits.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

namespace
{
struct Data
{
    byte pad[0x1e8];
    const char* name;
    byte reserved[16];
    s64 size;
    FORCEINLINE const char* Get() const { return size ? name : ""; }
};
struct Object { byte pad[0x98]; Data* data; };
struct Entry { byte pad[32]; Object* object; };
struct List { byte pad[16]; Entry* entries; byte gap[16]; int count; };
}

// @decomp va=0x140904d90 symbol=FindClientRecord_140904D90 status=cleaned name=FindClientRecord subsys=client_entities
extern "C" DECOMP_NOINLINE int FindClientRecord_140904D90(List* self, const char* name)
{
    for (int i = 0; i < self->count; ++i)
    {
        auto* data = self->entries[i].object->data;
        const char* text;
        if (data && WideOps::ThroughSimd(data->size) && *data->name)
            text = data->Get();
        else
            text = "null";
        if (!Compare_140466D30(text, name))
            return i;
    }
    return -1;
}
