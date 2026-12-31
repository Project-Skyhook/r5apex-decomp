// @decomp-flags /d2SSAOptimizer-
#include "tier0/pointer_bits.h"

namespace
{
struct PanelListenerList
{
    u8     pad_00[0xA0];
    void** m_pData;   // +0xA0
    u8     pad_A8[0x10];
    s32    m_nCount;  // +0xB8
};

struct IInputIface
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void* PanelToInternal(void*) = 0;
};
struct Panel
{
    virtual void* GetVPanel() = 0;
};
extern "C" IInputIface* g_Input_14D40B3C0;
extern "C" void UtlVec_GrowBy_1401ee690(void*, s32);
}

// @decomp va=0x1404c8680 symbol=VGuiPanel_AddListener status=cleaned name=shared_vfunc_4c8680 subsys=vgui_and_input
extern "C" void VGuiPanel_AddListener(PanelListenerList* self, Panel* listener)
{
    auto* input = g_Input_14D40B3C0;
    void* entry = input->PanelToInternal(listener->GetVPanel());
    s32 count = self->m_nCount;
    for (s32 i = 0; i < count; ++i)
    {
        if (self->m_pData[i] == entry)
        {
            if (i != -1)
                return;
            break;
        }
    }
    unsigned delta;
    _addcarry_u32(0, 1, 0, &delta);
    UtlVec_GrowBy_1401ee690(&self->m_pData, delta);
    self = PointerOps::ThroughCarry(self);
    self->m_pData[count] = entry;
}
