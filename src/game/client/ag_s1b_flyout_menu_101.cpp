// BaseModUI::FlyoutMenu::OnCommand forwarding.
#include "tier0/platform.h"

namespace FlyoutMenu101Impl
{
struct TargetVtbl
{
    u8 m_pad00[0x328];
    void (*OnCommand)(void* self, const char* cmd);
};

struct Target
{
    TargetVtbl* vtbl;
};

struct OwnerVtbl
{
    u8 m_pad00[0x170];
    Target* (*GetTarget)(void* self);
    u8 m_pad178[0x1B0];
    void (*OnCommand)(void* self, const char* cmd);
};

struct Owner
{
    OwnerVtbl* vtbl;
};

struct FlyoutMenu
{
    u8 m_pad00[0x2D8];
    Owner* m_pOwner; // +0x2D8
    u8 m_pad2E0[0x22C];
    u8 m_bDirect;    // +0x50C
};

extern "C" s32 g_nMenuAction_14D410874;
extern "C" void FlyoutMenu_Close_14093BD40(FlyoutMenu* self, Owner* owner);
extern "C" void Panel_OnCommand_1404C9400(FlyoutMenu* self, const char* cmd);
} // namespace FlyoutMenu101Impl

using namespace FlyoutMenu101Impl;

// @decomp va=0x14093da10 symbol=FlyoutMenu_OnCommand_14093DA10 status=cleaned name=BaseModUI::FlyoutMenu::vfunc_101 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlyoutMenu_OnCommand_14093DA10(FlyoutMenu* self, const char* cmd)
{
    Owner* owner = self->m_pOwner;
    if (owner)
    {
        g_nMenuAction_14D410874 = 2;
        FlyoutMenu_Close_14093BD40(self, owner);

        if (self->m_bDirect)
        {
            self->m_pOwner->vtbl->OnCommand(self->m_pOwner, cmd);
        }
        else if (self->m_pOwner->vtbl->GetTarget(self->m_pOwner))
        {
            Target* target = self->m_pOwner->vtbl->GetTarget(self->m_pOwner);
            target->vtbl->OnCommand(target, cmd);
        }
    }
    else
    {
        Panel_OnCommand_1404C9400(self, cmd);
    }
}
