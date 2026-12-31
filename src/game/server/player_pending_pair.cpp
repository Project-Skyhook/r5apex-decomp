#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct UtlStr
{
    char* ptr; // +0x00
    s64   cap; // +0x08
    u8    pad10[0x08];
    s64   len; // +0x18
};
extern "C" void UtlStr_Grow_1401c8320(UtlStr* s, s64 delta);
extern "C" void Player_ApplyPair_140b895e0(void* self, const char* a, const char* b);
extern "C" void UtlStr_Set_14047fa30(UtlStr* s, s32 a, s32 b);

static FORCEINLINE void EnsureTerminator(UtlStr* text)
{
    const s64 one = 1;
    if (text->len == 0)
    {
        text->len = one;
        _ReadWriteBarrier();
        const s64 available = text->cap;
        if (available < 1)
        {
            UtlStr_Grow_1401c8320(text, static_cast<s64>(static_cast<u64>(one) - static_cast<u64>(available)));
            const s64 capacity = static_cast<const volatile UtlStr*>(text)->cap;
            if (capacity < one)
                text->len = capacity;
        }
        text->ptr[0] = 0;
    }
}
}

// @decomp va=0x140bed090 symbol=Player_FlushPendingPair_140BED090 status=cleaned name=Player_FlushPendingPair subsys=particles
extern "C" DECOMP_NOINLINE void Player_FlushPendingPair_140BED090(u8* self)
{
    u64 state = *reinterpret_cast<u64*>(self + 0x6a40);
    if (state == 0)
        return;
    _ReadWriteBarrier();
    if (state == 1)
        return;
    auto* b = reinterpret_cast<UtlStr*>(self + 0x6a48);
    EnsureTerminator(b);

    const char* textB = static_cast<const volatile UtlStr*>(b)->ptr;
    auto* a = reinterpret_cast<UtlStr*>(self + 0x6a28);
    EnsureTerminator(a);

    Player_ApplyPair_140b895e0(self, a->ptr, textB);
    UtlStr_Set_14047fa30(a, 0, 0);
    UtlStr_Set_14047fa30(b, 0, 0);
}
