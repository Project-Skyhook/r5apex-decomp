// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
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

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* Lookup(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* ValidSlot(unsigned handle)
{
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* Defense(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* DefenseSlot(unsigned handle)
{
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void Equip_140EC0C20(byte*, byte*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" byte g_Random_14241D000[];
extern "C" byte* Factory_140E36520();
extern "C" short g_EntityIndex_141725748;
extern "C" void Spawn_140D37B30(int, byte*);
extern "C" void Init_140F9E860(byte*);
extern "C" void Reset_140F9EAD0(byte*);

// @decomp va=0x141030ca0 symbol=AIWeapon_141030CA0 status=cleaned name=AIWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AIWeapon_141030CA0(byte* self, byte* weapon)
{
    Equip_140EC0C20(self, weapon);
    byte* data = Field<byte*>(weapon, 0x15a8);
    switch (Field<int>(data, 0x264))
    {
    case 7:
        if (Lookup(Field<unsigned>(self, 0x6ab8)))
            Warning_1408DDB70("AI has more than 1 tactical ability: %s, %s",
                ValidSlot(Field<unsigned>(self, 0x6ab8)) + 0x15b0, weapon + 0x15b0);
        else
            Field<unsigned>(self, 0x6ab8) = Field<unsigned>(weapon, 8);
        break;
    case 6:
        if (Defense(Field<unsigned>(self, 0x6ab4)))
            Warning_1408DDB70("AI has more than 1 defense weapon: %s, %s",
                DefenseSlot(Field<unsigned>(self, 0x6ab4)) + 0x15b0, weapon + 0x15b0);
        else
        {
            Field<int>(self, 0x6ab0) = Field<int>(data, 0x32c);
            Field<unsigned>(self, 0x6ab4) = Field<unsigned>(weapon, 8);
            Field<float>(self, 0x6a9c) = Field<float(**)(byte*, float, float)>(g_Random_14241D000, 0)[2](
                g_Random_14241D000, Field<float>(weapon, 0x22c0), Field<float>(weapon, 0x22c4));
        }
        break;
    case 5:
        if (Lookup(Field<unsigned>(self, 0x6abc)))
            Warning_1408DDB70("AI has more than 1 titancore weapon: %s, %s",
                ValidSlot(Field<unsigned>(self, 0x6abc)) + 0x15b0, weapon + 0x15b0);
        else
            Field<unsigned>(self, 0x6abc) = Field<unsigned>(weapon, 8);
        break;
    case 4:
        if (Field<int>(data, 0x330) == 6)
        {
            byte* factory = Factory_140E36520();
            byte* record = Field<byte*(**)(byte*, const char*)>(factory, 0)[1](factory, "grapple_hook");
            g_EntityIndex_141725748 = -1;
            byte* hook;
            if (!record)
                hook = nullptr;
            else
            {
                hook = Field<byte*>(record, 8);
                Spawn_140D37B30(-1, hook);
            }
            Field<void(**)(byte*, byte*)>(hook, 0)[0x98/8](hook, self);
            Init_140F9E860(hook);
            Reset_140F9EAD0(hook);
            if (Lookup(Field<unsigned>(self, 0x6ae0)))
                Warning_1408DDB70("AI has more than 1 grapple weapon");
            _ReadWriteBarrier();
            if (Resolve(Field<unsigned>((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), 0x6ae0)) != hook)
            {
                Changed(self);
                Field<unsigned>(self, 0x6ae0) = Field<unsigned>(hook, 8);
            }
        }
        break;
    }
}


