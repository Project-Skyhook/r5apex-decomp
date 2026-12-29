// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_Entries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14171F448;
extern "C" int g_StatusCount_14D4D96B4;
struct Status { const char* name; byte pad[32]; };
extern "C" Status g_StatusNames_1685ACBE0[];
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" int FindStatus_14089BE10(const char*);
extern "C" void ReadStatus_14089D7C0(byte*, int, float*, float*, bool);

static FORCEINLINE byte* Owner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool Active(byte* entity, int index)
{
    float start = 0.f, amount = 0.f;
    ReadStatus_14089D7C0(entity, index, &start, &amount, false);
    return amount > 0.f;
}

static FORCEINLINE int Find(const char* tracker)
{
    int total = g_StatusCount_14D4D96B4;
    int i = 0;
    if (total > 0)
    {
        const Status* it = g_StatusNames_1685ACBE0;
        for (; i < total; ++i, ++it)
            if (!Compare_1411C3A50(it->name, tracker))
                return i;
    }
    return -1;
}

static FORCEINLINE bool TeamActive(byte* self, byte* entity)
{
    byte* owner = Owner(Field<unsigned>(self, 0x1300));
    if (!owner)
        return false;
    int index;
    using Team = unsigned (*)(byte*);
    unsigned team = Field<Team*>(owner, 0)[0x2c0/8](owner);
    if (team == 2)
        index = Find("smart_ammo_tracker_imc");
    else if (team == 3)
        index = Find("smart_ammo_tracker_militia");
    else if (team <= 1)
        index = FindStatus_14089BE10("smart_ammo_tracker_neutral");
    else
        return false;
    if (index < 0)
        return false;
    if (Active(entity, index))
        return true;
    return false;
}

// @decomp va=0x1409f8560 symbol=AmmoTracker_1409F8560 status=cleaned name=AmmoTracker subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool AmmoTracker_1409F8560(byte* self, byte* entity)
{
    using Get = byte* (*)(byte*);
    if (byte* parent = Field<Get*>(entity, 0)[0x3b0/8](entity))
        entity = parent;
    int count = Field<int>(self, 0x1560);
    int i;
    for (i = 0; i < count; ++i)
        if (Resolve(reinterpret_cast<unsigned*>(self + 0x1564)[i]) == entity)
        {
            if ((reinterpret_cast<float*>(self + 0x15a4))[i] >= Field<float>(g_WeaponGlobals_14171F448, 0x10))
                return true;
            break;
        }
    if (Field<bool>(self, 0x2474))
    {
        int index = Find("smart_ammo_tracker_all");
        if (Active(entity, index) || TeamActive(self, entity))
            return true;
    }
    return false;
}

