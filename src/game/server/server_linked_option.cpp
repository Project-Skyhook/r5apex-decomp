#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntitySlot
{
    u8* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntitySlot g_ServerEntityList_14241F1A8[];

static FORCEINLINE u8* ResolveHandle(const u32& handle)
{
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)) == ~0u)
        return nullptr;
    EntitySlot& slot = g_ServerEntityList_14241F1A8[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
}

extern "C" float AI_GetOption_ed5ff0(u8*);

// @decomp va=0x140cb6320 size=88 subsys=server_and_world status=cleaned symbol=GetLinkedOption_140CB6320
extern "C" DECOMP_NOINLINE float GetLinkedOption_140CB6320(u8* self)
{
    using GetOption = u8* (*)(u8*);
    u8* option = (*reinterpret_cast<GetOption**>(self))[0xa58 / 8](self);
    if (u8* entity = ResolveHandle(*reinterpret_cast<u32*>(option + 0x44)))
        return *reinterpret_cast<float*>(entity + 0x2250);
    return AI_GetOption_ed5ff0(self);
}
