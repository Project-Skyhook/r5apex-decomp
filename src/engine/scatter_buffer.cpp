#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ScatterBuf
{
    u32 count;          // +0x00
    u32 pad04;
    u8* dest;           // +0x08
    const void* src[32]; // +0x10
    u32 sizes[32];      // +0x110
};
}

extern "C" void* Copy_14119E100(void*, const void*, size_t);

// @decomp va=0x14022caa0 symbol=ScatterBuf_Copy status=cleaned name=ScatterBuf_Copy subsys=engine_core
extern "C" DECOMP_NOINLINE void ScatterBuf_Copy(ScatterBuf* self)
{
    u64 bits;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &bits);
    self = reinterpret_cast<ScatterBuf*>(bits);

    u64 count = self->count;
    u8* dst = self->dest;
    for (u64 i = 0; i < count; ++i)
    {
        u32 sz = self->sizes[i];
        Copy_14119E100(dst, self->src[i], sz);
        dst += sz;
    }
}
