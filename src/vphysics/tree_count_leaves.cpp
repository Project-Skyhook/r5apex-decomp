#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CountState
{
    u8 flag;
    byte padding[3];
    int count;
};
}

// @decomp va=0x14058b5a0 status=cleaned symbol=CountLeaves_14058B5A0 name=CountLeaves subsys=physics
extern "C" DECOMP_NOINLINE void CountLeaves_14058B5A0(void* ctx, CountState* st, byte* node)
{
    for (;;)
    {
        s32 off = *reinterpret_cast<s32*>(node + 4);
        if (off != 0 && node + off != nullptr)
            st->flag = 1;
        if (*reinterpret_cast<s32*>(node + 0x1c) != 0)
            CountLeaves_14058B5A0(ctx, st, node + 0x1c);
        else
            ++st->count;
        u64 nextAddress = reinterpret_cast<u64>(node);
        _addcarry_u64(0, *reinterpret_cast<s32*>(node), nextAddress, &nextAddress);
        byte* next = reinterpret_cast<byte*>(nextAddress);
        node = next;
        if (*reinterpret_cast<s32*>(next) == 0)
            break;
    }
    ++st->count;
}
