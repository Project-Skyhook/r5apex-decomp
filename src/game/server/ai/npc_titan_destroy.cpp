#include "tier0/memalloc.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
extern "C" byte g_TitanMethods_1415B0A08[];
extern "C" byte g_TitanInterface_1415B0110[];
extern "C" byte g_TitanCallback_1415B00C0[];
extern "C" void RemoveChild_140E37010(void*);
extern "C" void DestroyBaseTitan_140D859C0(byte*);
extern "C" void SizedDelete_1401B3280(void*, size_t);

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    auto* slot = &ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    if (slot->serial != (handle >> 16))
        return nullptr;
    return slot->entity;
}
}

// @decomp va=0x14102d8f0 size=219 status=cleaned symbol=DestroyTitan_14102D8F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DestroyTitan_14102D8F0(byte* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = g_TitanMethods_1415B0A08;
    *reinterpret_cast<void**>(self + 0x5960) = g_TitanInterface_1415B0110;
    *reinterpret_cast<void**>(self + 0x5968) = g_TitanCallback_1415B00C0;
    const u32& handle = *reinterpret_cast<u32*>(self + 0x6ae0);
    if (Resolve(handle))
    {
        if (byte* child = Resolve(handle))
            RemoveChild_140E37010(child + 0x40);
    }
    DestroyBaseTitan_140D859C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            MemAlloc_Get()->FreeImpl(self);
            return self;
        }
        SizedDelete_1401B3280(self, 0x6b70);
    }
    return self;
}
