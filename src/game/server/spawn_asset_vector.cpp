// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
#include <string.h>

namespace SpawnAssets
{
struct SpawnPoint;
struct Methods
{
    void* reserved[0x8b8 / 8];
    u64 (*GetAsset)(SpawnPoint*);
};
struct SpawnPoint { Methods* methods; };

struct Asset { void* info; u8* data; };
struct Slot { u64 key, reserved; Asset* asset; u64 pad; };
struct Registry { u8 pad[0x1000]; Slot entries[0x40000]; };
extern Registry g_Registry_16723FB30;
extern u32 section_142387CAC;
extern u32 vector_142388368;

static FORCEINLINE Asset* Lookup(u64 key)
{
    u32 index = u32(key) & 0x3ffff;
    while (g_Registry_16723FB30.entries[index].key != key)
    {
        if (!g_Registry_16723FB30.entries[index].key)
            return nullptr;
        index = (index + 1) & 0x3ffff;
    }
    return g_Registry_16723FB30.entries[index].asset;
}
}
using namespace SpawnAssets;

// @decomp va=0x140e162e0 size=150 symbol=ReadSpawnVector_140E162E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* ReadSpawnVector_140E162E0(SpawnPoint* self, Vector* result)
{
    Asset* asset = Lookup(self->methods->GetAsset(self));
    u8* data = asset->data + vector_142388368;

    u8* value = data + section_142387CAC;
    auto xy = _mm_load_sd(reinterpret_cast<const double*>(value));
    u32 z;
    memcpy(&z, value + 8, 4);
    _ReadBarrier();
    _mm_store_sd(reinterpret_cast<double*>(result), xy);
    memcpy(&result->z, &z, 4);
    return result;
}
