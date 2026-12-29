// @decomp-ltcg
#include "tier0/platform.h"

extern "C" u32 g_Global_14D4ECF2C;
extern "C" u8 g_Global_14D4ECF94;
extern "C" void sub_141055B50(void* a, void* v);

// @decomp va=0x140d24f60 symbol=Script_SetEnableNPCs status=cleaned name=SetEnableNPCs subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_SetEnableNPCs(u8* v)
{
    s32 disabled = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(v + 88) + 24);
    if (disabled)
        g_Global_14D4ECF2C &= ~3u;
    else
        g_Global_14D4ECF2C |= 1u;
    g_Global_14D4ECF94 = (disabled == 0);
    u8* ctx = *reinterpret_cast<u8**>(v + 96);
    if (!*reinterpret_cast<s32*>(ctx + 17464))
        return 0;
    sub_141055B50(*reinterpret_cast<void**>(ctx + 17448), v);
    return -1;
}
