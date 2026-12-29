#include "tier0/platform.h"

namespace ClientEntityDtor5E0870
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

extern "C" void* g_vtbl_5e0870_0[];
extern "C" void* g_vtbl_5e0870_1[];
extern "C" void* g_vtbl_5e0870_2[];
extern "C" void* g_vtbl_5e0870_3[];
extern "C" void* g_vtbl_5e0870_4[];

struct PtrVec
{
    void** m_pMemory;
    s64    m_nAllocationCount;
    s64    m_nGrowSize;
    s32    m_Size;
};
extern "C" PtrVec g_list_5e0870;

extern "C" void BaseEntityDtor_140616890(void* self);
extern "C" void FreeSized_1401B3280(void* p, size_t sz);
struct Ent5E0870
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0xd50];
};
static_assert(sizeof(Ent5E0870) == 0xd80, "Ent5E0870");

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

} // namespace ClientEntityDtor5E0870
using namespace ClientEntityDtor5E0870;

extern "C" {

// @decomp va=0x1405e0870 symbol=Ent5E0870_ScalarDeletingDtor_1405E0870 status=cleaned name=sub_1405e0870 subsys=client_entities
DECOMP_NOINLINE void* Ent5E0870_ScalarDeletingDtor_1405E0870(Ent5E0870* self, u32 flags)
{
    self->v0 = g_vtbl_5e0870_0;
    self->v1 = g_vtbl_5e0870_1;
    self->v2 = g_vtbl_5e0870_2;
    self->v3 = g_vtbl_5e0870_3;
    self->v4 = g_vtbl_5e0870_4;
    for (s32 i = 0; i < g_list_5e0870.m_Size; ++i)
    {
        if (g_list_5e0870.m_pMemory[i] == self)
        {
            if (i != -1 && g_list_5e0870.m_Size > 0)
            {
                s32 last = g_list_5e0870.m_Size - 1;
                if (i != last)
                    g_list_5e0870.m_pMemory[i] = g_list_5e0870.m_pMemory[last];
                --g_list_5e0870.m_Size;
            }
            break;
        }
    }
    return FinishScalarDelete(self, flags, sizeof(Ent5E0870));
}
}
