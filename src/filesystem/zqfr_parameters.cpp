// Filesystem/material: reads 2-, 3-, and 4-component parameter values.
#include "tier0/platform.h"

namespace
{
struct Entry
{
    unsigned short type, offset, length;
};

struct ParameterSet
{
    void* table;
    void* base;
    u8 padding[48];
    Entry* entries;
    u8* data;
};

template<int Count, int Slot>
__forceinline void ReadParameter(ParameterSet* set, short index, unsigned* result)
{
    if (index < 1000)
    {
        using Fetch = void (*)(void*, short, unsigned*);
        (*static_cast<Fetch**>(set->base))[Slot](set->base, index, result);
        return;
    }

    auto values = reinterpret_cast<unsigned*>(set->data + set->entries[index - 1000].offset);
    result[0] = values[0];
    result[1] = values[1];
    if (Count >= 3)
        result[2] = values[2];
    if (Count >= 4)
        result[3] = values[3];
}
}

// @decomp va=0x1403b68a0 symbol=ReadParameter2 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadParameter2(ParameterSet* set, short index, unsigned* result)
{
    ReadParameter<2, 110>(set, index, result);
}

// @decomp va=0x1403b68e0 symbol=ReadParameter3 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadParameter3(ParameterSet* set, short index, unsigned* result)
{
    ReadParameter<3, 111>(set, index, result);
}

// @decomp va=0x1403b6930 symbol=ReadParameter4 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadParameter4(ParameterSet* set, short index, unsigned* result)
{
    ReadParameter<4, 112>(set, index, result);
}
