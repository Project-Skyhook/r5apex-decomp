// Server listen.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerSenses
{
struct Vector
{
    float x, y, z;
    FORCEINLINE float DistToSqr(const Vector& b) const
    {
        float dx = x - b.x, dy = y - b.y, dz = z - b.z;
        return dy * dy + dx * dx + dz * dz;
    }
};
struct NPC;
struct Methods
{
    void* pad[153];
    Vector* (*EarPosition)(NPC*, Vector*);
    void* gap[270];
    int (*GetSoundInterests)(NPC*);
};
struct NPC
{
    Methods* methods;
    u8 pad[0x5ac];
    int spawnFlags;
};
struct Entry { NPC* entity; u32 serial; u8 pad[0x24]; };
extern "C" Entry g_entities_14241F1A8[];
struct Sound
{
    u32 owner;
    u32 reserved;
    float volume, expire;
    int flags, type;
    Vector origin;
    s16 next;
    FORCEINLINE NPC* Owner() const
    {
        if (owner == 0xffffffff)
            return nullptr;
        Entry& entry = g_entities_14241F1A8[u16(owner)];
        return entry.serial == (owner >> 16) ? entry.entity : nullptr;
    }
};
struct SoundEnt { u8 pad[0xb14]; int active; Sound pool[256]; };
struct Globals { u8 pad[0x10]; float time; };
extern "C" SoundEnt* g_soundEnt_14D4ECC58;
extern "C" Globals* g_globals_14D4EC368;
extern "C" const Vector& GetSoundOrigin_140E067C0(Sound*);
extern "C" bool QueryHearSound_140E88270(NPC*, Sound*);
extern "C" void OnListened_140E88A20(NPC*);

struct Senses
{
    void* methods;
    NPC* outer;
    u8 pad[0x18];
    float sensitivity;
    int audible;
    int next[256];

    FORCEINLINE bool CanHearSound(Sound* sound)
    {
        if (sound->Owner() == outer)
            return false;
        float distance = sound->volume * sensitivity;
        Vector ear;
        Vector* position = outer->methods->EarPosition(outer, &ear);
        if (GetSoundOrigin_140E067C0(sound).DistToSqr(*position) <= distance * distance)
            return QueryHearSound_140E88270(outer, sound);
        return false;
    }
};
}
using namespace ServerSenses;

// @decomp va=0x140ca1290 symbol=Listen_140CA1290 status=cleaned name=Listen subsys=server_and_world
extern "C" DECOMP_NOINLINE void Listen_140CA1290(Senses* self)
{
    self->audible = -1;
    int mask = self->outer->methods->GetSoundInterests(self->outer);
    if (mask && !(self->outer->spawnFlags & 1))
    {
        int index = g_soundEnt_14D4ECC58 ? g_soundEnt_14D4ECC58->active : -1;
        while (index != -1)
        {
            Sound* sound;
            if (!g_soundEnt_14D4ECC58)
                sound = nullptr;
            else
                sound = &g_soundEnt_14D4ECC58->pool[index];
            if (sound && sound->expire > g_globals_14D4EC368->time && (sound->type & mask) && self->CanHearSound(sound))
            {
                self->next[index] = self->audible;
                self->audible = index;
            }
            index = sound->next;
        }
    }
    OnListened_140E88A20(self->outer);
}
