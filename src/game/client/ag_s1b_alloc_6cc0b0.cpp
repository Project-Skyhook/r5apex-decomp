// Allocates and initializes a 0xA80-byte entity object inside a scoped counter.
#include "tier0/platform.h"

namespace Alloc6CC0B0Impl
{
struct IMemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct ISubObjVtbl
{
    u8 m_pad00[0x10];
    void (*Release)(void* self);
};

struct ISubObj
{
    ISubObjVtbl* vtbl;
};

struct EntityObj
{
    u8 m_pad00[0x18];
    ISubObj* m_pSub; // +0x18
};

struct OwnerObj
{
    u8 m_pad00[0x10];
    void* m_pResult; // +0x10
};

extern "C" s32 g_nAllocScope_14D4138EC;
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* MemAlloc_Get_140462930();
extern "C" void* memset(void* dst, s32 val, size_t n);
extern "C" EntityObj* EntityObj_Ctor_14089ACE0(void* mem);
extern "C" void EntityObj_Bind_1407D57A0(EntityObj* obj, OwnerObj* owner);
extern "C" bool EntityObj_Init_1406CBE30(EntityObj* obj);
} // namespace Alloc6CC0B0Impl

using namespace Alloc6CC0B0Impl;

// @decomp va=0x1406cc0b0 symbol=Owner_CreateEntity_1406CC0B0 status=cleaned name=sub_1406cc0b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Owner_CreateEntity_1406CC0B0(OwnerObj* owner)
{
    ++g_nAllocScope_14D4138EC;
    IMemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Get_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }

    void* mem = alloc->vtbl->Alloc(alloc, 0xA80);
    memset(mem, 0, 0xA80);
    EntityObj* obj = mem ? EntityObj_Ctor_14089ACE0(mem) : nullptr;
    --g_nAllocScope_14D4138EC;

    if (obj)
    {
        EntityObj_Bind_1407D57A0(obj, owner);
        if (!EntityObj_Init_1406CBE30(obj))
        {
            ISubObj* sub = reinterpret_cast<ISubObj*>(&obj->m_pSub);
            sub->vtbl->Release(sub);
        }
    }

    return owner->m_pResult;
}
