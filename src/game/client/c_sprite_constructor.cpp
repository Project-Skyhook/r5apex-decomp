// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SpriteCollision
{
    u8  m_pad00[0x28];
    u32 flags;
    u8  m_bDirty2C;
    u8  m_pad2D[0x0B];
    u8  disableCount;
    u8  m_pad39[0x05];
    u16 spatialNode;
};

struct ClientSprite
{
    void**     vtbl00;
    u8         m_pad08[0x08];
    void**     vtbl10;
    void**     vtbl18;
    void**     vtbl20;
    void**     vtbl28;
    u8         m_pad30[0x458 - 0x30];
    SpriteCollision collision; // +0x458
    u8         m_pad498[0x520 - 0x498];
    u8         m_b520;
    u8         m_pad521[0xA00 - 0x521];
    void**     vtblA00;
    u8         m_padA08[0x10];
    s32        m_nA18;
    u8         m_padA1C[0xA44 - 0xA1C];
    float      m_flA44;
    float      m_flA48;
};

extern "C"
{
    extern u8             g_SpatialNodes_14C01BAA0;
    extern void* g_vtbl_89a0_141457af0;
    extern void* g_vtbl_89a1_14144d4d0;
    extern void* g_vtbl_89a2_14144e918;
    extern void* g_vtbl_89a3_141450750;
    extern void* g_vtbl_89a4_141452b98;
    extern void* g_vtbl_89a5_141453fb8;
    extern void       BaseEnt_Ctor_1406161B0(void* self);
    extern void       CollisionChanged_1407F12F0(SpriteCollision* p);
    extern void       DisableCollision_1407F15D0(SpriteCollision* p, s32 flag);
    extern void       RemoveSpatialNode_1402EE9D0(void* pool, u16 idx);
}
}

// @decomp va=0x14089ace0 symbol=ConstructClientSprite_14089ACE0 status=cleaned name=C_Sprite::C_Sprite subsys=client_entities
extern "C" DECOMP_NOINLINE ClientSprite* ConstructClientSprite_14089ACE0(ClientSprite* self)
{
    BaseEnt_Ctor_1406161B0(self);
    self->vtbl00 = &g_vtbl_89a0_141457af0;
    SpriteCollision* p = &self->collision;
    self->vtbl10 = &g_vtbl_89a1_14144d4d0;
    self->vtbl18 = &g_vtbl_89a2_14144e918;
    self->vtbl20 = &g_vtbl_89a3_141450750;
    self->vtbl28 = &g_vtbl_89a4_141452b98;
    self->vtblA00 = &g_vtbl_89a5_141453fb8;
    _ReadWriteBarrier();
    self->m_nA18 = -1;
    self->m_b520 = 0;
    self->m_flA44 = 2.0f;
    self->m_flA48 = 1.0f;
    const u32 previous = p->flags;
    const u32 flags = previous | 0x4000u;
    if (flags != previous)
    {
        const u32 changed = flags ^ p->flags;
        p->flags = flags;
        if (changed & 0x80u)
            CollisionChanged_1407F12F0(p);
    }
    u8 ref = p->disableCount;
    p->disableCount = static_cast<u8>(ref + 1);
    if (!ref && p->spatialNode)
        DisableCollision_1407F15D0(p, 0);
    if (p->spatialNode)
    {
        RemoveSpatialNode_1402EE9D0(&g_SpatialNodes_14C01BAA0, p->spatialNode);
        p->spatialNode = 0;
    }
    return self;
}
