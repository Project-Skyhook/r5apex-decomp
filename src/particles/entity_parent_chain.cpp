#include "tier0/platform.h"


namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x24];
};
extern "C" EntSlot g_entList_14241f1a8[];

static FORCEINLINE u8* ResolveParent(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_14241f1a8[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

// @decomp va=0x140b618b0 symbol=FindParentAlive_140B618B0 status=cleaned name=sub_140b618b0 subsys=particles
extern "C" DECOMP_NOINLINE u8* FindParentAlive_140B618B0(u8* ent)
{
    while (ent)
    {
        typedef bool (__fastcall* AliveFn)(u8*);
        if (ent && reinterpret_cast<AliveFn>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
            return ent;
        u8* parent = ResolveParent(*reinterpret_cast<u32*>(ent + 0x3a0));
        if (ent == parent)
            break;
        ent = parent;
    }
    return nullptr;
}
