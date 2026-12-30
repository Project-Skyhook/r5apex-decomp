#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Node
{
    byte pad00[0x48];
    byte type;
    byte pad49[0x5];
    u16 flags;
    byte reserved[8];
};
extern "C" s16 g_Base_141322F68;
extern "C" Node** g_Pages_167200588;
}

// @decomp va=0x140411200 symbol=MaterialNode_SetMode status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void MaterialNode_SetMode(s16 id, byte mode)
{
    u32 index = id - g_Base_141322F68;
    Node& node = g_Pages_167200588[index >> 7][index & 127];
    if (mode == 2 && g_Pages_167200588[index >> 7][index & 127].type == 1)
        mode = 1;
    node.flags &= 0xfffc;
    node.flags |= mode;
}
