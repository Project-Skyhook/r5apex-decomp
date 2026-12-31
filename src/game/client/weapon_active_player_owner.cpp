// @decomp-flags /fp:precise
#include "game/client/entity_root_parent.h"

namespace
{
struct Weapon
{
    byte pad[0x1300];
    u32 owner;
};

struct PlayerOwner
{
    struct Methods
    {
        void* pad[0x4b8 / 8];
        bool (*IsPlayer)(PlayerOwner*);
    }* methods;
};

template<int TimerOffset>
static FORCEINLINE bool HasActivePlayerOwner(const Weapon* self)
{
    if (*reinterpret_cast<const float*>(reinterpret_cast<const byte*>(self) + TimerOffset) > 0.0f)
    {
        const u32 handle = self->owner;
        if (handle != ~0u)
        {
            const u32 slotIndex = static_cast<u16>(handle);
            const EntSlot& slot = g_entList_141f33f58[slotIndex];
            const u32 serial = slot.serial;
            const u32 expected = handle >> 16;
            if (serial == expected)
            {
                auto* owner = reinterpret_cast<PlayerOwner*>(slot.ent);
                if (owner)
                {
                    if (serial != u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(expected))))
                        owner = nullptr;
                    if (owner->methods->IsPlayer(owner))
                        return true;
                }
            }
        }
    }
    return false;
}
}

// @decomp va=0x140a55b60 symbol=HasActivePlayerOwner_140A55B60 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool HasActivePlayerOwner_140A55B60(const Weapon* self)
{
    return HasActivePlayerOwner<0x2030>(self);
}

// @decomp va=0x140a59370 symbol=HasActivePlayerOwner_140A59370 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool HasActivePlayerOwner_140A59370(const Weapon* self)
{
    return HasActivePlayerOwner<0x1890>(self);
}
