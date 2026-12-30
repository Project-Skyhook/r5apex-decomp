#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntityInfo
{
    void* m_pEntity;
    s32   m_nSerial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntityInfo) == 0x30, "EntityInfo size");

extern "C" EntityInfo g_EntList_14241F1A8[];

struct EntityHandle
{
    u32 v;
    __forceinline void* Get() const
    {
        if (v == 0xFFFFFFFFu)
            return nullptr;
        EntityInfo* info = &g_EntList_14241F1A8[static_cast<u16>(v)];
        if (info->m_nSerial == static_cast<s32>(v >> 16))
            return info->m_pEntity;
        return nullptr;
    }
};

struct Target
{
    u8 pad00[0xB68];
    EntityHandle m_hOwner;
};

struct AIController
{
    u8 pad00[0x5DF4];
    u32 m_nTaskId;
    u8 pad5df8[0x07];
    u8 m_bFlag;
    u8 pad5e00[0x88];
    Target* m_pTarget;
};

extern "C" void ClearTarget_140EFD7E0(Target* target);
}

// @decomp va=0x140ec8b00 symbol=AI_ClearOwnedTarget_140EC8B00 status=cleaned name=sub_140ec8b00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ClearOwnedTarget_140EC8B00(AIController* self)
{
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(self));
    self = reinterpret_cast<AIController*>(_mm_cvtsi128_si64(address));
    Target* t = self->m_pTarget;
    if (t)
    {
        if (t->m_hOwner.Get() == self)
            ClearTarget_140EFD7E0(t);
        self->m_pTarget = nullptr;
    }
}
