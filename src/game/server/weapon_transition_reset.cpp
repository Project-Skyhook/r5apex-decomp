// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"
#include <intrin.h>

namespace
{
struct State
{
    virtual void Changed(float*) = 0;
};
extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" bool HasPlayerOwner_1410189A0(const byte*);
extern "C" bool HasPlayerOwner_14101C430(const byte*);
extern "C" float WeaponTransitionFraction_14101C4A0(byte*);

template<typename T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Assign(byte* self, size_t offset, float value)
{
    float& previous = Field<float>(self, offset);
    if (previous != value)
    {
        Field<State>(self, 0x1258).Changed(&previous);
        previous = value;
    }
}

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE void SaveSpread(byte* self, byte* player, size_t offset)
{
    float limit;
    if (!Resolve(Field<u32>(player, 0x3c4)))
        limit = Field<float>(self, 0x1f90 + offset);
    else if (Field<int>(player, 0x65f0) == 2)
        limit = Field<float>(self, 0x1f88 + offset);
    else
        limit = Field<float>(self, 0x1f80 + offset);
    float fraction = limit == 0.0f ? 0.0f : Field<float>(self, 0x1270 + offset) / limit;
    Assign(self, 0x1268 + offset, fraction);
}
}

// @decomp va=0x14101c2a0 size=398 symbol=ResetWeaponTransition status=cleaned subsys=weapons_and_combat
extern "C" void ResetWeaponTransition(byte* self)
{
    if (Field<int>(self, 0x1564))
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
            _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + index + 32, 0x200);
        Field<int>(self, 0x1564) = 0;
    }
    if (HasPlayerOwner_14101C430(self) && Field<float>(self, 0x12b8) != 0.0f)
    {
        Assign(self, 0x12c4, WeaponTransitionFraction_14101C4A0(self));
        float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
        if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
            time = Field<float>(self, 0x1200);
        Assign(self, 0x12c0, time);
        Assign(self, 0x12b8, 0.0f);
    }
    if (HasPlayerOwner_1410189A0(self) && Field<float>(self, 0x1264) > 0.0f)
    {
        // Keep the notified field address separate from the state interface.
        byte* owner = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(self))));
        Field<State>(self, 0x1258).Changed(&Field<float>(owner, 0x1264));
        Field<float>(self, 0x1264) = 0.0f;
    }
}

// @decomp va=0x14101bf80 size=791 symbol=BeginWeaponTransition status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BeginWeaponTransition(byte* self)
{
    int& count = Field<int>(self, 0x1564);
    if (count < 255)
    {
        int next = count + 1;
        if (count != next)
        {
            short index = Field<short>(self, 0x58);
            if (index != -1)
                _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + index + 32, 0x200);
            count = next;
        }
    }
    if (count != 1)
        return;

    const int sequence = Field<int>(self, 0x2974);
    const int nextSequence = (sequence + 1) % 1000;
    byte* globals = g_WeaponGlobals_14D4EC368;
    _ReadBarrier();
    const bool hasMode = Field<int>(self, 0x1814) > 0;
    Field<int>(self, 0x2974) = nextSequence;
    float time = Field<float>(globals, 0x28);
    if ((hasMode || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);

    if (HasPlayerOwner_1410189A0(self))
    {
        Assign(self, 0x1264, time);
        byte* player = Resolve(Field<u32>(self, 0x11f0));
        using IsPlayer = bool (*)(byte*);
        if (player && (*reinterpret_cast<IsPlayer**>(player))[93](player))
        {
            SaveSpread(self, player, 0);
            _ReadBarrier();
            SaveSpread(self, player, 4);
        }
    }
    if (HasPlayerOwner_14101C430(self))
    {
        Assign(self, 0x12bc, WeaponTransitionFraction_14101C4A0(self));
        Assign(self, 0x12b8, time);
    }
}
