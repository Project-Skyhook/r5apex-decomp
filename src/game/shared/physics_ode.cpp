// Shared ODE physics geometry, space, motion controller, and particle operator methods.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct dxSpace;
struct dxBody;
struct dxJointNode;
struct C_PhysicsObject;
struct C_PhysicsMotionController;

struct dxGeom
{
    virtual void* vdtor(u32 flags) = 0;
    virtual void computeAABB() = 0;

    u8 pad_08[0x0c];
    s32 sweep_id;           // +0x14
    u8 pad_18[0x08];
    dxGeom* next;           // +0x20
    dxGeom** tome;          // +0x28
    dxSpace* parent_space;  // +0x30
    u32 gflags;             // +0x38
    f32 aabb[6];            // +0x3c
    u8 pad_54[0x6c];
    void* posr;             // +0xc0
};

struct dxSpace
{
    virtual void* vdtor(u32 flags) = 0;
    virtual void computeAABB() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void remove(dxGeom* geom) = 0; // +0x28

    u8 pad_08[0x34];
    f32 aabb[6];            // +0x3c
    u8 pad_54[0x2e3c];
    s32 count;              // +0x2e90
    u32 pad_2e94;
    dxGeom* first;          // +0x2e98
    u32 pad_2ea0;
    s32 current_index;      // +0x2ea4
    dxGeom* current_geom;   // +0x2ea8
};

struct dxJointNode
{
    void* joint;            // +0x00
    dxBody* body;           // +0x08
    dxJointNode* next;      // +0x10
};

struct dxBody
{
    u8 pad_00[0x40];
    u32 flags;              // +0x40
    u32 pad_44;
    dxJointNode* firstjoint;// +0x48
};

struct C_PhysicsObject
{
    virtual void vslot_00() = 0;
    virtual bool IsStatic() = 0;            // +0x08
    virtual void vslot_02() = 0;
    virtual void vslot_03() = 0;
    virtual void vslot_04() = 0;
    virtual void vslot_05() = 0;
    virtual void vslot_06() = 0;
    virtual void vslot_07() = 0;
    virtual void vslot_08() = 0;
    virtual void vslot_09() = 0;
    virtual void vslot_0a() = 0;
    virtual void vslot_0b() = 0;
    virtual void vslot_0c() = 0;
    virtual void vslot_0d() = 0;
    virtual void vslot_0e() = 0;
    virtual void vslot_0f() = 0;
    virtual void vslot_10() = 0;
    virtual void vslot_11() = 0;
    virtual void vslot_12() = 0;
    virtual void vslot_13() = 0;
    virtual void vslot_14() = 0;
    virtual void vslot_15() = 0;
    virtual void vslot_16() = 0;
    virtual void Wake() = 0;                // +0xb8
    virtual void Sleep() = 0;               // +0xc0
    virtual void vslot_19() = 0;
    virtual void vslot_1a() = 0;
    virtual void vslot_1b() = 0;
    virtual void vslot_1c() = 0;
    virtual void vslot_1d() = 0;
    virtual void vslot_1e() = 0;
    virtual void vslot_1f() = 0;
    virtual void vslot_20() = 0;
    virtual void vslot_21() = 0;
    virtual void GetPosition(Vector* outPos) = 0; // +0x110
    virtual void vslot_23() = 0;
    virtual void vslot_24() = 0;
    virtual void vslot_25() = 0;
    virtual void vslot_26() = 0;
    virtual void vslot_27() = 0;
    virtual void vslot_28() = 0;
    virtual void vslot_29() = 0;
    virtual void vslot_2a() = 0;
    virtual void vslot_2b() = 0;
    virtual void vslot_2c() = 0;
    virtual void SetVelocityInstantaneous(Vector* vel, Vector* angVel) = 0; // +0x168

    dxBody* m_pBody;                            // +0x08
    u8 pad_10[0x60];
    C_PhysicsMotionController** m_pControllers; // +0x70
    u8 pad_78[0x10];
    s32 m_nControllerCount;                     // +0x88
    u32 pad_8c;
    f32 m_flSpeedDamping;                       // +0x90
    f32 m_flRotDamping;                         // +0x94
    u8 m_bAsleep;                               // +0x98
};

