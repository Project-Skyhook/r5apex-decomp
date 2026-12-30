// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "mathlib/vector.h"

namespace DroneSpawn
{
struct BaseEntity
{
    byte pad00[0x58];
    s16 m_iEdict;
    byte pad5A[0x1d6];
    u32 m_iEFlags;
};
struct CollisionProp
{
    void** vtbl;
    BaseEntity* m_pOuter;
    byte pad10[0x18];
    u32 m_fSolidFlags;
    u32 pad2C;
    u8 m_bDirty;
    byte pad31[0x03];
    u8 m_nSurroundType;
};
struct Drone
{
    void** vtbl;
    byte pad08[0x22c];
    u32 m_fEffects;
    byte pad238[0xf0];
    CollisionProp m_Collision;
    byte pad360[0x124];
    s32 m_iField484;
    byte pad488[0xd8];
    byte m_sub560[0x55e0];
    s32 m_iType5B40;
    byte pad5B44[0xb4];
    u32 m_fCaps5BF8;
    byte pad5BFC[0x2c];
    void* m_p5C28;
    byte pad5C30[0xa20];
    Vector m_vec6650;
    byte pad665C[0x0c];
    byte m_sub6668[0x0c];
    byte m_sub6674[0x0c];
    u32 m_u6680;
};
extern "C" Vector g_vecZero_167215060;
extern "C" byte* g_pDroneTable_165E4B850;
extern "C" void AI_SetNavMode_140F11590(void* p, s32 hull);
extern "C" void ComputeMat_14042C150(void* src, void* dst);
extern "C" void Random_FillVector_140D2A280(void* dst, float a, float b);
extern "C" void MarkDirty_140B75390(CollisionProp* col);
extern "C" void SetCollisionType_140B72690(CollisionProp* col, s32 solid);
extern "C" void SetCollisionFlags_140B72A90(CollisionProp* col, u32 flags);
extern "C" void SetMovement_140CFA4A0(Drone* self, s32 group, s32 unused);
using NotifyU32Fn = void (*)(Drone*, u32*);
using NotifyU8Fn = void (*)(CollisionProp*, u8*);
using PostSpawnFn = void (*)(Drone*);
}

// @decomp va=0x140d6f100 size=374 symbol=CNPC_Drone_Spawn_140D6F100 status=cleaned name=CNPC_Drone::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Drone_Spawn_140D6F100(DroneSpawn::Drone* self)
{
    using namespace DroneSpawn;
    AI_SetNavMode_140F11590(self->m_p5C28, 2);

    u32 oldEffects = self->m_fEffects;
    u32 newEffects = oldEffects | 0x400u;
    // Compare the pending effects against the current networked value.
    _ReadBarrier();
    if (self->m_fEffects != newEffects)
    {
        reinterpret_cast<NotifyU32Fn>(self->vtbl[0x6f8 / 8])(self, &self->m_fEffects);
        self->m_fEffects = newEffects;
    }

    ComputeMat_14042C150(self->m_sub560, self->m_sub6668);
    self->m_u6680 = 0;
    self->m_vec6650.x = g_vecZero_167215060.x;
    self->m_vec6650.y = g_vecZero_167215060.y;
    self->m_vec6650.z = g_vecZero_167215060.z;
    Random_FillVector_140D2A280(self->m_sub6674, -1.0f, 1.0f);

    self->m_fCaps5BF8 |= 0x240984u;
    reinterpret_cast<PostSpawnFn>(self->vtbl[0xc08 / 8])(self);

    CollisionProp* col = &self->m_Collision;
    if (col->m_nSurroundType != 1)
    {
        reinterpret_cast<NotifyU8Fn>(col->vtbl[0x110 / 8])(col, &col->m_nSurroundType);
        col->m_nSurroundType = 1;
    }
    BaseEntity* outer = col->m_pOuter;
    s16 edict = (outer->m_iEdict == -1) ? 0 : outer->m_iEdict;
    if (edict || (u8(outer->m_iEFlags >> 9) & 1))
    {
        col->m_bDirty = 1;
        MarkDirty_140B75390(col);
    }
    SetCollisionType_140B72690(col, 11);
    SetCollisionFlags_140B72A90(col, col->m_fSolidFlags | 0x10u);
    SetMovement_140CFA4A0(self, 4, 0);
    s64 typeIdx = self->m_iType5B40;
    self->m_iField484 = *reinterpret_cast<s32*>(g_pDroneTable_165E4B850 + typeIdx * 0x1e10 + 0x1684);
}
