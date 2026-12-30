#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NetBitPair
{
    void** vtbl;     // 0x00
    u32    bits;     // 0x08
    u32    pad0C;    // 0x0C
    u32    pad10;    // 0x10
    u32    vals[2];  // 0x14

    FORCEINLINE void NotifyBitsChanged(u32* field)
    {
        using NotifyFn = void (*)(void*, u32*);
        auto* net = reinterpret_cast<u8*>(field) - 8;
        auto notify = **reinterpret_cast<NotifyFn**>(net);
        notify(net, field);
    }
};
}

// @decomp va=0x140bf9340 symbol=NetBitPair_Clear_140BF9340 status=cleaned name=NetBitPair_Clear subsys=particles
extern "C" DECOMP_NOINLINE void NetBitPair_Clear_140BF9340(NetBitPair* self)
{
    u32* field = &self->bits;
    u64 bitsAddress;
    _addcarry_u64(0, reinterpret_cast<u64>(field), 0, &bitsAddress);
    u32* pBits = reinterpret_cast<u32*>(bitsAddress);
    for (s32 i = 0; i < 2; ++i)
    {
        if (*pBits & (1u << i))
        {
            u32 next = *pBits & ~(1u << i);
            if (*pBits != next)
            {
                self->NotifyBitsChanged(pBits);
                *pBits = next;
            }
            self->vals[i] = 0;
        }
    }
    if (*pBits != 0)
    {
        self->NotifyBitsChanged(pBits);
        *pBits = 0;
    }
}
