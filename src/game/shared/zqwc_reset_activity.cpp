// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Resets a weapon activity state and selects an idle or alternate sequence when eligible.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>


template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);
extern "C" bool TryActivity_14101B220(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" int FindSequence_140CC53A0(byte*, int);
extern "C" bool Alternate_140BF6880(byte*);
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);

template <typename T>
static FORCEINLINE void Clear(byte* self, int offset)
{
    T& value = Field<T>(self, offset);
    if (value)
    {
        using Change = void (*)(void*, void*);
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, &value);
        value = 0;
    }
}

// @decomp va=0x1410078b0 symbol=ResetActivity_1410078B0 status=cleaned name=ResetActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetActivity_1410078B0(byte* self)
{
    byte* owner;
    using CanAct = bool (*)(byte*);
    if (!self[0x1dbc] && (owner = Resolve(Field<unsigned>(self, 0x11f0))) &&
        Field<CanAct*>(owner, 0)[0x2e8 / 8](owner) && owner[0x6d24] &&
        (!self[0x1967] || Field<int>(self, 0x1234) != 9) && FindSequence_140CC53A0(self, 0x1de) != -1)
    {
        SetState_141007750(self, 8);
        bool changed = Alternate_140BF6880(owner) ? Field<int>(self, 0x121c) != 0x250 : Field<int>(self, 0x121c) != 0x1de;
        if (changed)
        {
            TryActivity_14101B220(self, 0x1de);
            SetTime(self, 0x1230, Field<float>(g_WeaponGlobals_14D4EC368, 0x28));
        }
        return;
    }
    if (Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x1230))
    {
        int state = Field<int>(self, 0x1234);
        if (state)
        {
            if (state == 13)
            {
                Clear<byte>(self, 0x1296);
                Clear<int>(self, 0x12f0);
            }
            SetState_141007750(self, 0);
        }
        if (self[0x159c] || Field<int>(self, 0x121c) == 0x22d)
        {
            int index = Field<int>(self, 0x2454);
            int base = unsigned(index) - 1 <= 2 && self[0x2952 + index] ? index + 0x1d4 : 0x1d4;
            int activity = SelectActivity_14101ABA0(self, base);
            if (activity == 0x1d4 || !TrySequence_140FF8F00(self, activity))
                TrySequence_140FF8F00(self, 0x1d4);
        }
    }
}
