#include "tier0/platform.h"
#include <intrin.h>
namespace
{
#pragma pack(push, 1)
struct Entry
{
    unsigned short next;
    byte gap[6];
    unsigned short event;
    byte padding[54];
    unsigned short zone;
    byte tail[6];
};
struct Event
{
    u64 reserved, id;
    unsigned short type, next;
    byte pad[11];
    byte flags;
};
struct Audio
{
    byte reserved[0xf8];
    void* queue;
    byte pad[0xadc - 0x100];
    byte entries[0x29324 - 0xadc];
    unsigned short heads[9];
    byte gap[0x2a380 - 0x29336];
    Event events[1]; // Variable-length event pool.
};
#pragma pack(pop)
static_assert(sizeof(Entry) == 72 && sizeof(Event) == 32, "Audio pool strides");

extern "C" Audio g_Audio_1655B9600;
extern "C" void ClearEntry_1409522B0(unsigned short);
using Id = unsigned short;
struct Zone { byte pad[0xa50]; Id preset; };
struct Preset { byte data[0x10c]; };
extern "C" Zone** g_Zones_16447CB48;
extern "C" int g_NumZones_16447CB60;
extern "C" Preset g_Presets_1655F2ED4[];
extern "C" unsigned UpdateEntity_1409534A0(Id, float);
extern "C" void UpdateEvent_1409543D0(Entry*, Event*, unsigned, Preset*, Preset*);

static FORCEINLINE Preset* GetPreset(Id id)
{
    Zone* zone = id != 0xffff && g_NumZones_16447CB60 ? g_Zones_16447CB48[id] : nullptr;
    Id index = zone ? zone->preset : 0;
    return &g_Presets_1655F2ED4[index];
}

static FORCEINLINE Entry* Lookup(unsigned short index)
{
    if (!index)
        return nullptr;
    return reinterpret_cast<Entry*>(g_Audio_1655B9600.entries) + index;
}

static FORCEINLINE Entry* LookupSlot(Id index, u64 slot)
{
    if (!index)
        return nullptr;
    return reinterpret_cast<Entry*>(g_Audio_1655B9600.entries) + slot;
}

static FORCEINLINE Event* LookupEvent(unsigned short index)
{
    if (!index)
        return nullptr;
    return &g_Audio_1655B9600.events[index];
}
}


// @decomp va=0x1409b0930 symbol=UpdateEntitySounds_1409B0930 status=cleaned name=UpdateEntitySounds subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateEntitySounds_1409B0930(int group, const float** time)
{
    Id index = g_Audio_1655B9600.heads[group];
    while (index)
    {
        Id next = Lookup(index)->next;
        Entry* entry = Lookup(index);
        auto slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(index)) ? unsigned(index) : 0;
        if (!entry->event)
            ClearEntry_1409522B0(index);
        else
        {
            Id zone = entry->zone;
            unsigned changes = UpdateEntity_1409534A0(index, **time);
            if (changes)
            {
                Preset* before = nullptr;
                Preset* after = nullptr;
                if (changes & 0x80)
                {
                    before = GetPreset(zone);
                    after = GetPreset(entry->zone);
                }
                Id event = LookupSlot(index, slot)->event;
                while (event)
                {
                    Id following = LookupEvent(event)->next;
                    UpdateEvent_1409543D0(entry, LookupEvent(event), changes & ~0x80u, before, after);
                    event = following;
                }
            }
        }
        index = next;
    }
}
