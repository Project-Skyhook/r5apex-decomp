// VControlsListPanel::OnMousePressed forwarding.
#include "tier0/platform.h"

namespace VControls110Impl
{
struct ChildVtbl
{
    u8 m_pad00[0x370];
    void (*OnMousePressed)(void* self, s32 code);
};

struct Child
{
    ChildVtbl* vtbl;
};

struct VControlsListPanelVtbl
{
    u8 m_pad00[0x170];
    Child* (*GetChild)(void* self);
    u8 m_pad178[0x6E8];
    void (*StartCapture)(void* self);
    u8 m_pad868[0xB0];
    bool (*IsCapturing)(void* self);
};

struct VControlsListPanel
{
    VControlsListPanelVtbl* vtbl;
    u8 m_pad08[0x36B];
    u8 m_bAllowCapture; // +0x373
};
} // namespace VControls110Impl

using namespace VControls110Impl;

// @decomp va=0x140926830 symbol=VControlsListPanel_OnMousePressed_140926830 status=cleaned name=VControlsListPanel::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void VControlsListPanel_OnMousePressed_140926830(VControlsListPanel* self, s32 code)
{
    if (self->vtbl->IsCapturing(self))
    {
        if (self->vtbl->GetChild(self))
        {
            Child* child = self->vtbl->GetChild(self);
            child->vtbl->OnMousePressed(child, code);
        }
    }
    else if (self->m_bAllowCapture)
    {
        self->vtbl->StartCapture(self);
    }
}
