#include "tier0/platform.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

static FORCEINLINE u8* ResolveParent(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

// @decomp va=0x1407dbcc0 symbol=FindParentInterface_1407DBCC0 status=cleaned name=FindParentInterface subsys=animation
extern "C" DECOMP_NOINLINE u8* FindParentInterface_1407DBCC0(u8* ent)
{
    while (ent)
    {
        using Query = u8* (*)(u8*);
        if (ent)
        {
            u8* result = reinterpret_cast<Query>((*reinterpret_cast<void***>(ent))[0x550 / 8])(ent);
            if (result)
                return result;
        }
        u8* parent = ResolveParent(*reinterpret_cast<u32*>(ent + 0x43c));
        if (ent == parent)
            break;
        ent = parent;
    }
    return nullptr;
}
