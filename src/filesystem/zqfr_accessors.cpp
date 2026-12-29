// Filesystem/material: accessors for parameter vectors, buffer sizes, and callbacks.
// @decomp-flags /d2SSAOptimizer- /fp:precise
#include "tier0/platform.h"

// @decomp va=0x1403b96e0 symbol=GetFileParameterVectors status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void GetFileParameterVectors(const unsigned* self, unsigned* a, unsigned* b, unsigned* __restrict c, unsigned* flags)
{
    a[0] = self[52];
    a[1] = self[53];
    a[2] = self[54];
    b[0] = self[55];
    b[1] = self[56];
    b[2] = self[57];
    c[0] = self[58];
    c[1] = self[59];
    unsigned last = self[60];
    unsigned options = self[61];
    c[2] = last;
    *flags = options;
}

// @decomp va=0x1403bd370 symbol=GetFileBufferSizes status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void GetFileBufferSizes(void*, unsigned* total, unsigned* stride, const u8* info)
{
    const auto& size = *reinterpret_cast<const unsigned*>(info + 0x24);
    if (!*reinterpret_cast<const unsigned*>(info + 0x20))
    {
        *stride = *total = static_cast<unsigned>(float(size) + float(size));
        return;
    }
    unsigned bytes = size;
    unsigned channels = (info[0x2e] != 0) + 3;
    *stride = bytes;
    *total = *stride * channels;
}

// @decomp va=0x1403bdd80 symbol=InvokeFileCallbacks status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InvokeFileCallbacks(u8* self)
{
    struct Callback
    {
        void (*invoke)(void*);
        void* user;
    };
    int count = *reinterpret_cast<int*>(self + 0x978);
    for (int i = 0; i < count; ++i)
    {
        auto& cb = (*reinterpret_cast<Callback**>(self + 0x960))[i];
        cb.invoke(cb.user);
    }
}
