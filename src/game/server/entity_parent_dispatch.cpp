#include "game/server/entity_handle_lookup.h"

namespace
{
struct ParentHandle
{
    u32 index;

    FORCEINLINE bool IsValid() const
    {
        if (index == ~0u)
            return false;
        auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(index)];
        return slot.serial == index >> 16 && slot.entity;
    }

    FORCEINLINE u8* GetAssigned() const
    {
        auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(index)];
        return slot.serial != index >> 16 ? nullptr : slot.entity;
    }
};

template<int Offset>
static FORCEINLINE void ForwardToParent(const u8* self, void* value)
{
    ParentHandle handle = *reinterpret_cast<const ParentHandle*>(self + 0x310);
    if (!handle.IsValid())
        return;
    u8* parent = handle.GetAssigned();
    using Method = void (*)(u8*, void*);
    (*reinterpret_cast<Method**>(parent))[Offset / 8](parent, value);
}
}

// @decomp va=0x140cf88f0 size=76 symbol=ForwardParent_140CF88F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardParent_140CF88F0(const u8* self, void* value)
{
    ForwardToParent<0x408>(self, value);
}

// @decomp va=0x140cf89d0 size=76 symbol=ForwardParent_140CF89D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardParent_140CF89D0(const u8* self, void* value)
{
    ForwardToParent<0x418>(self, value);
}

// @decomp va=0x140cf8a20 size=76 symbol=ForwardParent_140CF8A20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardParent_140CF8A20(const u8* self, void* value)
{
    ForwardToParent<0x420>(self, value);
}
