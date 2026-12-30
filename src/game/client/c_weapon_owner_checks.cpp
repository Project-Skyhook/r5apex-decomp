// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct EntitySlot
{
    u8* entity;
    u32 serial;
    byte pad[20];
};

extern "C" EntitySlot g_ClientEntityList_141F33F58[];

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    EntitySlot& slot = g_ClientEntityList_141F33F58[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
}

extern "C" float GetTotal_140A58FB0(u8*);

// @decomp va=0x140a4d960 size=109 subsys=weapons_and_combat status=cleaned symbol=WeaponOwnerDuration_140A4D960
extern "C" DECOMP_NOINLINE float WeaponOwnerDuration_140A4D960(u8* self)
{
    u8* owner = ResolveHandle(*reinterpret_cast<u32*>(self + 0x1300));
    float t = GetTotal_140A58FB0(self);
    using Check = bool (*)(u8*);
    if (owner && (*reinterpret_cast<Check**>(owner))[0x598 / 8](owner) && t < 0.1f)
        return 0.1f;
    return t;
}

extern "C" bool FallbackCheck_1407D4D00(u8*, bool);

// @decomp va=0x1409caae0 size=81 subsys=weapons_and_combat status=cleaned symbol=ClientWep_CheckOwnerOrFallback
extern "C" DECOMP_NOINLINE bool ClientWep_CheckOwnerOrFallback(u8* self, bool context)
{
    u8* ent = self;
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x3ec) >> 11) & 1u)
    {
        return false;
    }
    u8* owner = ResolveHandle(*reinterpret_cast<u32*>(ent + 0x1330));
    if (owner)
    {
        return (*reinterpret_cast<bool(__fastcall***)(u8*)>(owner))[0x6a0 / 8](owner);
    }
    return FallbackCheck_1407D4D00(ent, context);
}
