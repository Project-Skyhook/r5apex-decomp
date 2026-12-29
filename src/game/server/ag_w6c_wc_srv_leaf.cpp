// Source Engine: Server weapon entity-list lookup helper.
#include "tier0/platform.h"

struct EntInfoSrv_w6csl { void* ent; s32 serial; u8 pad[0x24]; };
struct EntV_w6csl { void (**vtable)(); };
struct ListSrv_w6csl { u8 pad[0x1348]; s32 count; u32 handles[1]; };

extern "C" {
    extern EntInfoSrv_w6csl g_SrvEntList_241f1a8[];
}

// @decomp va=0x140fbbcb0 symbol=SrvList_FindEnt_fbbcb0 status=cleaned name=sub_140fbbcb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SrvList_FindEnt_fbbcb0(ListSrv_w6csl* self, EntV_w6csl* ent)
{
    typedef EntV_w6csl* (*Fn)(EntV_w6csl*);
    EntV_w6csl* root = reinterpret_cast<Fn>(ent->vtable[0x480 / 8])(ent);
    if (root)
        ent = root;
    for (s32 i = 0; i < self->count; ++i)
    {
        u32 h = self->handles[i];
        EntV_w6csl* cur = (h != ~0u && g_SrvEntList_241f1a8[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
            ? static_cast<EntV_w6csl*>(g_SrvEntList_241f1a8[static_cast<u16>(h)].ent)
            : nullptr;
        if (cur == ent)
            return i;
    }
    return -1;
}
