#include "tier0/platform.h"

extern "C" u8* sub_140B5E5F0(void* ent);

// @decomp va=0x140c61de0 symbol=IsAllowedToAttachZiplines_Impl_140C61DE0 status=cleaned name=IsAllowedToAttachZiplines_Impl subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsAllowedToAttachZiplines_Impl_140C61DE0(u8* entity)
{
    using PtrFn = void* (*)(u8*);
    if (!entity)
        return false;
    if ((*reinterpret_cast<PtrFn**>(entity))[0x298 / 8](entity))
        return false;
    if (!static_cast<bool>((*reinterpret_cast<u32*>(entity + 0xD8) >> 20) & 1))
        return false;
    u8* root = sub_140B5E5F0(entity);
    if (!(*reinterpret_cast<PtrFn**>(root))[0x258 / 8](root))
        return true;
    return static_cast<bool>((*reinterpret_cast<u32*>(root + 0xD8) >> 20) & 1);
}
