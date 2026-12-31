#include "game/shared/pointer_vector.h"

namespace
{
struct TraceFilterVTable;
extern "C" TraceFilterVTable g_vtable_TraceFilter_141446210;
extern "C" void GameMovement_Inner_14081F070(void* self, bool);
extern "C" TraceFilterVTable g_vtable_TraceFilter_1414D92B8;
extern "C" void TraceFilter_Dtor_140716530(void* filter);
extern "C" void GameMovement_Inner_140BA4F30(void* self, bool);

struct TraceFilterVTable
{
    u8 pad_00[0x30];
    void (*Init)(void* self, void* ignore);
};

struct TraceFilterStack
{
    TraceFilterVTable* vtbl;    // +0x00
    s32 m_nPassType;            // +0x08
    u32 pad_0c;
    u64 m_q10;                  // +0x10
    u64 m_q18;                  // +0x18
    s32 m_nFlags;               // +0x20
    u32 pad_24;
    EntityPointers::PointerVector ignored;
    void* m_pIgnore;            // +0xd0
    TraceFilterStack** slot;   // +0xd8
};

struct GameMovementObj
{
    u8 pad_00[0x08];
    byte* m_pPlayer;          // +0x08
    u8 pad_10[0x624 - 0x10];
    s32 m_n624;                 // +0x624
    TraceFilterStack* m_pFilter; // +0x628
};

template<bool server>
static FORCEINLINE void TraceMovement(GameMovementObj* self)
{
    byte* player = self->m_pPlayer;
    TraceFilterStack filter;
    filter.m_nPassType = 0;
    filter.m_q10 = 0;
    filter.m_q18 = 0;
    filter.m_nFlags = 8;
    filter.ignored.m_pMemory = filter.ignored.storage;
    filter.ignored.m_nAllocationCount = 16;
    filter.ignored.m_nGrowSize = -1;
    filter.ignored.m_nInitSize = 0;
    filter.ignored.m_Size = 0;
    filter.vtbl = server ? &g_vtable_TraceFilter_1414D92B8 : &g_vtable_TraceFilter_141446210;
    filter.m_pIgnore = player;
    filter.slot = nullptr;

    AddPointerSlot_1408FE730(&filter.ignored);
    filter.ignored.m_pMemory[0] = player;
    filter.vtbl->Init(&filter, player);

    filter.slot = &self->m_pFilter;
    self->m_pFilter = &filter;
    self->m_n624 = *reinterpret_cast<const s32*>(self->m_pPlayer + (server ? 0x5a74 : 0x18c4));
    if (server)
        GameMovement_Inner_140BA4F30(self, false);
    else
        GameMovement_Inner_14081F070(self, false);

    filter.vtbl = server ? &g_vtable_TraceFilter_1414D92B8 : &g_vtable_TraceFilter_141446210;
    if (filter.slot)
        *filter.slot = nullptr;
    TraceFilter_Dtor_140716530(&filter);
}
}

// @decomp va=0x140ba6620 symbol=RunMovementTrace_140BA6620 status=cleaned name=CGameMovement::RunMovementTrace subsys=particles
extern "C" DECOMP_NOINLINE void RunMovementTrace_140BA6620(GameMovementObj* self)
{
    TraceMovement<true>(self);
}

// @decomp va=0x1408205b0 symbol=RunMovementTrace_1408205B0 status=cleaned name=CGameMovement::RunMovementTrace subsys=client_entities
extern "C" DECOMP_NOINLINE void RunMovementTrace_1408205B0(GameMovementObj* self)
{
    TraceMovement<false>(self);
}