struct C_PhysicsMotionController
{
    void* vtable;                               // +0x00
    u8 pad_08[0x08];
    C_PhysicsObject** m_pObjects;               // +0x10
    s64 m_nAllocationCount;                     // +0x18
    s64 m_nGrowSize;                            // +0x20
    s32 m_nObjectCount;                         // +0x28
};

struct IHandleEntity
{
    void* vtable;
    u32 m_RefEHandle;                           // +0x08
};

struct IClientUnknown
{
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void* GetBaseEntity() = 0;          // +0x30
};

struct IClientEntityList
{
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual IClientUnknown* LookupEntityByNetworkIndex(const u32* pHandle); // +0x28
};

struct AllZiplineEntitiesEnumerator
{
    void* vtable;                               // +0x00
    void* m_Entities[512];                      // +0x08
    s32 m_Count;                                // +0x1008
};

struct C_INIT_InitFromParentKilled
{
    u8 pad_00[0x78];
    s32 m_nAttribute;                           // +0x78
};

struct C_INIT_RandomRotation
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual void v30() = 0;
    virtual s32 GetOutputAttribute() = 0;       // +0x188
};

struct C_INIT_NormalOffset
{
    u8 pad_00[0x90];
    s32 m_nControlPointNumber;                  // +0x90
};

struct C_INIT_InitialVelocityNoise
{
    u8 pad_00[0xc4];
    s32 m_nControlPointNumber;                  // +0xc4
};

struct C_INIT_RandomVectorComponent
{
    u8 pad_00[0x84];
    s32 m_nComponent;                           // +0x84
};

struct C_OP_WorldTraceConstraint
{
    u8 pad_00[0x70];
    s32 m_nCollisionMode;                       // +0x70
    f32 pad_74;
    f32 m_flBounceAmount;                       // +0x78
    f32 m_flSlideAmount;                        // +0x7c
};

struct C_INIT_CreateInEpitrochoid
{
    u8 pad_00[0x80];
    s32 m_nComponent1;                          // +0x80
    s32 m_nComponent2;                          // +0x84
};

struct C_INIT_RemapCPtoVector
{
    u8 pad_00[0x78];
    s32 m_nCPInput;                             // +0x78
    u8 pad_7c[0x40];
    s32 m_nCPOutput;                            // +0xbc
};

struct C_INIT_VelocityFromCP
{
    u8 pad_00[0x78];
    s32 m_nCP0;                                 // +0x78
    s32 m_nCP1;                                 // +0x7c
    s32 m_nCP2;                                 // +0x80
};

struct C_INIT_InitialRepulsionVelocity
{
    u8 pad_00[0x118];
    s32 m_nControlPointNumber;                  // +0x118
    u8 m_bUseFlagA;                             // +0x11c
    u8 pad_11d[8];
    u8 m_bUseFlagB;                             // +0x125
};

struct CParticleOpCopyData
{
    u8 data[0x28];
};

struct CParticleOpInstance
{
    u8 pad_00[0x70];
    CParticleOpCopyData m_Params;               // +0x70
};

struct dxAABB6Words
{
    u32 w[6];
};

extern "C" void* g_pAllZiplineEntitiesEnumeratorVTable;
extern "C" void* g_pIPhysicsMotionControllerVTable;
extern "C" void* g_pDxGeomVTable;
extern "C" void* g_pDxConvexVTable;
extern "C" u8 g_ClientEntityListStorage[];
extern "C" Vector g_ParticleDefaultColor;
extern "C" s32 g_SweepSortAxis;

extern "C" void OperatorDeleteSized(void* ptr, u64 size);
extern "C" void dxConvex_Cleanup(dxGeom* geom);

// @decomp va=0x140aa4a10 symbol=dxSweepSpace_Client_getSizeInBytes status=cleaned name=dxSweepSpace_Client::getSizeInBytes subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 dxSweepSpace_Client_getSizeInBytes(void* self)
{
    (void)self;
    return 0x4180;
}

