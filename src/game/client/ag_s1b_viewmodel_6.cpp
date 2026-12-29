// C_BaseViewModel::vfunc_6 updates model state and toggles render flag for activity 0x1C4.
#include "tier0/platform.h"

namespace ViewModel6Impl
{
struct ModelSlot
{
    u32 m_nFlags; // +0x00
    u32 m_pad04;
    u64 m_pad08;
};

struct IRenderMgrVtbl
{
    u8 m_pad00[0xF8];
    void (*SetFlag)(void* self, bool enabled);
};

struct IRenderMgr
{
    IRenderMgrVtbl* vtbl;
};

struct ViewModel
{
    u8 m_pad00[0x72A];
    u16 m_nSlotIdx;   // +0x72A
    u8 m_pad72C[0x3C];
    u8 m_bDirty;      // +0x768
    u8 m_pad769[0x7AB];
    s32 m_nSequence;  // +0xF14
};

extern "C" ModelSlot g_ModelSlots_1643F2B60[];
extern "C" IRenderMgr* g_pRenderMgr_14D4138F0;
extern "C" void Entity_PreSetSequence_140629B70(void* base, s32 seq);
extern "C" s32 Entity_GetSequenceActivity_1405FA690(void* base, s32 seq);
extern "C" void BaseEntity_Vfunc6_1405F81D0(ViewModel* self, s32 seq);
} // namespace ViewModel6Impl

using namespace ViewModel6Impl;

// @decomp va=0x140628de0 symbol=ViewModel_Vfunc6_140628DE0 status=cleaned name=C_BaseViewModel::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewModel_Vfunc6_140628DE0(ViewModel* self, s32 seq)
{
    void* base = reinterpret_cast<u8*>(self) - 0x18;
    Entity_PreSetSequence_140629B70(base, seq);
    s32 curSeq = self->m_nSequence;
    if (seq == 1)
        g_ModelSlots_1643F2B60[self->m_nSlotIdx].m_nFlags |= 0x200u;

    self->m_bDirty = 1;
    s32 act = Entity_GetSequenceActivity_1405FA690(base, curSeq);
    if (act == 0x1C4)
        g_pRenderMgr_14D4138F0->vtbl->SetFlag(g_pRenderMgr_14D4138F0, false);
    else
        g_pRenderMgr_14D4138F0->vtbl->SetFlag(g_pRenderMgr_14D4138F0, true);
    BaseEntity_Vfunc6_1405F81D0(self, seq);
}
