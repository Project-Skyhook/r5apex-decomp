// Client entities: scalar deleting destructors for singleton client entities.
// @decomp-ltcg
#include "tier0/platform.h"

namespace EntityDtorCluster
{
struct IMemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct EntityBase
{
    void* m_pVtbl00; // +0x00
    u8 m_pad08[0x08];
    void* m_pVtbl10; // +0x10
    void* m_pVtbl18; // +0x18
    void* m_pVtbl20; // +0x20
    void* m_pVtbl28; // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* MemAlloc_Bootstrap_140462930();
extern "C" void MemAlloc_FreeSized_1401B3280(void* ptr, size_t size);

extern "C" void* g_pSingleton_14D414740;
extern "C" void* g_Vtbl00_1413E3980;
extern "C" void* g_Vtbl10_1413D27C0;
extern "C" void* g_Vtbl18_1413DD4D8;
extern "C" void* g_Vtbl20_1413D7950;
extern "C" void* g_Vtbl28_1413D84E0;
extern "C" void EntityBase_Dtor_140616890(EntityBase* self);

extern "C" void* g_pSingleton_16859E480;
extern "C" void* g_Vtbl00_1414554B8;
extern "C" void* g_Vtbl10_141452BE8;
extern "C" void* g_Vtbl18_141455C48;
extern "C" void* g_Vtbl20_14144D278;
extern "C" void* g_Vtbl28_141453668;
extern "C" void EntityBase_Dtor_140888D20(EntityBase* self);

static DECOMP_FORCEINLINE IMemAlloc* GetMemAlloc()
{
    IMemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Bootstrap_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    return alloc;
}

template<size_t Size>
static DECOMP_FORCEINLINE void* DeleteEntity(EntityBase* self, u32 flags)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            IMemAlloc* alloc = GetMemAlloc();
            alloc->vtbl->Free(alloc, self);
        }
        else
        {
            MemAlloc_FreeSized_1401B3280(self, Size);
        }
    }
    return self;
}
} // namespace EntityDtorCluster

using namespace EntityDtorCluster;

// @decomp va=0x14068d590 symbol=ClientEntity_ScalarDtor_14068D590 status=cleaned name=ClientEntity_ScalarDtor_14068D590 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEntity_ScalarDtor_14068D590(EntityBase* self, u32 flags)
{
    self->m_pVtbl00 = &g_Vtbl00_1413E3980;
    g_pSingleton_14D414740 = nullptr;
    self->m_pVtbl10 = &g_Vtbl10_1413D27C0;
    self->m_pVtbl18 = &g_Vtbl18_1413DD4D8;
    self->m_pVtbl20 = &g_Vtbl20_1413D7950;
    self->m_pVtbl28 = &g_Vtbl28_1413D84E0;
    EntityBase_Dtor_140616890(self);
    return DeleteEntity<0x3080>(self, flags);
}

// @decomp va=0x14088ac40 symbol=ClientEntity_ScalarDtor_14088AC40 status=cleaned name=ClientEntity_ScalarDtor_14088AC40 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEntity_ScalarDtor_14088AC40(EntityBase* self, u32 flags)
{
    self->m_pVtbl00 = &g_Vtbl00_1414554B8;
    g_pSingleton_16859E480 = nullptr;
    self->m_pVtbl10 = &g_Vtbl10_141452BE8;
    self->m_pVtbl18 = &g_Vtbl18_141455C48;
    self->m_pVtbl20 = &g_Vtbl20_14144D278;
    self->m_pVtbl28 = &g_Vtbl28_141453668;
    EntityBase_Dtor_140888D20(self);
    return DeleteEntity<0x0D80>(self, flags);
}