// @decomp va=0x140a0f820 symbol=AllZiplineEntitiesEnumerator_Client_vdtor status=cleaned name=AllZiplineEntitiesEnumerator_Client::`vector deleting destructor' subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* AllZiplineEntitiesEnumerator_Client_vdtor(AllZiplineEntitiesEnumerator* self, u32 flags)
{
    self->vtable = &g_pAllZiplineEntitiesEnumeratorVTable;
    if (flags & 1)
    {
        OperatorDeleteSized(self, 0x1010);
    }
    return self;
}

// @decomp va=0x140a6f040 symbol=IPhysicsMotionController_vdtor status=cleaned name=IPhysicsMotionController::`vector deleting destructor' subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* IPhysicsMotionController_vdtor(void** self, u32 flags)
{
    *self = &g_pIPhysicsMotionControllerVTable;
    if (flags & 1)
    {
        OperatorDeleteSized(self, 8);
    }
    return self;
}

// @decomp va=0x140aa6740 symbol=Client_BodyUnlock status=cleaned name=Client_BodyUnlock subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_BodyUnlock(dxBody* body)
{
    body->flags &= ~0x20u;
    for (dxJointNode* n = body->firstjoint; n != NULL; n = n->next)
    {
        if (n->body != NULL && (n->body->flags & 0x20u))
        {
            Client_BodyUnlock(n->body);
        }
    }
}

// @decomp va=0x140a89a70 symbol=C_PhysicsMotionController_WakeObjects status=cleaned name=C_PhysicsMotionController::WakeObjects subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsMotionController_WakeObjects(C_PhysicsMotionController* self)
{
    for (s32 i = 0; i < self->m_nObjectCount; i++)
    {
        self->m_pObjects[i]->Wake();
    }
}

// @decomp va=0x140a0f7c0 symbol=AllZiplineEntitiesEnumerator_Client_EnumEntity status=cleaned name=AllZiplineEntitiesEnumerator_Client::EnumEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 AllZiplineEntitiesEnumerator_Client_EnumEntity(
    AllZiplineEntitiesEnumerator* self,
    IHandleEntity* pHandleEntity)
{
    u32 handle = pHandleEntity->m_RefEHandle;
    IClientUnknown* pUnk = ((IClientEntityList*)g_ClientEntityListStorage)->LookupEntityByNetworkIndex(&handle);
    if (pUnk)
    {
        void* pEnt = pUnk->GetBaseEntity();
        if (pEnt)
        {
            self->m_Entities[self->m_Count] = pEnt;
            self->m_Count++;
        }
    }
    return 0;
}

// @decomp va=0x140a70050 symbol=dxGeomPlaceholder_Client_sdtor status=cleaned name=dxGeomPlaceholder_Client::`scalar deleting destructor' subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* dxGeomPlaceholder_Client_sdtor(dxGeom* self, u32 flags)
{
    *(void**)self = &g_pDxGeomVTable;
    if (self->parent_space)
    {
        self->parent_space->remove(self);
    }
    if (self->posr)
    {
        OperatorDeleteSized(self->posr, 0xa0);
    }
    if (flags & 1)
    {
        OperatorDeleteSized(self, 0x2e90);
    }
    return self;
}

// @decomp va=0x140a81b30 symbol=dxPlane_Client_vdtor status=cleaned name=dxPlane_Client::`vector deleting destructor' subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* dxPlane_Client_vdtor(dxGeom* self, u32 flags)
{
    *(void**)self = &g_pDxGeomVTable;
    if (self->parent_space)
    {
        self->parent_space->remove(self);
    }
    if (self->posr)
    {
        OperatorDeleteSized(self->posr, 0xa0);
    }
    if (flags & 1)
    {
        OperatorDeleteSized(self, 0x2ea0);
    }
    return self;
}

// @decomp va=0x140a8f250 symbol=dxConvex_Client_vdtor status=cleaned name=dxConvex_Client::`vector deleting destructor' subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* dxConvex_Client_vdtor(dxGeom* self, u32 flags)
{
    *(void**)self = &g_pDxConvexVTable;
    dxConvex_Cleanup(self);
    *(void**)self = &g_pDxGeomVTable;
    if (self->parent_space)
    {
        self->parent_space->remove(self);
    }
    if (self->posr)
    {
        OperatorDeleteSized(self->posr, 0xa0);
    }
    if (flags & 1)
    {
        OperatorDeleteSized(self, 0x2ef0);
    }
    return self;
}

