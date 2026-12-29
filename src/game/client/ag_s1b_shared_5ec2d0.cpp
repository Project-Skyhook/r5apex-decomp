// shared_vfunc_5ec2d0 ensures studio header is loaded and updates animation state.
#include "tier0/platform.h"

namespace Shared5EC2D0Impl
{
struct IClientModelVtbl
{
    u8 m_pad00[0x58];
    void* (*GetModel)(void* self);
};

struct IClientModel
{
    IClientModelVtbl* vtbl;
};

struct C_BaseEntityVtbl
{
    u8 m_pad00[0x798];
    void (*ApplyHdr)(void* self, void* hdr, s32 seq, float cycle);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;     // +0x00
    u8 m_pad08[0x08];
    IClientModel* m_pModel;     // +0x10
    u8 m_pad18[0xAC];
    float m_flCycle;            // +0xC4
    u8 m_padC8[0xAF8];
    u8 m_AnimSub[0x36C];        // +0xBC0
    s32 m_nSequence;            // +0xF2C
    u8 m_padF30[0x1B0];
    void* m_pStudioHdr;         // +0x10E0
};

extern "C" void Entity_LoadStudioHdr_1407CA870(C_BaseEntity* self);
extern "C" void Entity_StepAnim_1407C9A70(C_BaseEntity* self, s32 flag);
extern "C" void Entity_UpdateBones_1407CC1C0(C_BaseEntity* self);
extern "C" void Entity_PostAnim_1407CDBA0(C_BaseEntity* self);
extern "C" void AnimSub_Finalize_140898F30(void* animSub);
} // namespace Shared5EC2D0Impl

using namespace Shared5EC2D0Impl;

// @decomp va=0x1405ec2d0 symbol=Entity_UpdateAnim_1405EC2D0 status=cleaned name=shared_vfunc_5ec2d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Entity_UpdateAnim_1405EC2D0(C_BaseEntity* self)
{
    s32 seq = self->m_nSequence;
    float cycle = self->m_flCycle;
    if (!self->m_pStudioHdr)
    {
        IClientModel* mdl = reinterpret_cast<IClientModel*>(&self->m_pModel);
        if (mdl->vtbl->GetModel(mdl))
            Entity_LoadStudioHdr_1407CA870(self);
    }

    self->vtbl->ApplyHdr(self, self->m_pStudioHdr, seq, cycle);
    Entity_StepAnim_1407C9A70(self, 0);
    Entity_UpdateBones_1407CC1C0(self);
    Entity_PostAnim_1407CDBA0(self);
    AnimSub_Finalize_140898F30(self->m_AnimSub);
}
