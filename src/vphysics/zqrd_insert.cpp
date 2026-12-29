// Physics: inserts a keyed pointer entry into a CRC-hashed table.
#include "tier0/platform.h"

namespace
{
extern "C" const u32 g_CrcTable_141315020[256];
extern "C" void InsertHashed_14058A9E0(void*, u64, void*, int);
}

// @decomp va=0x14058a8d0 symbol=InsertKey_14058A8D0 status=cleaned name=InsertKey subsys=physics
extern "C" DECOMP_NOINLINE void InsertKey_14058A8D0(void* table, u64 key, void* value)
{
    auto* bytes = reinterpret_cast<const byte*>(&key);
    u32 crc = 0xffffffffu;
    for (size_t i = 0; i < sizeof(key); ++i)
        crc = g_CrcTable_141315020[(size_t(bytes[i]) ^ crc) & 255] ^ (crc >> 8);

    InsertHashed_14058A9E0(table, key, value, crc | 0x80000000u);
}
