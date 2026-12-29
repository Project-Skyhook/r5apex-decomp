// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Ends an active weapon activity or grace window and refreshes weapon model visibility and slots.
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


struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static DECOMP_NOINLINE bool GraceWindow_140FEAB90(byte* self)
{
    float start = Field<float>(self, 0x153c);
    bool active = start > Field<float>(self, 0x1540) && start != 0.f;
    if (self[0x1ccc])
    {
        float duration = Field<float>(self, 0x1ca4);
        if ((Field<float>(g_WeaponGlobals_14D4EC368, 0x28) - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}
extern "C" void EndAction_14100F060(byte*, bool, bool);
extern "C" void FinishActivity_14100B7C0(byte*);
extern "C" void Update_141004970(byte*);
extern "C" void Prepare_14101C2A0(byte*);
extern "C" void Disable_140FB8610(byte*);
extern "C" bool CanHide_140FFD790(byte*);
extern "C" byte* g_Hide_1427D1958;
extern "C" void Clear_14101C950(byte*);
extern "C" void PrepareFlags_140B75090(byte*);
extern "C" void SetFlags_140B72A90(byte*, unsigned);
extern "C" void UpdateModel_140FFCC80(byte*);
extern "C" byte* g_Check_1427D40A8;
extern "C" bool HasSlot_140BFA270(byte*, int);
extern "C" void SetSlot_140BFBF50(byte*, int);
extern "C" void Notify_141001750(byte*);
extern "C" void Finish_140B4D550(byte*);

// @decomp va=0x141001550 symbol=EndActivity_141001550 status=cleaned name=EndActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EndActivity_141001550(byte* self)
{
    int state = Field<int>(self, 0x1234);
    if (unsigned(state) - 5 <= 1 || GraceWindow_140FEAB90(self) || self[0x1551])
    {
        EndAction_14100F060(self, false, false);
        state = Field<int>(self, 0x1234);
    }
    if (state == 7 && Field<float>(self, 0x1568) > Field<float>(g_WeaponGlobals_14D4EC368, 0x28))
        FinishActivity_14100B7C0(self);
    if (Field<int>(self, 0x155c) > 0 && Field<int>(self, 0x1560) >= 1)
        Update_141004970(self);
    Prepare_14101C2A0(self);
    if (self[0x1338])
        Disable_140FB8610(self);
    bool hide = CanHide_140FFD790(self) && Field<int>(g_Hide_1427D1958, 0x6c);
    if (self[0xda0] != hide)
    {
        Changed(self);
        self[0xda0] = hide;
    }
    self[0xda1] = hide;
    SetState_141007750(self, 0);
    if (Field<int>(self, 0x1244) != -1)
        Clear_14101C950(self);
    if (!Field<byte*>(self, 0x15a8)[0x26c])
    {
        if (!(_mm_cvtsi128_si32(_mm_cvtsi32_si128(Field<unsigned>(self, 0x350) >> 14)) & 1))
        {
            PrepareFlags_140B75090(self + 0x328);
            SetFlags_140B72A90(self + 0x328, Field<unsigned>(self, 0x350) | 0x4000);
        }
        self[0x31c] = 0;
    }
    UpdateModel_140FFCC80(self);
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    using CanAct = bool (*)(byte*);
    if (!owner || !Field<CanAct*>(owner, 0)[0x2e8 / 8](owner))
        owner = nullptr;
    owner = (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)owner));
    if (owner && unsigned(Field<int>(self, 0x2750)) - 1 > 4 &&
        (!Field<int>(g_Check_1427D40A8, 0x6c) || !HasSlot_140BFA270(owner, Field<int>(self, 0x2930))))
        SetSlot_140BFBF50(owner, Field<int>(self, 0x2930) + 1);
    Notify_141001750(self);
    Finish_140B4D550(self);
}


