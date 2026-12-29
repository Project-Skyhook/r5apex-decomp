// Source Engine server AI: handle-validated notification helper.
#include "tier0/platform.h"

namespace
{
struct EntSlot_am
{
    void* ent;
    u32   serial;
    u32   pad0c;
    u8    pad10[0x20];
};
static_assert(sizeof(EntSlot_am) == 0x30, "EntSlot_am size");
} // namespace

extern "C" {
extern EntSlot_am g_entList_14241f1a8[];
}

static FORCEINLINE u8* GetEnt_am(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot_am* e = &g_entList_14241f1a8[h & 0xffffu];
    return (e->serial == (h >> 16)) ? static_cast<u8*>(e->ent) : nullptr;
}

// @decomp va=0x140e97910 symbol=shared_vfunc_e97910 status=cleaned name=shared_vfunc_e97910 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void shared_vfunc_e97910(u8* self, u8* other)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x310);
    if (GetEnt_am(h))
    {
        u8* ent = GetEnt_am(h);
        typedef void (__fastcall* NotifyFn)(u8*, u8*);
        reinterpret_cast<NotifyFn>((*reinterpret_cast<void***>(ent))[0x408 / 8])(ent, other);
    }
    if (other[0x308] == 7)
        self[0x63f2] = 1;
}
