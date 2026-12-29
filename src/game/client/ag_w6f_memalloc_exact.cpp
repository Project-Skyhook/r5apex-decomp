// Client entity IMemAlloc container purges, lazy subobject init, and dissolve creation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct IMemAlloc_ex
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct EntInfo_ex
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};
static_assert(sizeof(EntInfo_ex) == 0x20, "EntInfo size");

struct UtlMem_ex
{
    void* m_pMemory;
    s64   m_nAllocCount;
    s64   m_nGrowSize;

    void Purge(IMemAlloc_ex*& gAlloc, IMemAlloc_ex* (*createFn)())
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc_ex* pAlloc = gAlloc;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = createFn();
                    pMem = m_pMemory;
                    gAlloc = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

extern "C" {
    extern IMemAlloc_ex* g_pMemAlloc_ex;
    IMemAlloc_ex* CreateGlobalMemAlloc_ex();

    void sub_1406b7a60(void* self);
    void sub_1405cf4f0();
    void sub_1405cfb90(void* self);
    void sub_1406b3480(void* self);
    void* sub_1405b88d0(void* self);
    void sub_1405b8940(void* obj, void* owner);
    void sub_1405b89b0(void* obj, void* arg);
    void* sub_1405f0a60(void* self);
    void* sub_140626ba0(void* self);
    void sub_140489ff0(void* self);
    void sub_14083b410(void* self);
    void* sub_140631ae0(void* self);
    void sub_1406207f0(void* ent);
    void sub_14061ae90(void* ent, void* parent, s32 a, s32 b);
    void sub_14061e9a0(void* ent, void* model);
    void sub_140631cc0(void* sub, s32 flag);

    extern void* g_pShadowList_ex;
    extern EntInfo_ex g_EntList_ex[1];
    extern u8 g_vtbl_880cf0_ex;
}

static __forceinline IMemAlloc_ex* EnsureAlloc_ex()
{
    IMemAlloc_ex* p = g_pMemAlloc_ex;
    if (!p)
    {
        p = CreateGlobalMemAlloc_ex();
        g_pMemAlloc_ex = p;
    }
    return p;
}

struct Obj_6b3840_ex
{
    UtlMem_ex m_mem;
    u16 m_w18;
    u16 m_w1A;
    u16 m_w1C;
    u16 m_w1E;
    u16 m_w20;
    u16 m_w22;
    void* m_pElements;
};

struct ShadowTree_ex
{
    UtlMem_ex m_mem;
    u16 m_w18;
    u16 m_w1A;
    u16 m_w1C;
    u16 m_w1E;
    u16 m_w20;
    u16 m_w22;
    u32 pad24;
    void* m_pElements;
};

struct ShadowMgr_ex
{
    u8 pad00[0x1D0];
    ShadowTree_ex m_tree;
};

struct IShadowList_ex
{
    void** vtbl;
    void Remove(void* fn)
    {
        using Fn = void (__fastcall*)(IShadowList_ex*, void*);
        reinterpret_cast<Fn>(vtbl[0x280 / 8])(this, fn);
    }
};

struct Ent5ef5b0_ex
{
    void** vtbl;
    u8 pad08[0x3E4];
    u8 m_flags3EC;
    u8 pad3ED[0xC73];
    void* m_pObj1060;
    u8 pad1068[0x2A0];
    u8 m_sub1308;
};

struct Obj_880cf0_ex
{
    void* vtbl;
    u8 pad08[0x28];
    UtlMem_ex m_mem;
};

struct DissolveSrc_ex
{
    void** vtbl;
    u8 pad08[0x90];
    u32 m_flags98;
    u8 pad9C[0x81C];
    u32 m_hDissolve8B8;
};

struct DissolveEnt_ex
{
    void** vtbl;
    u32 m_hSelf08;
    u32 pad0C;
    u64 pad10;
    u8 m_sub18;
    u8 pad19[0x9EF];
    f32 m_flTimeA08;
    f32 m_flA0C;
    f32 m_flA10;
    f32 m_flA14;
    f32 m_flA18;
    f32 m_flA1C;
    f32 m_flA20;
    f32 m_flA24;
    s32 m_nA28;
    u8 padA2C[0x34];
    u8 m_bA60;
};
} // namespace

// @decomp va=0x1406b3840 size=112 status=cleaned symbol=RBTreePurge_6b3840
extern "C" DECOMP_NOINLINE void RBTreePurge_6b3840(Obj_6b3840_ex* self)
{
    sub_1406b7a60(self);
    self->m_mem.Purge(g_pMemAlloc_ex, CreateGlobalMemAlloc_ex);
    self->m_w20 = 0;
    self->m_w22 = 0xFFFF;
    self->m_w1C = 0xFFFF;
    self->m_pElements = self->m_mem.m_pMemory;
}

