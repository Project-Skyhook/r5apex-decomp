// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// @decomp va=0x140470510 size=43 status=cleaned symbol=CEmptyConVar_vfunc_17
extern "C" DECOMP_NOINLINE void CEmptyConVar_vfunc_17(void* self, u32 valInput)
{
    unsigned valBits;
    _addcarry_u32(0, static_cast<unsigned>(valInput), 0, &valBits);
    u32 val = static_cast<u32>(valBits);
    u8 bytes[4];
    bytes[0] = static_cast<u8>(val);
    bytes[1] = static_cast<u8>(val >> 8);
    bytes[2] = static_cast<u8>(val >> 16);
    bytes[3] = static_cast<u8>(val >> 24);
    u32 out;
    std::memcpy(&out, bytes, sizeof(out));
    void** vtbl = *reinterpret_cast<void***>(self);
    using Fn = void (__fastcall*)(void*, u32);
    reinterpret_cast<Fn>(vtbl[0x80 / 8])(self, out);
}
