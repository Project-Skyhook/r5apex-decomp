// Source Engine: Compact client weapons_and_combat leaf helpers.
#include "tier0/platform.h"

struct Ent_w6ccw { void (**vtable)(); u8 pad[0x12f8]; u32 hOwner; };
struct EntInfo_w6ccw { void* ent; s32 serial; u8 pad[0x14]; };
struct ListCli_w6ccw { u8 pad[0x1458]; s32 count; u32 handles[1]; };

extern "C" {
    extern EntInfo_w6ccw g_EntityList_1f33f58[];
    DECOMP_NOINLINE void Sub_7d06c0(void* ownerData, Ent_w6ccw* self);
}

static FORCEINLINE void* ResolveCli_w6ccw(u32 h)
{
    if (h == ~0u)
        return nullptr;
    EntInfo_w6ccw* info = &g_EntityList_1f33f58[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

// @decomp va=0x140a25f00 symbol=ClientWep_NotifyOwner_a25f00 status=cleaned name=sub_140a25f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWep_NotifyOwner_a25f00(Ent_w6ccw* self)
{
    u32 h = self->hOwner;
    Ent_w6ccw* owner = (h != ~0u && g_EntityList_1f33f58[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        ? static_cast<Ent_w6ccw*>(g_EntityList_1f33f58[static_cast<u16>(h)].ent)
        : nullptr;
    typedef void* (*Fn)(Ent_w6ccw*);
    void* data = reinterpret_cast<Fn>(owner->vtable[0x848 / 8])(owner);
    Sub_7d06c0(data, self);
}

// @decomp va=0x1409f8f80 symbol=CliList_FindEnt_9f8f80 status=cleaned name=sub_1409f8f80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CliList_FindEnt_9f8f80(ListCli_w6ccw* self, Ent_w6ccw* ent)
{
    typedef Ent_w6ccw* (*Fn)(Ent_w6ccw*);
    Ent_w6ccw* root = reinterpret_cast<Fn>(ent->vtable[0x3b0 / 8])(ent);
    Ent_w6ccw* target = root ? root : ent;
    for (s32 i = 0; i < self->count; ++i)
    {
        if (ResolveCli_w6ccw(self->handles[i]) == target)
            return i;
    }
    return -1;
}
