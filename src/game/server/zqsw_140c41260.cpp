// Server: filters entities by collision/filter group.
#include "tier0/platform.h"
extern "C" byte* g_GroupTable_141724338;

// @decomp va=0x140c41260 symbol=FilterGroup_140C41260 status=cleaned name=FilterGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE bool FilterGroup_140C41260(u8* self, u8* other, u32 unused, int group)
{
    if (!self)
        return true;
    typedef bool (__fastcall* Fn)(u8*, u8*, int, u32);
    if (!(*(Fn*)(*(u8**)self + 0x90))(self, other, group, unused))
        return false;
    u32 mask = *(u32*)(g_GroupTable_141724338 + (s64)group * 4 + 0x804c);
    return (mask & (1u << *(int*)(self + 0x3a4))) != 0;
}
