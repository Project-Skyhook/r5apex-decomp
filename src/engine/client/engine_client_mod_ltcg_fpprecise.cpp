// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from sr12_client_lookup_33a950.cpp ---
namespace src_m0 {
// @decomp va=0x14033a950 symbol=ClientTableLookup_14033A950 status=cleaned name=ClientTableLookup subsys=network
extern "C" DECOMP_NOINLINE void* ClientTableLookup_14033A950(const u8* self, u32 row, u32 key)
{
    if (!self[0])
        return nullptr;
    if (key == 0xFFFFFFFFu)
        return nullptr;
    u32 stride = *reinterpret_cast<const u32*>(self + 0x08);
    s32 idx = static_cast<s32>(row * stride + key % stride);
    u8* entry = *reinterpret_cast<u8* const*>(self + 0x20) + static_cast<s64>(idx) * 0x24;
    return (*reinterpret_cast<const u32*>(entry) == key) ? entry : nullptr;
}
} // namespace src_m0

// --- Merged from sr12_client_reset_263730.cpp ---
namespace src_m1 {
extern "C" void* sub_14119FFD0(void* dst, s32 val, size_t len);

// @decomp va=0x140263730 symbol=Func_140263730 status=cleaned name=Func_140263730 subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_140263730(u8* self)
{
    self[0x88] = 0;
    self[0x89] = 0;
    *reinterpret_cast<u64*>(self + 0x8C) = 0;
    *reinterpret_cast<u64*>(self + 0x94) = 0;
    *reinterpret_cast<u64*>(self + 0xB0) = 0;
    *reinterpret_cast<u64*>(self + 0xB8) = 0;
    *reinterpret_cast<u32*>(self + 0xA0) = 0;
    *reinterpret_cast<u64*>(self + 0xC0) = 0;
    self[0x18C8] = 0;
    self[0x1C10] = 0;
    *reinterpret_cast<volatile s32*>(self + 0x9C) = -1;
    *reinterpret_cast<u32*>(self + 0xA4) = 0;
    sub_14119FFD0(self + 0x1908, 0, 0x300);
    sub_14119FFD0(self + 0xC8, 0, 0x1800);
}
} // namespace src_m1
