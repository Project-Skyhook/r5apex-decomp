// Server set rolling sound.
// @decomp-flags /volatile:ms
#include "tier0/platform.h"
#include <intrin.h>

namespace RollingSound
{
struct Entry
{
    u64 hash;
    u32 next;
    u32 pad;
    float value;
    u32 reserved;
};
struct Table
{
    u8 reserved[0x410];
    Entry entries[(0x24a310 - 0x410) / sizeof(Entry)];

    u32 buckets[8192];
};
extern Table g_Table_165E58260;
struct Globals { byte pad[0x78]; byte* changes; };
extern Globals* globals_14D4EC368;
extern byte* soundTable_14D4ECC20;
extern void Error_1408DDB70(const char*, ...);

static FORCEINLINE u64 LookupSound(const char* name)
{
    u64 hash = 0xcbf29ce484222325ull;
    while (*name)
    {
        u8 c = *name;
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
        ++name;
    }

    const Table& table = g_Table_165E58260;
    const Entry* entry = &table.entries[table.buckets[hash & 0x1fff]];
    while (entry->hash != hash)
    {
        if (!entry->next)
            break;
        entry = &table.entries[entry->next];
    }
    return hash;
}

static FORCEINLINE int GetSoundIndex(const char* name)
{
    using Find = int (*)(byte*, u64);
    using Add = int (*)(byte*, bool, u64, void*);
    u64 sound = LookupSound(name);
    int index = (*reinterpret_cast<Find**>(soundTable_14D4ECC20))[12](soundTable_14D4ECC20, sound);
    if (index == 0xffff)
        index = (*reinterpret_cast<Add**>(soundTable_14D4ECC20))[11](soundTable_14D4ECC20, true, sound, nullptr);
    return index;
}
}
using namespace RollingSound;

// @decomp va=0x140dfe3d0 symbol=SetRollingSound_140DFE3D0 status=cleaned name=SetRollingSound subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRollingSound_140DFE3D0(byte* self, const char* name)
{
    if (!name || !*name)
        return Error_1408DDB70("Empty rolling sound name set for prop_physics.");
    if (self[0x1426] && *reinterpret_cast<int*>(self + 0x1428) > 0)
        return Error_1408DDB70("Cannot set a rolling sound on prop_physics while a rolling sound is being played.");

    int index = GetSoundIndex(name);
    index = index == 0xffff ? -1 : index;
    if (index < 0)
        return Error_1408DDB70("Tried to set rolling sound %s for the prop_physics, but the sound was not found in the network table.", name);

    short slot = *reinterpret_cast<short*>(self + 0x58);
    if (slot != -1)
        _InterlockedOr16(reinterpret_cast<short*>(globals_14D4EC368->changes + 64) + slot, 0x200);
    *reinterpret_cast<volatile int*>(self + 0x1428) = index;
    byte* physics = *reinterpret_cast<byte* volatile*>(self + 0x3b8);
    if (physics)
        physics[0x99] = 1;
    else
        Error_1408DDB70("Entity has no physics object.");
}
