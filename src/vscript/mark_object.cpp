#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Collectable;
struct Collectable
{
    struct Methods
    {
        void* reserved[2];
        void (*Mark)(Collectable*, Collectable**);
    }* methods;
};
struct Object
{
    int type;
    unsigned reserved;
    Collectable* ref;
};
}

// @decomp va=0x140b333b0 symbol=MarkObject_140B333B0 status=cleaned name=MarkObject subsys=particles
extern "C" DECOMP_NOINLINE void MarkObject_140B333B0(Object* value, Collectable** chain)
{
    const int type = value->type;
    if (type <= 0x8100000)
    {
        if (type == 0x8100000)
            goto mark;
        if (type <= 0x8001000)
        {
            if (type != 0x8001000 && type != 0x8000040 && type != 0x8000100 && type != 0x8000200)
                return;
        }
        else if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) != 0x8002000 && type != 0x8004000)
            return;
    }
    else
    {
        switch (type)
        {
        case 0x8200000:
        case 0xa000020:
        case 0xa000080:
        case 0xa008000:
        case 0xa400000:
            break;
        default:
            return;
        }
    }
mark:
    value->ref->methods->Mark(value->ref, chain);
}
