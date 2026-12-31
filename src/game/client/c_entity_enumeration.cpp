#include "tier0/platform.h"
#include <cstddef>

namespace EntityEnumeration
{
struct IClientRenderableVtbl
{
    u8 m_pad00[0x160];
    bool (*ShouldEnum)(void* self);
};

struct IClientRenderable
{
    IClientRenderableVtbl* vtbl;
};

struct C_BaseEntity
{
    u8 m_pad00[0x08];
    s32 m_nEntIndex;         // +0x08
    u8 m_pad0C[0x04];
    IClientRenderable renderable;
};

struct IHandleEntityVtbl
{
    u8 m_pad00[0x30];
    C_BaseEntity* (*GetBaseEntity)(void* self);
};

struct IHandleEntity
{
    IHandleEntityVtbl* vtbl;
};

struct SlotEntry
{
    u32 m_a;
    u32 m_b;
    u32 m_c;
    u32 m_d;
};

struct EnumState
{
    s32 m_nIndices[8];  // +0x00
    SlotEntry m_Slots[8]; // +0x20
    s32 m_nCount;       // +0xA0
};

struct Enumerator
{
    void* vtbl;
    void* m_pContext;   // +0x08
    EnumState* m_pState; // +0x10
};

extern "C" bool Entity_TestSlot_1407F77A0(C_BaseEntity* ent, void* ctx, u32* outA, u32* outB);
} // namespace EntityEnumeration

using namespace EntityEnumeration;

// @decomp va=0x140822110 symbol=EntityEnum_Collect8_140822110 status=cleaned name=sub_140822110 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 EntityEnum_Collect8_140822110(Enumerator* self, IHandleEntity* handleEnt)
{
    C_BaseEntity* ent = handleEnt->vtbl->GetBaseEntity(handleEnt);
    IClientRenderable* ren = &ent->renderable;
    if (!ren->vtbl->ShouldEnum(ren))
        return 0;

    EnumState* state = self->m_pState;
    if (state->m_nCount >= 8)
        return 1;

    const s64 slotOffset = static_cast<s64>(state->m_nCount) * sizeof(SlotEntry);
    auto* outB = reinterpret_cast<u32*>(reinterpret_cast<byte*>(state) + offsetof(EnumState, m_Slots) + offsetof(SlotEntry, m_b) + slotOffset);
    auto* outA = reinterpret_cast<u32*>(reinterpret_cast<byte*>(state) + offsetof(EnumState, m_Slots) + offsetof(SlotEntry, m_a) + slotOffset);
    if (Entity_TestSlot_1407F77A0(ent, self->m_pContext, outA, outB))
    {
        self->m_pState->m_nIndices[self->m_pState->m_nCount] = ent->m_nEntIndex;
        ++self->m_pState->m_nCount;
    }
    return 0;
}