// @decomp va=0x140a89290 symbol=C_PhysicsObject_EnableMotion status=cleaned name=C_PhysicsObject::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_EnableMotion(C_PhysicsObject* self, u8 enable)
{
    self->m_bAsleep = enable;
    if (enable)
    {
        self->Wake();
    }
    else
    {
        self->Sleep();
    }
}

// @decomp va=0x140a892e0 symbol=C_PhysicsObject_GetDamping status=cleaned name=C_PhysicsObject::vfunc_30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_GetDamping(C_PhysicsObject* self, f32* speed, f32* rot)
{
    if (speed)
        *speed = self->m_flSpeedDamping;
    if (rot)
        *rot = self->m_flRotDamping;
}

// @decomp va=0x140a89660 symbol=C_PhysicsObject_vfunc_53 status=cleaned name=C_PhysicsObject::vfunc_53 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_vfunc_53(C_PhysicsObject* self)
{
    Vector pos;
    Vector vel;
    self->GetPosition(&pos);
    self->SetVelocityInstantaneous(&vel, &pos);
}

// @decomp va=0x140a89610 symbol=C_PhysicsObject_HasJoints status=cleaned name=C_PhysicsObject::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_PhysicsObject_HasJoints(C_PhysicsObject* self)
{
    s32 count = 0;
    for (dxJointNode* n = self->m_pBody->firstjoint; n != NULL; n = n->next)
    {
        count++;
    }
    return count != 0;
}

// @decomp va=0x140a6f9f0 symbol=dDOT_11 status=cleaned name=dDOT_11 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 dDOT_11(const f32* a, const f32* b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// @decomp va=0x140a6fa20 symbol=dDOT_14 status=cleaned name=dDOT_14 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 dDOT_14(const f32* a, const f32* b)
{
    return a[0] * b[0] + a[1] * b[4] + a[2] * b[8];
}

// @decomp va=0x140a6fa50 symbol=dDOT_41 status=cleaned name=dDOT_41 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 dDOT_41(const f32* a, const f32* b)
{
    return a[0] * b[0] + a[4] * b[1] + a[8] * b[2];
}

// @decomp va=0x140a6fa80 symbol=dDOT_44 status=cleaned name=dDOT_44 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 dDOT_44(const f32* a, const f32* b)
{
    return a[0] * b[0] + a[4] * b[4] + a[8] * b[8];
}

// @decomp va=0x140a8ef00 symbol=dxCopyAABB6 status=cleaned name=dxCopyAABB6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE dxAABB6Words* dxCopyAABB6(dxAABB6Words* dst, const dxAABB6Words* src)
{
    dst->w[0] = src->w[0];
    dst->w[1] = src->w[1];
    dst->w[2] = src->w[2];
    dst->w[3] = src->w[3];
    dst->w[4] = src->w[4];
    dst->w[5] = src->w[5];
    return dst;
}

// @decomp va=0x140aa3710 symbol=dxSweepCompareAxis status=cleaned name=dxSweepCompareAxis subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 dxSweepCompareAxis(const u32* const* a, const u32* const* b)
{
    s32 axis = g_SweepSortAxis;
    u32 va = (*a)[axis];
    u32 vb = (*b)[axis];
    if (va < vb)
        return -1;
    return (va > vb) ? 1 : 0;
}

// @decomp va=0x140abf9e0 symbol=C_INIT_InitFromParentKilled_GetWrittenAttributes status=cleaned name=C_INIT_InitFromParentKilled::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_InitFromParentKilled_GetWrittenAttributes(C_INIT_InitFromParentKilled* self)
{
    s32 attr = self->m_nAttribute;
    return (attr == -1) ? 0u : (1u << attr);
}

