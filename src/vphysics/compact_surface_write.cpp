#include "tier0/platform.h"
#include <string.h>

namespace
{
struct CompactSurfaceData
{
    u8 pad00[0x1c];
    u32 byte_size;
};

struct CPhysCollideCompactSurface
{
    void (**vtable)();
    CompactSurfaceData* pSurface;
    u8 pad10[0x28];
    float massCenter[3];
};

struct VPhyHeader
{
    u32 magic;
    u32 version;
    u32 modelType;
    float center[3];
    u32 zero;
};
}

// @decomp va=0x14058b420 symbol=CompactSurface_Write status=cleaned name=CPhysCollideCompactSurface::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE s32 CompactSurface_Write(CPhysCollideCompactSurface* self, u8* pOut)
{
    VPhyHeader hdr;
    hdr.magic = 0x59485056u;
    hdr.version = 0x100u;
    memset(&hdr.zero, 0, sizeof(hdr.zero));

    CompactSurfaceData* pSurf = self->pSurface;
    hdr.modelType = pSurf->byte_size >> 8;
    hdr.center[0] = self->massCenter[0];
    hdr.center[1] = self->massCenter[1];
    hdr.center[2] = self->massCenter[2];

    *reinterpret_cast<VPhyHeader*>(pOut) = hdr;

    typedef s32 (*GetSizeFn)(CPhysCollideCompactSurface*);
    u32 rawSize = self->pSurface->byte_size;
    s32 ret = reinterpret_cast<GetSizeFn>(self->vtable[0x18 / 8])(self);
    memcpy(pOut + sizeof(VPhyHeader), self->pSurface, rawSize >> 8);
    return ret;
}
