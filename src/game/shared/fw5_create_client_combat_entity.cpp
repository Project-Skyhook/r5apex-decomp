// @decomp-ltcg
// Allocates and initializes a client combat entity instance and attaches it to the creator context.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc
{
    struct VTable
    {
        void* pad0;
        void* (*Alloc)(IMemAlloc*, u64 size);
    }* vtable;
};

struct CEntityVTable
{
    void* pad0[0x2E0 / 8];
    void (*PostInit)(void*);
    bool (*Spawn)(void*, int arg1, int arg2);
    void* pad1[(0x328 - 0x2F0) / 8];
    void (*Activate)(void*);
};

struct CClientEntity
{
    CEntityVTable* vtable;       // +0x00
    u8 pad_08[0x08];
    void* m_vtbl10;              // +0x10
    void* m_vtbl18;              // +0x18
    void* m_vtbl20;              // +0x20
    void* m_vtbl28;              // +0x28
    u8 pad_30[0x28];
    u32 m_nFlags58;              // +0x58
    u8 pad_5C[0x3C];
    u32 m_nFlags98;              // +0x98
    u8 pad_9C[0x3BC];
    u8 m_sub458[0x2EA];          // +0x458
    u16 m_nHandle742;            // +0x742
    u8 pad_744[0x2BC];
    u32 m_nZeroA00;              // +0xA00
    u8 pad_A04[0x7C];            // total size 0xA80
};

struct CNetworkableVTable
{
    void* pad0[0x10 / 8];
    void (*Release)(void*);
};

struct CCreatorCtx
{
    u8 pad_00[0x10];
    void* m_pResult;             // +0x10
};
} // namespace

extern "C" int g_Global_14D4138EC;
extern "C" IMemAlloc* g_Global_14D40B538;
extern "C" void* g_Global_1414AF690;
extern "C" void* g_Global_1414B0218;
extern "C" void* g_Global_1414ACFC0;
extern "C" void* g_Global_1414B1E58;
extern "C" void* g_Global_1414B0200;

extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void sub_14119FFD0(void* dst, int val, u64 size);
extern "C" void sub_1406161B0(CClientEntity* ent);
extern "C" void sub_1405C8870_Real(u16 prev);

static DECOMP_NOINLINE void sub_1405C8870(CClientEntity*, u16 prev)
{
    sub_1405C8870_Real(prev);
}
extern "C" void sub_1407D57A0(CClientEntity* ent, CCreatorCtx* ctx);
extern "C" void sub_1407F17D0(void* sub);
extern "C" void sub_1409CBDA0(CClientEntity* ent);

// @decomp va=0x1409cbfe0 symbol=Func_1409CBFE0 status=cleaned name=sub_1409cbfe0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Func_1409CBFE0(CCreatorCtx* ctx)
{
    ++g_Global_14D4138EC;

    IMemAlloc* alloc = g_Global_14D40B538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_Global_14D40B538 = alloc;
    }

    CClientEntity* ent = reinterpret_cast<CClientEntity*>(alloc->vtable->Alloc(alloc, 0xA80));
    sub_14119FFD0(ent, 0, 0xA80);

    if (ent)
    {
        sub_1406161B0(ent);
        u16 prev = ent->m_nHandle742;
        ent->vtable = reinterpret_cast<CEntityVTable*>(&g_Global_1414AF690);
        ent->m_nZeroA00 = 0;
        ent->m_vtbl10 = &g_Global_1414B0218;
        ent->m_vtbl18 = &g_Global_1414ACFC0;
        ent->m_vtbl20 = &g_Global_1414B1E58;
        ent->m_vtbl28 = &g_Global_1414B0200;

        if (prev != 0xFFFFu && prev != 0xFFFDu)
            sub_1405C8870(ent, prev);
        ent->m_nHandle742 = 0xFFFDu;
    }

    --g_Global_14D4138EC;

    if (!ent)
        return ctx->m_pResult;

    sub_1407D57A0(ent, ctx);
    if (ent->vtable->Spawn(ent, 0, 0))
    {
        ent->m_nFlags98 |= 0x20000u;
        ent->m_nFlags58 |= 0x40000u;
        ent->vtable->Activate(ent);
        ent->vtable->PostInit(ent);
        sub_1407F17D0(ent->m_sub458);
        sub_1409CBDA0(ent);
    }
    else
    {
        CNetworkableVTable* netVtbl = *reinterpret_cast<CNetworkableVTable**>(&ent->m_vtbl18);
        netVtbl->Release(&ent->m_vtbl18);
    }
    return ctx->m_pResult;
}