// @decomp va=0x140ab5640 symbol=C_INIT_RandomRotation_GetWrittenAttributes status=cleaned name=C_INIT_RandomRotation::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomRotation_GetWrittenAttributes(C_INIT_RandomRotation* self)
{
    return 1u << self->GetOutputAttribute();
}

// @decomp va=0x140ab3890 symbol=C_INIT_NormalOffset_InitParams status=cleaned name=C_INIT_NormalOffset::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_NormalOffset_InitParams(C_INIT_NormalOffset* self)
{
    s32 v = self->m_nControlPointNumber;
    if (v > 63)
        v = 63;
    self->m_nControlPointNumber = (v > 0) ? v : 0;
}

// @decomp va=0x140ab4470 symbol=C_INIT_InitialVelocityNoise_InitParams status=cleaned name=C_INIT_InitialVelocityNoise::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_InitialVelocityNoise_InitParams(C_INIT_InitialVelocityNoise* self)
{
    s32 v = self->m_nControlPointNumber;
    if (v > 63)
        v = 63;
    self->m_nControlPointNumber = (v > 0) ? v : 0;
}

// @decomp va=0x140ab5270 symbol=C_INIT_RandomVectorComponent_InitParams status=cleaned name=C_INIT_RandomVectorComponent::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomVectorComponent_InitParams(C_INIT_RandomVectorComponent* self)
{
    self->m_nComponent = Clamp(self->m_nComponent, 0, 2);
}

// @decomp va=0x140ab5c50 symbol=C_INIT_RandomColor_GetDefaultColor status=cleaned name=C_INIT_RandomColor::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomColor_GetDefaultColor(void* self, void* unused, Vector* outColor)
{
    (void)self;
    (void)unused;
    outColor->x = g_ParticleDefaultColor.x;
    outColor->y = g_ParticleDefaultColor.y;
    outColor->z = g_ParticleDefaultColor.z;
}

// @decomp va=0x140aac7c0 symbol=CParticleOperatorDefinition_CopyParams status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CParticleOperatorDefinition_CopyParams(
    void* self,
    CParticleOpInstance* dst,
    const CParticleOpCopyData* src)
{
    (void)self;
    dst->m_Params = *src;
}

// @decomp va=0x140ab00c0 symbol=C_INIT_CreateInEpitrochoid_GetControlPointMask status=cleaned name=C_INIT_CreateInEpitrochoid::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_CreateInEpitrochoid_GetControlPointMask(C_INIT_CreateInEpitrochoid* self)
{
    return (1ULL << self->m_nComponent1) | (1ULL << self->m_nComponent2);
}

// @decomp va=0x140abbde0 symbol=C_INIT_RemapCPtoVector_GetControlPointMask status=cleaned name=C_INIT_RemapCPtoVector::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_RemapCPtoVector_GetControlPointMask(C_INIT_RemapCPtoVector* self)
{
    u64 mask = 1ULL << self->m_nCPInput;
    if (self->m_nCPOutput != -1)
    {
        mask |= (1ULL << self->m_nCPOutput);
    }
    return mask;
}

// @decomp va=0x140ab9300 symbol=C_INIT_VelocityFromCP_GetControlPointMask status=cleaned name=C_INIT_VelocityFromCP::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_VelocityFromCP_GetControlPointMask(C_INIT_VelocityFromCP* self)
{
    u64 mask = 1ULL << self->m_nCP0;
    if (self->m_nCP1 != -1)
    {
        mask |= (1ULL << self->m_nCP1);
    }
    if (self->m_nCP2 != -1)
    {
        mask |= (1ULL << self->m_nCP2);
    }
    return mask;
}

// @decomp va=0x140abae50 symbol=C_INIT_InitialRepulsionVelocity_GetControlPointMask_140ABAE50 status=cleaned name=C_INIT_InitialRepulsionVelocity::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_InitialRepulsionVelocity_GetControlPointMask_140ABAE50(C_INIT_InitialRepulsionVelocity* self)
{
    if (!self->m_bUseFlagA && self->m_bUseFlagB)
    {
        s32 cp = self->m_nControlPointNumber;
        return (1ULL << cp) | (1ULL << (cp + 1));
    }
    return 0;
}
