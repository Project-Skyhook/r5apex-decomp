// @decomp-flags /fp:precise
// Small vphysics surface-props and IVP memory helpers
#include "tier0/platform.h"

namespace PhysSurfPropsImpl
{
    struct IMemAlloc
    {
        virtual void V00();
        virtual void* Alloc(u64 sz); // +0x08
    };
    extern IMemAlloc* g_pMemAlloc;
    extern IMemAlloc* CreateGlobalMemAlloc();
    extern void* MemSet(void* dst, int val, u64 n);

    struct SurfacePropEntry
    {
        u8 pad00[0x10];
        u16 nameIndex; // +0x10
        u16 pad12;
        u8 data[0x14]; // +0x14..+0x28
        u8 pad28[0x50];
    };
    static_assert(sizeof(SurfacePropEntry) == 0x78, "SurfacePropEntry");

    struct SurfaceData14
    {
        u32 w[5]; // 0x14 bytes
    };

    struct CPhysicsSurfaceProps
    {
        u8 pad00[0x70];
        SurfacePropEntry* entries; // +0x70
        u8 pad78[0x10];
        s32 count;                 // +0x88
        u8 pad8C[0x140];
        s32 defaultIdx;            // +0x1CC

        FORCEINLINE SurfacePropEntry* GetEntry(s32 idx)
        {
            if (idx > 0x7F)
            {
                if (idx != 0xF000)
                    idx = 0;
                else
                    idx = defaultIdx;
            }
            if (idx < 0 || idx > count - 1)
                return nullptr;
            return &entries[idx];
        }
    };

    extern const char* LookupStringSymbol(void* tbl, u16* sym);
}

using namespace PhysSurfPropsImpl;

// @decomp va=0x140589ce0 symbol=IVP_Calloc status=cleaned name=IVP_Calloc subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_Calloc(s32 count, s32 elemSize)
{
    s32 bytes = count * elemSize;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* p = g_pMemAlloc->Alloc(bytes);
    MemSet(p, 0, bytes);
    return p;
}

// @decomp va=0x140589d40 symbol=IVP_AllocAligned16 status=cleaned name=IVP_AllocAligned16 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_AllocAligned16(s32 size)
{
    s32 total = size + 0x20;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* raw = g_pMemAlloc->Alloc(static_cast<u32>(total));
    *static_cast<u32*>(raw) = 0x65981234u;
    u64 aligned = (reinterpret_cast<u64>(raw) + 0x1F) & ~0xFULL;
    *reinterpret_cast<void**>(aligned - 8) = raw;
    return reinterpret_cast<void*>(aligned);
}

// @decomp va=0x14058fea0 symbol=CPhysicsSurfaceProps_GetSurfaceData status=cleaned name=CPhysicsSurfaceProps::GetSurfaceData subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsSurfaceProps_GetSurfaceData(CPhysicsSurfaceProps* self, s32 idx, SurfaceData14* out)
{
    if (!out)
        return;
    SurfacePropEntry* e = self->GetEntry(idx);
    if (!e)
        return;
    *out = *reinterpret_cast<SurfaceData14*>(e->data);
}

// @decomp va=0x14058fef0 symbol=CPhysicsSurfaceProps_IsValidIndex status=cleaned name=CPhysicsSurfaceProps::IsValidIndex subsys=physics
extern "C" DECOMP_NOINLINE bool CPhysicsSurfaceProps_IsValidIndex(CPhysicsSurfaceProps* self, s32 idx)
{
    if (!self->GetEntry(idx))
        return false;
    return self->entries[idx].nameIndex != 0xFFFF;
}

// @decomp va=0x14058ff50 symbol=CPhysicsSurfaceProps_GetSurfaceDataPtr status=cleaned name=CPhysicsSurfaceProps::GetSurfaceDataPtr subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysicsSurfaceProps_GetSurfaceDataPtr(CPhysicsSurfaceProps* self, s32 idx)
{
    SurfacePropEntry* e = self->GetEntry(idx);
    if (!e)
    {
        if (0 <= self->count - 1)
            e = &self->entries[0];
        else
            e = nullptr;
    }
    return e->data;
}

// @decomp va=0x14058fdb0 symbol=CPhysicsSurfaceProps_GetSurfaceName status=cleaned name=CPhysicsSurfaceProps::GetSurfaceName subsys=physics
extern "C" DECOMP_NOINLINE const char* CPhysicsSurfaceProps_GetSurfaceName(CPhysicsSurfaceProps* self, s32 idx)
{
    SurfacePropEntry* e = self->GetEntry(idx);
    if (!e)
        return nullptr;
    u16 sym = e->nameIndex;
    return LookupStringSymbol(reinterpret_cast<u8*>(self) + 8, &sym);
}
