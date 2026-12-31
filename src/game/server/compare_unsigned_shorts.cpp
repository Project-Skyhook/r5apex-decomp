#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140de3340 symbol=CompareUnsignedShorts status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CompareUnsignedShorts(const u16* left, const u16* right)
{
    unsigned lhs;
    _addcarry_u32(0, *left, 0, &lhs);
    unsigned rhs;
    _addcarry_u32(0, *right, 0, &rhs);
    return lhs < rhs;
}
