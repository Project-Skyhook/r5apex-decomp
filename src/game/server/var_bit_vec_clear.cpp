#include "tier0/platform.h"
#include <string.h>

// @decomp va=0x140d26760 symbol=VarBitVec_Clear status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void VarBitVec_Clear(void*, u32** bits)
{
    u32* word = *bits;
    if (!word)
        return;
    memset(word, 0, sizeof(*word));
}
