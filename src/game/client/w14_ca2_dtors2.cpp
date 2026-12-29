// Additional client entity scalar deleting destructor (0x140680000..0x140780000).
#include "tier0/platform.h"

namespace ClientEntityDtorsB
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void BaseEntityDtor_140616890(void* self);
extern "C" void FreeSized_1401B3280(void* p, size_t sz);
extern "C" void UnregisterFlag_140B34440(void* mgr, void* flagsPtr);

extern "C" void* g_vtbl_6d70b0_0[];
extern "C" void* g_vtbl_6d70b0_1[];
extern "C" void* g_vtbl_6d70b0_2[];
extern "C" void* g_vtbl_6d70b0_3[];
extern "C" void* g_vtbl_6d70b0_4[];

struct MgrRoot
{
    u8 pad0[8];
    struct Inner
    {
        u8 pad0[0x60];
        u8* sub;
    }* inner;
};
extern "C" MgrRoot* g_pMgrRoot_6d70b0;

struct Ent6D70B0
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0xab8];
    u32    m_flags;
    u8     padAEC[0x14];
};
static_assert(sizeof(Ent6D70B0) == 0xb00, "Ent6D70B0");

static FORCEINLINE void* FinishScalarDelete(void* self, u32 flags, size_t sz)
{
    BaseEntityDtor_140616890(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetMemAlloc()->Free(self);
        else
            FreeSized_1401B3280(self, sz);
    }
    return self;
}

} // namespace ClientEntityDtorsB
using namespace ClientEntityDtorsB;

extern "C" {

// @decomp va=0x1406d70b0 symbol=Ent6D70B0_ScalarDeletingDtor_1406D70B0 status=cleaned name=ClientEnt_6D70B0::ScalarDeletingDtor subsys=client_entities
DECOMP_NOINLINE void* Ent6D70B0_ScalarDeletingDtor_1406D70B0(Ent6D70B0* self, u32 flags)
{
    void* flagsPtr = &self->m_flags;
    self->v0 = g_vtbl_6d70b0_0;
    self->v1 = g_vtbl_6d70b0_1;
    self->v2 = g_vtbl_6d70b0_2;
    self->v3 = g_vtbl_6d70b0_3;
    self->v4 = g_vtbl_6d70b0_4;
    if (*static_cast<u32*>(flagsPtr) & 0x8000000)
        UnregisterFlag_140B34440(g_pMgrRoot_6d70b0->inner->sub + 0x4050, flagsPtr);
    return FinishScalarDelete(self, flags, sizeof(Ent6D70B0));
}

} // extern "C"
