#include <intrin.h>
#include "tier0/platform.h"

namespace
{
extern "C" const u32 g_HashTable_141314AA0[256];

struct EntityHandle
{
    u32 value;
};
}

// @decomp va=0x14089e240 symbol=HashEntityHandle_14089E240 status=cleaned name=HashEntityHandle subsys=client_entities
extern "C" DECOMP_NOINLINE u32 HashEntityHandle_14089E240(const EntityHandle& key)
{
    u64 value = key.value;
    u64 hash = g_HashTable_141314AA0[byte(value >> 8)];
    hash = g_HashTable_141314AA0[hash ^ (value >> 24)];
    hash = g_HashTable_141314AA0[(hash ^ (value >> 16)) & 0xff];
    hash = g_HashTable_141314AA0[(hash ^ (value >> 8)) & 0xff];
    const u64 low = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u8>(value)));
    return (static_cast<u32>(hash) << 8) | g_HashTable_141314AA0[low ^ hash];
}
