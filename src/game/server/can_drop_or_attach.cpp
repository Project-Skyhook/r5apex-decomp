#include "game/server/entity_handle_lookup.h"

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (ServerHandles::IsAssigned(handle))
    {
        const u32 value = handle;
        if (ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(value)].serial == (value >> 16))
            return ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(value)].entity;
    }
    return nullptr;
}

// @decomp va=0x140cc9310 symbol=CanDropOrAttach_140CC9310 status=cleaned name=CanDropOrAttach subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CanDropOrAttach_140CC9310(u8* self)
{
    u8* owner = reinterpret_cast<u8* (*)(u8*)>((*reinterpret_cast<void***>(self))[0x240 / 8])(self);
    if (owner)
    {
        s32 state = *reinterpret_cast<s32*>(owner + 0x17fc);
        if ((state >= 2 && state <= 4) || state == 7)
            goto endTest;
        if (reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(owner))[0x2e8 / 8])(owner) &&
            *reinterpret_cast<s32*>(owner + 0x7b60) != 0)
            goto endTest;
    }
    if (ResolveHandle(*reinterpret_cast<u32*>(self + 0x310)) && *reinterpret_cast<s32*>(self + 0x30c) != 0)
        goto endTest;
    return true;
endTest:
    return false;
}
