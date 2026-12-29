// Detour navmesh query filter and helper destructor.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

// Detour query filter and helper destructor


namespace DetourFilter_W14
{
struct dtPoly
{
    u8 pad00[0x1C];
    u16 flags;      // +0x1C
};

struct dtLink
{
    u8 pad00[0x0C];
    u8 area;        // +0x0C
};

struct dtQueryFilter
{
    f32 m_areaCost[32];   // +0x00
    u16 m_includeFlags;   // +0x80
    u16 m_excludeFlags;   // +0x82
    u32 m_areaFlags;      // +0x84
};

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* p) = 0;
};

struct OwnedBuf
{
    void* ptr;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B520;
extern "C" IMemAlloc* GetMemAlloc_140462930();

} // namespace DetourFilter_W14

using namespace DetourFilter_W14;

// @decomp va=0x140f45060 symbol=dtQueryFilter_passFilter_140F45060 status=cleaned name=sub_140f45060 subsys=particles
extern "C" DECOMP_NOINLINE bool dtQueryFilter_passFilter_140F45060(
    const dtQueryFilter* self, u32 ref, const void* tile, const dtPoly* poly, const dtLink* link)
{
    if ((poly->flags & self->m_includeFlags) == 0 || (poly->flags & self->m_excludeFlags) != 0)
        return false;

    u8 area = link->area;
    if (area != 0xFF && (self->m_areaFlags & (1u << (area & 0x1F))) == 0)
        return false;

    return true;
}

// @decomp va=0x140f452a0 symbol=OwnedBuf_Dtor_140F452A0 status=cleaned name=sub_140f452a0 subsys=particles
extern "C" DECOMP_NOINLINE OwnedBuf* OwnedBuf_Dtor_140F452A0(OwnedBuf* self)
{
    void* p = self->ptr;
    if (p)
    {
        IMemAlloc* alloc = g_pMemAlloc_14D40B520;
        if (!alloc)
        {
            alloc = GetMemAlloc_140462930();
            g_pMemAlloc_14D40B520 = alloc;
        }
        alloc->Free(p);
    }
    return self;
}
