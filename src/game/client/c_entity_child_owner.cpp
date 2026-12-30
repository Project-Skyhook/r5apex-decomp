#include "game/client/entity_root_parent.h"
#include "game/shared/entity_handle.h"

namespace
{
static FORCEINLINE u8* ResolveAttachment(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    return g_entList_141f33f58[static_cast<u16>(handle)].serial == (handle >> 16)
        ? g_entList_141f33f58[static_cast<u16>(handle)].ent : nullptr;
}
}

extern "C" bool CheckClientOwner_1409D7470(u8*, u8*, bool);

// @decomp va=0x14080dc70 symbol=HasMatchingClientChild_14080DC70 status=cleaned name=HasMatchingClientChild subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasMatchingClientChild_14080DC70(u8* self)
{
    u8*& entity = *reinterpret_cast<u8**>(self + 8);
    u32 handle = *reinterpret_cast<u32*>(entity + 0x80c);
    u8* child = nullptr;
    if (EntityHandles::IsAssigned(handle))
    {
        child = ResolveAttachment(handle);
        _ReadWriteBarrier();
    }
    while (child)
    {
        using Query = bool (*)(u8*);
        if ((*reinterpret_cast<Query**>(child))[0x628 / 8](child))
        {
            u8* owner = ResolveAttachment(*reinterpret_cast<u32*>(child + 0x43c));
            if (CheckClientOwner_1409D7470(entity, owner, false))
                return true;
        }
        child = ResolveClientHandle(*reinterpret_cast<u32*>(child + 0x810));
    }
    return false;
}
