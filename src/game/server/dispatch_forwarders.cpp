// Server virtual and member argument-forwarding thunks.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" u64 ForwardTo_140B4E7C0(u64, u64);

// @decomp va=0x140cc9700 symbol=ForwardArgs_CC9700 status=cleaned name=ForwardArgs subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 ForwardArgs_CC9700(u64 a, u64, u64, u64)
{
    return ForwardTo_140B4E7C0(a, 0);
}

extern "C" u64 ForwardTo_140D69780(u64, u64);

// @decomp va=0x140d69770 symbol=ForwardArgs_D69770 status=cleaned name=ForwardArgs subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 ForwardArgs_D69770(u64 a, u64 b, u64, u64)
{
    return ForwardTo_140D69780(a, *reinterpret_cast<u64*>(b));
}

extern "C" u64 ForwardTo_14103EAB0(u64, u64);

// @decomp va=0x140d6b9b0 symbol=ForwardArgs_D6B9B0 status=cleaned name=CMoveHelperServer::ForwardArgs subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 ForwardArgs_D6B9B0(u64 a, u64, u64 c, u64)
{
    return ForwardTo_14103EAB0(*reinterpret_cast<u64*>(a + 8), c);
}

extern "C" u64 ForwardTo_140D8BFE0(u64, u64, u64);

// @decomp va=0x140d8bfa0 symbol=ForwardArgs_D8BFA0 status=cleaned name=ForwardArgs subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 ForwardArgs_D8BFA0(u64 a, u64 b, u64, u64)
{
    return ForwardTo_140D8BFE0(a, *reinterpret_cast<u64*>(b), *reinterpret_cast<u64*>(b + 8));
}

extern "C" u64 ForwardTo_140DC5C90(u64, u64, int, bool);

// @decomp va=0x140dc5f80 symbol=ForwardArgs_DC5F80 status=cleaned name=CPlayer::ForwardArgs subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 ForwardArgs_DC5F80(u64 a, u64 b, u64, u64)
{
    return ForwardTo_140DC5C90(a, b, -1, true);
}

extern "C" u64 ForwardTo_140BD6950(u64, u64, u64);

// @decomp va=0x140dd9eb0 symbol=ForwardArgs_DD9EB0 status=cleaned name=ForwardArgs subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 ForwardArgs_DD9EB0(u64 a, u64 b, u64, u64)
{
    return ForwardTo_140BD6950(a, a, b);
}
