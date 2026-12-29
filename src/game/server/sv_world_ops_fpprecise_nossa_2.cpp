// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
// CTriggerCylinder::Spawn: initializes trigger bounds/touch callback/solid flags and marks collision dirty.
#include "tier0/platform.h"

namespace TriggerCylSpawn
{
struct BaseEntity
{
    byte pad00[0x58];
    s16 m_iEdict;      // +0x58
    byte pad5A[0x1d6];
    u32 m_iEFlags;     // +0x230
};

struct CollisionProp
{
    void** vtbl;
    BaseEntity* m_pOuter; // +0x08
    byte pad10[0x18];
    u32 m_fSolidFlags;    // +0x28
    u32 m_pad2C;
    u8 m_bDirty;          // +0x30
    byte pad31[0x03];
    u8 m_nSurroundType;   // +0x34
};

struct TriggerCyl
{
    byte pad00[0x328];
    CollisionProp m_Collision; // +0x328
    byte pad360[0x130];
    void* m_pfnTouch;          // +0x490
    byte pad498[0x680];
    float m_flRadius;          // +0xb18
    byte padB1C[0x74];
    u8 m_bFlagB90;             // +0xb90
    byte padB91[0x118];
    u8 m_bFlagCA9;             // +0xca9
};

extern "C" void BaseSpawn_140CFA810(TriggerCyl* self);
extern "C" void InitTrigger_140E271F0(TriggerCyl* self);
extern "C" void SetSolidFlags_140B72A90(CollisionProp* col, u32 flags);
extern "C" void SetCollisionGroup_140CFA4A0(TriggerCyl* self, s32 group, s32 unused);
extern "C" void SetSolid_140B72690(CollisionProp* col, s32 solid);
extern "C" void MarkDirty_140B75390(CollisionProp* col);
extern "C" void TriggerTouch_140E298C0();

using NotifyFn = void (*)(CollisionProp*, void*);
} // namespace TriggerCylSpawn

// @decomp va=0x140e31bc0 symbol=CTriggerCylinder_Spawn_140E31BC0 status=cleaned name=CTriggerCylinder::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerCylinder_Spawn_140E31BC0(TriggerCylSpawn::TriggerCyl* self)
{
    using namespace TriggerCylSpawn;
    self->m_bFlagCA9 = 1;
    BaseSpawn_140CFA810(self);
    InitTrigger_140E271F0(self);
    if (self->m_flRadius == 0.0f)
        self->m_flRadius = 0.2f;

    self->m_pfnTouch = reinterpret_cast<void*>(&TriggerTouch_140E298C0);
    CollisionProp* col = &self->m_Collision;
    SetSolidFlags_140B72A90(col, col->m_fSolidFlags | 4);
    if (!self->m_bFlagB90)
        SetSolidFlags_140B72A90(col, col->m_fSolidFlags | 8);
    SetCollisionGroup_140CFA4A0(self, 0, 0);
    SetSolid_140B72690(col, 10);

    if (col->m_nSurroundType != 3)
    {
        reinterpret_cast<NotifyFn>(col->vtbl[0x110 / 8])(col, &col->m_nSurroundType);
        col->m_nSurroundType = 3;
    }

    BaseEntity* outer = col->m_pOuter;
    s16 edict = (outer->m_iEdict == -1) ? 0 : outer->m_iEdict;
    if (edict || (u8(outer->m_iEFlags >> 9) & 1))
    {
        col->m_bDirty = 1;
        MarkDirty_140B75390(col);
    }
}
