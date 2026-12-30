#include "tier0/platform.h"

extern "C" u32 EntityFilterFallback_140EDB3F0(u8*, u8*, u32);

// @decomp va=0x140d2ab20 size=96 symbol=Entity_ForwardFilterOrApply_140D2AB20 status=cleaned name=shared_vfunc_d2ab20 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Entity_ForwardFilterOrApply_140D2AB20(u8* self, u8* ent)
{
    u8* filter = *reinterpret_cast<u8**>(self + 0x5a08);
    if (filter)
    {
        return (*reinterpret_cast<u32 (**)(u8*, u8*)>(*reinterpret_cast<u8**>(filter) + 0x20))(filter, ent);
    }
    u32 val = (*reinterpret_cast<u32 (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xcd8))(self);
    if (val == 0)
        return 0;
    return EntityFilterFallback_140EDB3F0(self, ent, val);
}
