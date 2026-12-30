// @decomp-flags /fp:precise
#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

namespace
{
struct Time { u8 reserved[0x10]; float now; };
extern "C" Time* g_Time_14171F448;
using Query = bool (*)(u8*, bool);
extern "C" bool CheckEntity_1406184C0(u8*);
}

// @decomp va=0x1407d4d00 symbol=CheckParentState_1407D4D00 status=cleaned name=CheckParentState subsys=animation
extern "C" DECOMP_NOINLINE bool CheckParentState_1407D4D00(u8* self, bool option)
{
    u8 flags = u8(*reinterpret_cast<u32*>(self + 0x3ec) >> 11);
    if (flags & 1)
        return false;
    if (*reinterpret_cast<float*>(self + 0x19c) > g_Time_14171F448->now)
        return CheckEntity_1406184C0(self);
    u8* parent = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x118));
    using Inherit = bool (*)(u8*);
    if (parent && (*reinterpret_cast<Inherit**>(self))[0x6a8 / 8](self))
        return (*reinterpret_cast<Query**>(parent))[0x6a0 / 8](parent, option);
    return false;
}
