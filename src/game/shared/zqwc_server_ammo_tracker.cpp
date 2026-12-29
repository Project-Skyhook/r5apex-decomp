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
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" int g_StatusCount_14D4EB698;
extern "C" const char* g_StatusNames_169514B30[];
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" int FindStatus_140C32920(const char*);
extern "C" void ReadStatus_140C34970(byte*, int, float*, float*, bool);

static FORCEINLINE byte* Owner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool Active(byte* entity, int index)
{
    float start = 0.f, amount = 0.f;
    ReadStatus_140C34970(entity, index, &start, &amount, false);
    return amount > 0.f;
}

static FORCEINLINE bool TeamActive(byte* self, byte* entity)
{
    byte* owner = Owner(Field<unsigned>(self, 0x11f0));
    if (!owner)
        return false;
    const char* tracker;
    unsigned team = Field<unsigned>(owner, 0x594);
    if (team == 2)
        tracker = "smart_ammo_tracker_imc";
    else if (team == 3)
        tracker = "smart_ammo_tracker_militia";
    else if (team <= 1)
        tracker = "smart_ammo_tracker_neutral";
    else
        return false;
    int index = FindStatus_140C32920(tracker);
    if (index < 0)
        return false;
    if (Active(entity, index))
        return true;
    return false;
}

// @decomp va=0x140fbb040 symbol=AmmoTracker_140FBB040 status=cleaned name=AmmoTracker subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool AmmoTracker_140FBB040(byte* self, byte* entity)
{
    using Get = byte* (*)(byte*);
    if (byte* parent = Field<Get*>(entity, 0)[0x480/8](entity))
        entity = parent;
    int count = Field<int>(self, 0x1450);
    int i;
    for (i = 0; i < count; ++i)
        if (Resolve(reinterpret_cast<unsigned*>(self + 0x1454)[i]) == entity)
        {
            if ((reinterpret_cast<float*>(self + 0x1494))[i] >= Field<float>(g_WeaponGlobals_14D4EC368, 0x10))
                return true;
            break;
        }
    if (Field<bool>(self, 0x23e4))
    {
        int total = g_StatusCount_14D4EB698;
        int index;
        if (total > 0)
        {
            const char** it = g_StatusNames_169514B30;
            for (index = 0; index < total; ++index, ++it)
            {
                const char* name = *it;
                if (!Compare_1411C3A50(name ? name : "", "smart_ammo_tracker_all"))
                    goto found;
            }
        }
        index = -1;
    found:
        if (Active(entity, index) || TeamActive(self, entity))
            return true;
    }
    return false;
}

