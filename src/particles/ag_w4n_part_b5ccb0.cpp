// Source Engine particles: fixed-width (32-char) name lookup in 0x20-stride table.
#include "tier0/platform.h"

namespace AgW4nPartB5CCB0
{
struct Entry32
{
    u8 pad00[0x10];
    const char* name;
    u8 pad18[0x08];
};
static_assert(sizeof(Entry32) == 0x20, "Entry32 size");

struct Table
{
    u8 pad00[0x98];
    Entry32* entries;
    u8 padA0[0x10];
    int count;
};
} // namespace AgW4nPartB5CCB0

using namespace AgW4nPartB5CCB0;

// @decomp va=0x140b5ccb0 size=149 status=cleaned symbol=ParticleTable_FindName_140B5CCB0 name=sub_140b5ccb0 subsys=particles
extern "C" DECOMP_NOINLINE int ParticleTable_FindName_140B5CCB0(Table* self, const char* target)
{
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        const char* rawName = self->entries[i].name;
        const char* name = rawName ? rawName : "";
        s64 rem = 32;
        const char* p = name;
        bool eq = true;
        while (rem > 0)
        {
            u8 c1 = static_cast<u8>(*p);
            --rem;
            if (c1 != static_cast<u8>(target[p - name]))
            {
                eq = false;
                break;
            }
            if (c1 == 0)
                break;
            ++p;
        }
        if (eq)
            return i;
    }
    return -1;
}
