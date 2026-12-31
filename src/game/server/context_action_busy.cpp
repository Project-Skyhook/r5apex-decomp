#include "game/server/weapon_clip_network.h"
#include <cstring>

namespace
{
struct SQHandle
{
    u8 value[16];
    u32 refs;
};
extern "C" const char* const g_ContextActionNames_14131AF90[];
extern "C" u8* g_pVM_14D4EA680;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void PushContextAction_14105A1A0(void*, const void*, s32);
}

// @decomp va=0x140b56080 symbol=CBaseCombatCharacter_ContextAction_SetBusy_140B56080 status=cleaned name=CBaseCombatCharacter::ContextAction_SetBusy subsys=particles
extern "C" DECOMP_NOINLINE void CBaseCombatCharacter_ContextAction_SetBusy_140B56080(u8* self)
{
    const s32 current = *reinterpret_cast<s32*>(self + 0x17fc);
    if (current != 0)
        return Warning_1408DDB70("ContextAction_SetBusy: Already in the middle of a context action: %s\n", g_ContextActionNames_14131AF90[current]);

    if (auto* vm = g_pVM_14D4EA680)
    {
        _ReadWriteBarrier();
        auto* handle = *reinterpret_cast<SQHandle**>(self + 0x610);
        if (handle)
        {
            alignas(16) u8 tmp[16];
            __m128i value;
            std::memcpy(&value, handle->value, sizeof(value));
            ++handle->refs;
            std::memcpy(&tmp, &value, sizeof(value));
            PushContextAction_14105A1A0(vm, tmp, 6);
            --handle->refs;
        }
    }

    if (*reinterpret_cast<const s32*>(self + 0x17fc) != 1)
    {
        NetworkScript::MarkNetworkChange(self + 0x58);
        *reinterpret_cast<s32*>(self + 0x17fc) = 1;
    }
}
