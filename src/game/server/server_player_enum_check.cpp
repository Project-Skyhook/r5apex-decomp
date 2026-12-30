#include "tier0/platform.h"

extern "C" bool CheckPlayerCond_140BABC00(u8* mgr, u8* player);

// @decomp va=0x140ddd780 size=86 symbol=PlayerEnum_Check_140DDD780 status=cleaned name=sub_140ddd780 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 PlayerEnum_Check_140DDD780(u8* self, u8* ent)
{
    if (!ent)
        return 0;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
        return 0;
    if (!CheckPlayerCond_140BABC00(*reinterpret_cast<u8**>(self + 8), ent))
        return 0;
    self[0x10] = 1;
    return 1;
}
