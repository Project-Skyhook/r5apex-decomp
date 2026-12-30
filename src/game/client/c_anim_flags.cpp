#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct EntityAnimation_Vtbl
{
    u8 m_pad00[0x320];
    s32 (*GetMode320)(void* self);
    u8 m_pad328[0x190];
    bool (*IsPlayer)(void* self);
    u8 m_pad4C0[0x20];
    bool (*Check4E0)(void* self);
    u8 m_pad4E8[0xB0];
    bool (*Check598)(void* self);
    u8 m_pad5A0[0x80];
    bool (*Check620)(void* self);
};

struct EntityAnimation
{
    EntityAnimation_Vtbl* vtbl;
    u8 m_pad08[0x450];
    u8 m_sub458[0x38]; // +0x458
    u8 m_b490;         // +0x490
    u8 m_pad491[0x05];
    u16 m_w496;        // +0x496
    u16 m_w498;        // +0x498
    u8 m_pad49A[0x42A];
    s32 m_n8C4;        // +0x8C4
};

}

extern "C" u8 g_AnimSys_14C01BAA0[];
extern "C" void Anim_SetFlags_1402EF030(u8* sys, u16 id, u16 flags);
extern "C" void Anim_Sync_1407F15D0(u8* sub, u16 flags);

static FORCEINLINE void SyncFlags(u16 flags, EntityAnimation* self)
{
    u32 updated;
    _addcarry_u32(0, flags, 0, &updated);
    Anim_Sync_1407F15D0(self->m_sub458, updated);
}

// @decomp va=0x14061a8b0 symbol=ClientEntity_UpdateAnimFlags_14061A8B0 status=cleaned name=ClientEntity_UpdateAnimFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEntity_UpdateAnimFlags_14061A8B0(EntityAnimation* self)
{
    if (!self->m_w496)
        return;
    s32 mode = self->vtbl->GetMode320(self);
    u16 flags = 8;
    if (mode == 1)
        flags = 9;
    else if (mode == 2)
        flags = 12;
    if (self->vtbl->Check598(self) || self->vtbl->IsPlayer(self) || self->vtbl->Check620(self))
        flags |= 0x40;
    if (self->m_n8C4)
        flags |= 0x100;
    if (self->vtbl->Check4E0(self))
        flags |= 0x10;
    if (self->m_w498 != flags)
    {
        Anim_SetFlags_1402EF030(g_AnimSys_14C01BAA0, self->m_w496, flags);
        bool flag = (self->m_b490 != 0);
        self->m_w498 = flags;
        if (!flag)
            SyncFlags(flags, self);
    }
}
