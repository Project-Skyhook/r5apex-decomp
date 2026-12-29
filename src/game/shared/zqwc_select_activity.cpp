// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Validates weapon state/timing guards and transitions to the requested primary or alternate activity.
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

template<class T>
static FORCEINLINE void SetValue(byte* self, size_t offset, T value, byte*& globals)
{
    if (Field<T>(self, offset) != value)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, 0x200);
            globals = g_WeaponGlobals_14D4EC368;
        }
        _ReadWriteBarrier();
        Field<T>(self, offset) = value;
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
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void Prepare_14101C2A0(byte*);
extern "C" void OnStage_14100EF90(byte*);
extern "C" void Stop_14100B790(byte*);
extern "C" void Cancel_141006870(byte*, bool);
extern "C" void Notify_141001750(byte*);
extern "C" void Clear_14101C950(byte*);

// @decomp va=0x141008170 symbol=SelectActivity_141008170 status=cleaned name=SelectActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SelectActivity_141008170(byte* self, bool alternate)
{
    if (!Resolve(Field<unsigned>(self, 0x11f0)))
        return false;
    int state = Field<int>(self, 0x1234);
    if (state == 11)
        return false;
    byte* globals;
    if (state == 2 ||
        ((globals = g_WeaponGlobals_14D4EC368), state == 4 && Field<float>(self, 0x1d9c) > Field<float>(self, 0x11f8) - Field<float>(globals, 0x28)) || self[0x29c0])
        return true;
    struct Guard
    {
        byte& flag;
        Guard(byte& b) : flag(b) { flag = 1; }
        ~Guard() { flag = 0; }
    } guard(self[0x29c0]);

    using Change = void (*)(void*, byte*);
    if (self[0x129a] != alternate)
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + 0x129a);
        globals = g_WeaponGlobals_14D4EC368;
        self[0x129a] = alternate;
    }
    SetValue<byte>(self, 0x1240, 0, globals);
    self[0x29e4] = 0;
    SetValue(self, 0x123c, 0, globals);
    if (Field<float>(self, 0x154c) == -1.f && (!self[0x1cce] || Field<float>(self, 0x1544) != 1.f))
        SetValue(self, 0x154c, Field<float>(self, 0x1dd4) + Field<float>(globals, 0x28), globals);

    Prepare_14101C2A0(self);
    OnStage_14100EF90(self);
    Stop_14100B790(self);
    Cancel_141006870(self, true);
    if (self[0x123a])
    {
        Changed(self);
        self[0x123a] = 0;
    }
    Field<void*>(self, 0x38) = nullptr;
    float duration = 0.f;
    if (Field<int>(self, 0x1234) != 12 || !(self[0x1254] & 2))
    {
        byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
        using CanAct = bool (*)(byte*);
        if ((owner && Field<CanAct*>(owner, 0)[0x2e8 / 8](owner) && owner[0x6d24] &&
             TryActivity_14101B220(self, 0x1c6)) || TryActivity_14101B220(self, 0x1c5))
            duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    }
    globals = g_WeaponGlobals_14D4EC368;
    float time = duration + Field<float>(globals, 0x28);
    SetValue(self, 0x11f8, time, globals);
    SetValue(self, 0x1230, time, globals);
    SetState_141007750(self, 2);
    Notify_141001750(self);
    if (Field<int>(self, 0x1244) != -1)
        Clear_14101C950(self);
    if (self[0x1298])
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + 0x1298);
        self[0x1298] = 0;
    }

    return true;
}


