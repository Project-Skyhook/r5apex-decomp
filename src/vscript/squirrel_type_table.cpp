// @decomp-ltcg
#include "tier0/platform.h"
#include <new>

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

// Keep structural type comparison visible during whole-program optimization.
static DECOMP_NOINLINE bool EqualValues_140B2C2B0(const Value* a, const Value* b)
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

namespace
{
struct MemAllocIface
{
    void** vtbl;
};

struct SQTypeTable
{
    u8     pad_00[0x43b0];
    s32    poolIdx; // +0x43b0
    u32    pad43b4;
    Value** items;  // +0x43b8
    u32    count;   // +0x43c0
    u32    cap;     // +0x43c4
};

extern "C" {
extern MemAllocIface* g_pMemAlloc_14d40b538;
extern u64            g_PoolBytes_14d4f3900[];
extern u64            g_TotalBytes_14d4f38f8;

void* MemAlloc_Get_140462930(void);
}
}

// @decomp va=0x141085180 symbol=SQTypeTable_Intern_141085180 status=cleaned name=SQFuncState::InternType subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 SQTypeTable_Intern_141085180(SQTypeTable* self, Value* item)
{
    u32 count = self->count;
    for (u32 i = 0; i < count; ++i)
    {
        if (EqualValues_140B2C2B0(self->items[i], item))
            return i;
    }
    u32 cap = self->cap;
    if (cap <= self->count)
    {
        u32 newCap = (count * 2) ? (count * 2) : 4;
        Value** old = self->items;
        u32 oldBytes = cap * 8;
        u32 newBytes = newCap * 8;
        g_PoolBytes_14d4f3900[self->poolIdx] += static_cast<s64>(newBytes) - static_cast<s64>(oldBytes);
        g_TotalBytes_14d4f38f8 += static_cast<s64>(newBytes) - static_cast<s64>(oldBytes);
        if (!g_pMemAlloc_14d40b538)
            g_pMemAlloc_14d40b538 = static_cast<MemAllocIface*>(MemAlloc_Get_140462930());
        self->items = static_cast<Value**>(
            reinterpret_cast<void* (*)(void*, void*, u64)>(g_pMemAlloc_14d40b538->vtbl[3])(
                g_pMemAlloc_14d40b538, old, newBytes));
        self->cap = newCap;
    }
    new (self->items + self->count++) Value*(item);
    return count;
}
