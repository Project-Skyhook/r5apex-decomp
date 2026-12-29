#include "tier0/platform.h"
#include <intrin.h>

namespace W8LeafD
{

// --- 0x140436180 ---
extern "C" u64 g_CrcTable_14130e9c0[];

// --- 0x140412c50 ---
extern "C" u64** g_RTTable_167200588;
extern "C" s16 g_RTIndexBias_141322f68;
extern "C" u64 g_RTPageAvail_167200568[];

// --- 0x14043cf10 ---
struct HashEntry20
{
    u64 key;                // +0x00
    u8 pad08[0x18];
};
static_assert(sizeof(HashEntry20) == 0x20, "HashEntry20 size");

extern "C" u32* g_HIdx_167d57b78;
extern "C" int* g_HBuckets_167d57b80;
extern "C" u32 g_HMask_167d57b98;
extern "C" HashEntry20 g_HEntries_167240b40[];
extern "C" HashEntry20 g_HEntriesBase_167240b30[];

// --- 0x1403f4960 ---
struct PoolAlloc
{
    void* vtbl0;            // +0x00
    void* vtbl8;            // +0x08
    u8* base10;             // +0x10
    u32 tag18;              // +0x18
    u32 kind1C;             // +0x1C
    u32 bins20;             // +0x20
    u32 used24;             // +0x24
    u8* data28;             // +0x28
    u8* end30;              // +0x30
    u64 q38;                // +0x38
    u64 q40;                // +0x40
    u64 q48;                // +0x48
    void* fn50;             // +0x50
};

extern "C" void Vtbl0_1402edec0();
extern "C" void Vtbl8_1402ede70();
extern "C" void Fn50_1401e3990();
extern "C" void* Clear_14119ffd0(void*, int, size_t);

} // namespace W8LeafD
using namespace W8LeafD;

// Slicing-by-8 CRC64 tail processing for the remaining 0..7 bytes (4, 2, 1 chunks).
// @decomp va=0x140436180 symbol=HashTail_140436180 status=cleaned name=Crc64HashTail subsys=rendering
extern "C" DECOMP_NOINLINE u64 HashTail_140436180(const u8* data, size_t len, u64 crc)
{
    u64* t = g_CrcTable_14130e9c0;
    if (len & 4)
    {
        u64 v = *reinterpret_cast<const u32*>(data);
        crc = t[0x700 + ((crc >> 24) & 0xFF)] ^
              t[0x600 + ((crc >> 16) & 0xFF)] ^
              t[0x500 + ((crc >> 8) & 0xFF)] ^
              t[0x400 + (crc & 0xFF)] ^
              (v << 32) ^
              (crc >> 32);
        data += 4;
    }
    if (len & 2)
    {
        u64 v = *reinterpret_cast<const u16*>(data);
        crc = t[0x700 + ((crc >> 8) & 0xFF)] ^
              t[0x600 + (crc & 0xFF)] ^
              (v << 48) ^
              (crc >> 16);
        data += 2;
    }
    if (len & 1)
    {
        u64 v = *data;
        crc = t[0x700 + (crc & 0xFF)] ^
              (v << 56) ^
              (crc >> 8);
    }
    return crc;
}