// @decomp va=0x1405cf690 size=158 status=cleaned symbol=CClientShadowMgr_vfunc_3
extern "C" DECOMP_NOINLINE void CClientShadowMgr_vfunc_3(ShadowMgr_ex* self)
{
    if (g_pShadowList_ex)
        static_cast<IShadowList_ex*>(g_pShadowList_ex)->Remove(reinterpret_cast<void*>(&sub_1405cf4f0));
    sub_1405cfb90(self);
    ShadowTree_ex* tree = &self->m_tree;
    sub_1406b3480(tree);
    tree->m_mem.Purge(g_pMemAlloc_ex, CreateGlobalMemAlloc_ex);
    tree->m_w20 = 0;
    tree->m_w22 = 0xFFFF;
    tree->m_w1C = 0xFFFF;
    tree->m_pElements = tree->m_mem.m_pMemory;
}

// @decomp va=0x1405ef5b0 size=180 status=cleaned symbol=EnsureSubObj_5ef5b0
extern "C" DECOMP_NOINLINE void EnsureSubObj_5ef5b0(Ent5ef5b0_ex* self)
{
    if (!(self->m_flags3EC & 1))
        return;
    if (!self->m_pObj1060)
    {
        void* mem = EnsureAlloc_ex()->Alloc(0x60);
        void* obj = mem ? sub_1405b88d0(mem) : nullptr;
        self->m_pObj1060 = obj;
        sub_1405b8940(obj, self);
    }
    void* a = sub_1405f0a60(self);
    sub_1405b89b0(self->m_pObj1060, a);
    using CheckFn = bool (__fastcall*)(Ent5ef5b0_ex*);
    if (reinterpret_cast<CheckFn>(self->vtbl[0x148 / 8])(self))
    {
        void* b = sub_140626ba0(self);
        if (b)
            sub_1405b89b0(&self->m_sub1308, b);
    }
}

// @decomp va=0x140880cf0 size=184 status=cleaned symbol=Dtor_880cf0
extern "C" DECOMP_NOINLINE void Dtor_880cf0(Obj_880cf0_ex* self)
{
    sub_140489ff0(&self->m_mem);
    self->m_mem.Purge(g_pMemAlloc_ex, CreateGlobalMemAlloc_ex);
    self->m_mem.Purge(g_pMemAlloc_ex, CreateGlobalMemAlloc_ex);
    self->vtbl = &g_vtbl_880cf0_ex;
    sub_14083b410(self);
}

// @decomp va=0x14090be80 size=365 status=cleaned symbol=CreateDissolve_90be80
extern "C" DECOMP_NOINLINE DissolveEnt_ex* CreateDissolve_90be80(DissolveSrc_ex* src, f32 duration, bool notify)
{
    void* mem = EnsureAlloc_ex()->Alloc(0xA80);
    memset(mem, 0, 0xA80);
    DissolveEnt_ex* ent = mem ? static_cast<DissolveEnt_ex*>(sub_140631ae0(mem)) : nullptr;
    using InitFn = bool (__fastcall*)(DissolveEnt_ex*, const char*, s32);
    if (!reinterpret_cast<InitFn>(ent->vtbl[0x2E8 / 8])(ent, "sprites/blueglow1.vmt", 0))
    {
        sub_1406207f0(ent);
        return nullptr;
    }
    src->m_flags98 |= 0x1000000;
    sub_14061ae90(ent, src, 0, 0);
    using GetMdlFn = void* (__fastcall*)(DissolveSrc_ex*);
    void* mdl = reinterpret_cast<GetMdlFn>(src->vtbl[0x40 / 8])(src);
    sub_14061e9a0(ent, mdl);
    ent->m_flTimeA08 = duration;
    ent->m_flA0C = 2.0f;
    ent->m_flA10 = 0.0f;
    ent->m_flA14 = 1.9f;
    ent->m_flA18 = 0.1f;
    ent->m_flA1C = 0.0f;
    ent->m_flA20 = 1.0f;
    ent->m_flA24 = 0.0f;
    ent->m_nA28 = 0;
    ent->m_bA60 = 0;
    u32 h = src->m_hDissolve8B8;
    void* cur = nullptr;
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_ex* info = &g_EntList_ex[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            cur = info->m_pEntity;
    }
    if (cur != ent)
        src->m_hDissolve8B8 = ent->m_hSelf08;
    if (notify)
        sub_140631cc0(&ent->m_sub18, 1);
    return ent;
}
