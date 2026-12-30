#include "tier0/memalloc.h"

namespace
{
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
    u32 m_nMode;
    u8 pad_A04[0x44];
    void* slots[3];
    u32 count;
    u8 pad_A64[0x1c];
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

extern "C" int g_AllocationDepth_14D4138EC;
extern "C" void* g_ClientVTable_1414AA328;
extern "C" void* g_ClientVTable_1414A94E0;
extern "C" void* g_ClientVTable_1414A9658;
extern "C" void* g_ClientVTable_1414B1C80;
extern "C" void* g_ClientVTable_1414A97E8;

extern "C" void sub_14119FFD0(void* dst, int val, u64 size);
extern "C" void sub_1406161B0(CClientEntity* ent);
extern "C" void ParseMapData_1407D57A0(CClientEntity* ent, CCreatorCtx* ctx);
extern "C" void sub_1407F17D0(void* sub);
extern "C" void sub_1409CEAB0(CClientEntity* ent);

// @decomp va=0x1409cef00 size=334 symbol=CreateClientWeaponEntity_1409CEF00 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientWeaponEntity_1409CEF00(CCreatorCtx* ctx)
{
    ++g_AllocationDepth_14D4138EC;

    IMemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }

    CClientEntity* ent = reinterpret_cast<CClientEntity*>(alloc->AllocImpl(0xA80));
    sub_14119FFD0(ent, 0, 0xA80);

    if (ent)
    {
        sub_1406161B0(ent);
        ent->m_nMode = 1;
        ent->vtable = reinterpret_cast<CEntityVTable*>(&g_ClientVTable_1414AA328);
        ent->m_vtbl10 = &g_ClientVTable_1414A94E0;
        ent->m_vtbl18 = &g_ClientVTable_1414A9658;
        ent->m_vtbl20 = &g_ClientVTable_1414B1C80;
        ent->m_vtbl28 = &g_ClientVTable_1414A97E8;

        ent->slots[0] = nullptr;
        ent->slots[1] = nullptr;
        ent->slots[2] = nullptr;
        ent->count = 0;
    }
    else
        ent = nullptr;

    --g_AllocationDepth_14D4138EC;

    if (!ent)
        return ctx->m_pResult;

    ParseMapData_1407D57A0(ent, ctx);
    if (ent->vtable->Spawn(ent, 0, 0))
    {
        ent->m_nFlags98 |= 0x20000u;
        ent->m_nFlags58 |= 0x40000u;
        ent->vtable->Activate(ent);
        ent->vtable->PostInit(ent);
        sub_1407F17D0(ent->m_sub458);
        sub_1409CEAB0(ent);
    }
    else
    {
        CNetworkableVTable* netVtbl = *reinterpret_cast<CNetworkableVTable**>(&ent->m_vtbl18);
        netVtbl->Release(&ent->m_vtbl18);
    }
    return ctx->m_pResult;
}
