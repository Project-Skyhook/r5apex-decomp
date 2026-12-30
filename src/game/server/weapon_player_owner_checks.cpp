// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

namespace
{
template<int Offset>
static FORCEINLINE bool HasPlayerOwner(const u8* self)
{
    using namespace ServerHandles;
    if (*reinterpret_cast<const float*>(self + Offset) > 0.0f)
    {
        u32 handle = *reinterpret_cast<const u32*>(self + 0x11f0);
        if (IsAssigned(handle))
        {
            Entry& slot = g_EntInfoList_14241F1A8[u16(handle)];
            u32 serial = slot.serial;
            u8* entity = slot.entity;
            if (serial == handle >> 16 && entity)
            {
                // The player check resolves the owner again using the same slot.
                u8* owner = entity;
                if (u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(serial))) != handle >> 16)
                    owner = nullptr;
                using IsPlayer = bool (*)(u8*);
                if ((*reinterpret_cast<IsPlayer**>(owner))[93](owner))
                    return true;
            }
        }
    }
    return false;
}
}

// @decomp va=0x1410189a0 size=108 symbol=HasPlayerOwner_1410189A0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool HasPlayerOwner_1410189A0(const u8* self)
{
    return HasPlayerOwner<0x1fa0>(self);
}

// @decomp va=0x14101c430 size=108 symbol=HasPlayerOwner_14101C430 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool HasPlayerOwner_14101C430(const u8* self)
{
    return HasPlayerOwner<0x1800>(self);
}
