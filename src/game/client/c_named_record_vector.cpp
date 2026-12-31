// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "tier1/stricmp.h"

namespace
{
struct NamedRecord
{
    byte prefix[8];
    const char* name;
    byte padding[0x70];
};
struct NamedVector
{
    NamedRecord* data;
    byte padding[0x10];
    s32 count;
};
extern "C" void* NamedRecord_Move_14119E100(void*, const void*, size_t);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x1409087d0 size=166 symbol=NamedVec80_Remove_1409087D0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void NamedVec80_Remove_1409087D0(const char* name, NamedVector* vector)
{
    for (s32 i = vector->count - 1; i >= 0; --i)
    {
        auto* data = vector->data;
        if (!Compare_140466D30(data[i].name, name))
        {
            const s64 move = vector->count - i - 1;
            if (move > 0)
                NamedRecord_Move_14119E100(&data[i], &data[i + 1], static_cast<size_t>(move) * sizeof(NamedRecord));
            --vector->count;
        }
    }
}
