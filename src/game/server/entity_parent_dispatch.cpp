#include "game/server/entity_parent_handle.h"

namespace
{
template<int Offset>
static FORCEINLINE void ForwardToParent(const u8* self, void* value)
{
    ServerHandles::ParentHandle handle = *reinterpret_cast<const ServerHandles::ParentHandle*>(self + 0x310);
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
