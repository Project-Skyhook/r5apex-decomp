// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct State
{
    virtual void Changed(float*) = 0;
};
extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" bool IsDisabled_1410189A0(byte*);
extern "C" bool UsesWeaponTransition_14101C430(byte*);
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
    if (UsesWeaponTransition_14101C430(self) && Field<float>(self, 0x12b8) != 0.0f)
    {
        Assign(self, 0x12c4, WeaponTransitionFraction_14101C4A0(self));
        float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
        if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
            time = Field<float>(self, 0x1200);
        Assign(self, 0x12c0, time);
        Assign(self, 0x12b8, 0.0f);
    }
    if (IsDisabled_1410189A0(self) && Field<float>(self, 0x1264) > 0.0f)
    {
        // Keep the notified field address separate from the state interface.
        byte* owner = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(self))));
        Field<State>(self, 0x1258).Changed(&Field<float>(owner, 0x1264));
        Field<float>(self, 0x1264) = 0.0f;
    }
}
