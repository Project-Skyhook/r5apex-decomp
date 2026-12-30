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

#include "mathlib/vector.h"

extern "C" void BaseView_14067A790(u8*, Vector*);

// @decomp va=0x14067a690 symbol=GetLinkedView_14067A690 status=cleaned name=GetLinkedView subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetLinkedView_14067A690(u8* self, Vector* result)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x31a4);
    if (ResolveClientHandle(handle))
    {
        u8* linked = ResolveClientHandle(handle);
        using Get = u8* (*)(u8*);
        u8* model = (*reinterpret_cast<Get**>(linked))[0x110 / 8](linked);
        if (model)
        {
            Vector& offset = *reinterpret_cast<Vector*>(model + 0xb8);
            Vector& value = *reinterpret_cast<Vector*>(self + 0x3204);
            if (offset.x != value.x || offset.y != value.y || offset.z != value.z)
            {
                offset.x = value.x;
                offset.y = value.y;
                offset.z = value.z;
            }
            using Query = void (*)(u8*, Vector*);
            (*reinterpret_cast<Query**>(model))[0x760 / 8](model, result);
            return result;
        }
    }
    BaseView_14067A790(self, result);
    return result;
}
