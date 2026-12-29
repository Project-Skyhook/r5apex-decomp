// Client entity scalar deleting destructors (0x140680000..0x140780000).
#include "tier0/platform.h"

namespace ClientEntityDtorsA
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

extern "C" void* g_vtbl_68f5e0_0[];
extern "C" void* g_vtbl_68f5e0_1[];
extern "C" void* g_vtbl_68f5e0_2[];
extern "C" void* g_vtbl_68f5e0_3[];
extern "C" void* g_vtbl_68f5e0_4[];
extern "C" void* g_head_68f5e0;
extern "C" u8 g_flagsA_68f5e0[];
extern "C" u8 g_flagsB_68f5e0[];

extern "C" void* g_vtbl_6d8f10_0[];
extern "C" void* g_vtbl_6d8f10_1[];
extern "C" void* g_vtbl_6d8f10_2[];
extern "C" void* g_vtbl_6d8f10_3[];
extern "C" void* g_vtbl_6d8f10_4[];

struct PtrVec
{
    void** m_pMemory;
    s64    m_nAllocationCount;
    s64    m_nGrowSize;
    s32    m_Size;
};
extern "C" PtrVec g_list_6d8f10;

extern "C" void BaseEntityDtor_140616890(void* self);
extern "C" void FreeSized_1401B3280(void* p, size_t sz);

struct Ent68F5E0
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0x9d0];
    Ent68F5E0* m_pNext;
    u8     padA08[0x84];
    s32    m_idxB;
    s32    m_idxA;
    s32    m_idxA2;
    s32    m_stateA;
    u8     padA9C[0x24];
};
static_assert(sizeof(Ent68F5E0) == 0xac0, "Ent68F5E0");

struct Ent6D8F10
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0xa90];
};
static_assert(sizeof(Ent6D8F10) == 0xac0, "Ent6D8F10");

static FORCEINLINE void UnlinkEnt68F5E0(Ent68F5E0* self)
{
    Ent68F5E0** ppCur = reinterpret_cast<Ent68F5E0**>(&g_head_68f5e0);
    while (*ppCur)
    {
        if (*ppCur == self)
        {
            *ppCur = (*ppCur)->m_pNext;
            return;
        }
        ppCur = &(*ppCur)->m_pNext;
    }
}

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

} // namespace ClientEntityDtorsA
using namespace ClientEntityDtorsA;

extern "C" {

// @decomp va=0x14068f5e0 symbol=Ent68F5E0_ScalarDeletingDtor_14068F5E0 status=cleaned name=ClientEnt_68F5E0::ScalarDeletingDtor subsys=client_entities
DECOMP_NOINLINE void* Ent68F5E0_ScalarDeletingDtor_14068F5E0(Ent68F5E0* self, u32 flags)
{
    self->v0 = g_vtbl_68f5e0_0;
    self->v1 = g_vtbl_68f5e0_1;
    self->v2 = g_vtbl_68f5e0_2;
    self->v3 = g_vtbl_68f5e0_3;
    self->v4 = g_vtbl_68f5e0_4;
    if (self->m_idxA != -1)
        g_flagsA_68f5e0[self->m_idxA] = 0;
    self->m_idxA = -1;
    self->m_idxA2 = -1;
    self->m_stateA = 0;
    if (self->m_idxB != -1)
    {
        g_flagsB_68f5e0[self->m_idxB] = 0;
        self->m_idxB = -1;
    }
    UnlinkEnt68F5E0(self);
    return FinishScalarDelete(self, flags, sizeof(Ent68F5E0));
}

// @decomp va=0x1406d8f10 symbol=Ent6D8F10_ScalarDeletingDtor_1406D8F10 status=cleaned name=ClientEnt_6D8F10::ScalarDeletingDtor subsys=client_entities
DECOMP_NOINLINE void* Ent6D8F10_ScalarDeletingDtor_1406D8F10(Ent6D8F10* self, u32 flags)
{
    self->v0 = g_vtbl_6d8f10_0;
    self->v1 = g_vtbl_6d8f10_1;
    self->v2 = g_vtbl_6d8f10_2;
    self->v3 = g_vtbl_6d8f10_3;
    self->v4 = g_vtbl_6d8f10_4;
    for (s32 i = 0; i < g_list_6d8f10.m_Size; ++i)
    {
        if (g_list_6d8f10.m_pMemory[i] == self)
        {
            if (i != -1 && g_list_6d8f10.m_Size > 0)
            {
                s32 last = g_list_6d8f10.m_Size - 1;
                if (i != last)
                    g_list_6d8f10.m_pMemory[i] = g_list_6d8f10.m_pMemory[last];
                --g_list_6d8f10.m_Size;
            }
            break;
        }
    }
    return FinishScalarDelete(self, flags, sizeof(Ent6D8F10));
}

} // extern "C"
