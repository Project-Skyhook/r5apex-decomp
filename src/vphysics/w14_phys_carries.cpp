// @decomp-flags /fp:precise
// Physics compact collision wrapper and small buffer reset helpers

#include "tier0/platform.h"

namespace PhysCompactImpl
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    extern "C" void* PhysCompact_Create_14058b690(void* self, s32 mm);
    extern "C" const char g_vtbl_58b370[];

    struct CompactHolder
    {
        u8 pad00[0x10];
        void* pCompact; // +0x10
    };

    struct CompactWrapper
    {
        const char* vtbl; // +0x00
        void* pCompact;   // +0x08
    };

    struct SmallBuf
    {
        union
        {
            struct
            {
                u16 capacity;
                u16 count;
            };
            u32 capAndCount;
        };
        u32 pad04;
        void* pData;     // +0x08
        u8 inlineBuf[8]; // +0x10
    };
}

using namespace PhysCompactImpl;

// @decomp va=0x14058b370 symbol=CPhysCollideCompactSurface_CreateWrapper status=cleaned name=CPhysCollideCompactSurface::CreateWrapper subsys=physics
extern "C" DECOMP_NOINLINE CompactWrapper* CPhysCollideCompactSurface_CreateWrapper(CompactHolder* self, u16* outFlag, float radius)
{
    CompactWrapper* ret = nullptr;
    *outFlag = 0;
    self->pCompact = PhysCompact_Create_14058b690(self, static_cast<s32>(radius / 0.001f + 0.5f));
    CompactWrapper* p = static_cast<CompactWrapper*>(MemAlloc()->Alloc(0x10));
    if (p)
    {
        void* c = self->pCompact;
        p->vtbl = g_vtbl_58b370;
        p->pCompact = c;
        ret = p;
    }
    return ret;
}

// @decomp va=0x14054d8c0 symbol=SmallBuf_Reset status=cleaned name=SmallBuf::Reset subsys=physics
extern "C" DECOMP_NOINLINE void SmallBuf_Reset(SmallBuf* self)
{
    void* p = self->pData;
    if (p != self->inlineBuf)
    {
        if (p)
            MemAlloc()->Free(p);
        self->pData = nullptr;
        self->capAndCount = 0;
    }
    else
    {
        self->count = 0;
    }
}
