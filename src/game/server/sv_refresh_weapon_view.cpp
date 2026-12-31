// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <float.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}
namespace
{
struct State
{
    virtual void Changed(void*) = 0;
};
}

namespace
{
using IsPlayer = bool(*)(byte*);
}
extern "C" int SlotForWeapon_140B545F0(byte*, byte*);
extern "C" void SetViewModel_140B69CC0(byte*, const char*, byte*);
extern "C" void ResetViewModel_140B6A2D0(byte*);
extern "C" bool CheckView_140B55030(byte*, int);
extern "C" void UpdateView_141013A90(byte*, int);

static FORCEINLINE bool ViewFlag(byte* self)
{
    byte* data = Field<byte*>(self, 0x15a8);
    switch (Field<int>(self, 0x12ec))
    {
    case 0: return reinterpret_cast<bool*>(data)[0x6f4];
    case 1: return reinterpret_cast<bool*>(data)[0x6f5];
    case 2: return reinterpret_cast<bool*>(data)[0x6f6];
    case 3: return reinterpret_cast<bool*>(data)[0x6f7];
    default: return true;
    }
}

// @decomp va=0x140ffcad0 symbol=RefreshWeaponView_140FFCAD0 status=cleaned name=sub_140FFCAD0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RefreshWeaponView_140FFCAD0(byte* self)
{
    byte* player = Resolve(Field<u32>(self, 0x11f0));
    if (!player || !Field<IsPlayer*>(player, 0)[0x2e8/8](player))
        return;
    int slot = SlotForWeapon_140B545F0(player + 0x1688, self);
    if (unsigned(slot) >= 3)
        return;
    byte* view = Resolve(reinterpret_cast<u32*>(player + 0x6390)[slot]);
    _ReadWriteBarrier();
    if (!view)
        return;
    int index = Field<int>(self, 0x1324);
    byte* data = Field<byte*>(self, 0x15a8);
    byte* model;
    if (index < 0 || !*(model = data + 0x570a4 + size_t(index) * 256))
        model = data + 0x6f8 + Field<u16>(self, 0x2774);
    SetViewModel_140B69CC0(view, reinterpret_cast<const char*>(model), self);
    ResetViewModel_140B6A2D0(view);
    if (Field<int>(self, 0x1244) == -1 && CheckView_140B55030(player, Field<int>(self, 0x2930)))
        UpdateView_141013A90(self, 0);
    bool value = ViewFlag(self) == false;
    if (self[0x129d] != value)
    {
        Field<State>(self, 0x1258).Changed(PointerOps::ThroughSimd(self) + 0x129d);
        self[0x129d] = value;
    }
}
