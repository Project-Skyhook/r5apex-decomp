#include "tier0/platform.h"

namespace
{
struct Signature
{
    byte count, mode, flags, reserved;
    s16 result;
    s16 args[1];
};

struct Value
{
    int type;
    int reserved;
    union
    {
        struct { int first, second; };
        u64 number;
        Signature* signature;
        Value* link;
    };

    FORCEINLINE bool IsLiteral(int n) const
    {
        return type == 0 && first == n;
    }
};
}

// @decomp va=0x140b2c2b0 symbol=EqualValues_140B2C2B0 status=cleaned name=EqualValues subsys=particles
extern "C" DECOMP_NOINLINE bool EqualValues_140B2C2B0(const Value* a, const Value* b)
{
    if (a->type != b->type)
    {
        if (a->type == 8)
            return EqualValues_140B2C2B0(a->link, b);
        if (b->type == 8)
            return EqualValues_140B2C2B0(a, b->link);
        return false;
    }
    switch (b->type)
    {
    case 0:
        return a->first == b->first;
    case 1:
        if (a->first != b->first)
            return false;
        return EqualValues_140B2C2B0(a + a->second, b + b->second);
    case 2:
        return a->number == b->number;
    case 3:
    case 4:
        return EqualValues_140B2C2B0(a + a->first, b + b->first);
    case 5:
        if (a->signature->count != b->signature->count ||
            a->signature->flags != b->signature->flags ||
            a->signature->mode != b->signature->mode ||
            !EqualValues_140B2C2B0(a + a->signature->result, b + b->signature->result))
            return false;
        for (int i = 0; i < a->signature->count; ++i)
            if (!EqualValues_140B2C2B0(a + a->signature->args[i], b + b->signature->args[i]))
                return false;
        return true;
    case 6:
        if (EqualValues_140B2C2B0(a + a->second, b + b->second))
            return true;
        return a->IsLiteral(0x8000040) && b[b->second].IsLiteral(0);
    case 7:
        return (EqualValues_140B2C2B0(a + a->first, b + b->first) &&
                EqualValues_140B2C2B0(a + a->second, b + b->second)) ||
            (a->IsLiteral(0xa000020) && b[b->first].IsLiteral(0) && b[b->second].IsLiteral(0));
    case 8:
        return EqualValues_140B2C2B0(a->link, b->link);
    default:
        return false;
    }
}
