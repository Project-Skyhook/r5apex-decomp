// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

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
