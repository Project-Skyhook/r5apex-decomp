// Shared ODE physics collision, geometry, and rigid-body math operations.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>

struct CMatrix3x4_SPO
{
    f32 m[3][4];
};

struct CMatrix3x3_SPO
{
    f32 m[3][3];
};

struct dxBody_SPO
{
    u8 pad_00[0x40];
    u32 flags;              // +0x40
    u8 pad_44[0x0c];
    s32 f50;                // +0x50
    u8 pad_54[0x0c];
    f32 R[12];              // +0x60..+0x8f
    Vector pos;             // +0x90
    u8 pad_9c[0x34];
    struct dxGeom_SPO** geoms; // +0xd0
    s32 numGeoms;           // +0xd8
    u8 pad_dc[0x10];
    f32 f_ec;               // +0xec
    u8 pad_f0[0xc0];
    Vector lvel;            // +0x1b0
    f32 lvel_pad;           // +0x1bc
    Vector avel;            // +0x1c0
    f32 avel_pad;           // +0x1cc
    Vector facc;            // +0x1d0
    f32 facc_pad;           // +0x1dc
    Vector tacc;            // +0x1e0
    f32 tacc_pad;           // +0x1ec
};

struct dxGeomTransformObj_SPO
{
    u8 pad_00[0x50];
    f32 R_local[12];        // +0x50
    Vector pos_local;       // +0x80
    u32 pad_8c;
    f32* R_world;           // +0x90
    f32* pos_world;         // +0x98
};

struct dxGeom_SPO
{
    void* vtbl;             // +0x00
    u8 pad_08[0x08];
    s32 type;               // +0x10
    s32 sweep_id;           // +0x14
    u32 pad_18;             // +0x18
    u32 pad_1c;             // +0x1c
    dxGeom_SPO* next;       // +0x20
    dxGeom_SPO** tome;      // +0x28
    void* parent_space;     // +0x30
    u32 gflags;             // +0x38
    f32 aabb[6];            // +0x3c..+0x50
    u32 pad_54;
    u64 f58;                // +0x58
    u64 f60;                // +0x60
    u32 f68;                // +0x68
    u32 pad_6c;
    dxBody_SPO* body;       // +0x70
    f32* R;                 // +0x78
    f32* pos;               // +0x80
    f32* posr_alt;          // +0x88
    u8 pad_90[0x30];
    dxGeomTransformObj_SPO* obj; // +0xc0
    u8 pad_c8[0x2dc8];
    s32 count;              // +0x2e90 (space) / p[0] (plane)
    u32 pad_2e94;
    dxGeom_SPO* first;      // +0x2e98
    u64 pad_2ea0;
    void* current_geom;     // +0x2ea8
};

struct dxPlaneGeom_SPO
{
    u8 pad_00[0x2e90];
    f32 p[4];               // +0x2e90: normal[0..2], d (+0x2e9c)
};

struct C_PhysicsObject_SPO
{
    void* vtbl;             // +0x00
    dxBody_SPO* m_pBody;    // +0x08
    u8 pad_10[0x10];
    u16 m_nContents;        // +0x20
    u16 m_nMaterialIndex;   // +0x22
    u8 pad_24[0x6c];
    f32 m_flSpeedDamping;   // +0x90
    f32 m_flRotDamping;     // +0x94
};

struct dxRayCopySrc_SPO
{
    Vector v00;
    u32 f0c;
    u64 f10;
    u32 f18;
    u32 pad_1c;
    u64 f20;
    u32 f28;
    u32 pad_2c;
    u64 f30;
    u32 f38;
};

struct dxRayCopyDst_SPO
{
    u8 pad_00[0x2e90];
    Vector v2e90;
    u8 pad_2e9c[0x0c];
    u32 f2ea8;
    u32 pad_2eac;
    u64 f2eb0;
    u8 pad_2eb8[0x08];
    u32 f2ec0;
    u32 pad_2ec4;
    u64 f2ec8;
    u32 f2ed0;
    u32 pad_2ed4;
    u64 f2ed8;
    u32 f2ee0;
};

struct dContactGeom_SPO
{
    f32 pos[4];             // +0x00
    f32 normal[4];          // +0x10
    f32 depth;              // +0x20
};

struct BoxAxis_SPO
{
    Vector axis;
    f32 halfExtent;
};

struct BoxDesc_SPO
{
    BoxAxis_SPO axes[3];    // +0x00..+0x2f
    Vector center;          // +0x30..+0x3b
};

struct BoxFaceOut_SPO
{
    s32 count;              // +0x00
    Vector verts[4];        // +0x04..+0x33
};

struct CylCapTest_SPO
{
    u8 pad_00[0x18];
    const f32* pos;         // +0x18
    const f32* R;           // +0x20
    u8 pad_28[0x08];
    f32 radiusSq;           // +0x30
    u8 pad_34[0x0c];
    f32 planeD;             // +0x40
    u8 pad_44[0x28];
    Vector planeNormal;     // +0x6c..+0x77
};

struct ConvexPlane_SPO
{
    f32 normal[3];          // +0x00
    f32 dist;               // +0x0c
    u32 pad_10;             // +0x10
};

struct ConvexHull_SPO
{
    u8 pad_00[0x08];
    s32 planeCount;         // +0x08
    u8 pad_0c[0x28];
    ConvexPlane_SPO planes[1]; // +0x34
};

struct SupportMesh_SPO
{
    s32 vertCount;          // +0x00
    u8 pad_04[0x14];
    const Vector* verts;    // +0x18
};

struct JointNode_SPO
{
    u8 pad_00[0x20];
    s32 tag;                // +0x20
    u8 pad_24[0x0c];
    u32 flags;              // +0x30
    u8 pad_34[0x0c];
    void* body0;            // +0x40
    u8 pad_48[0x10];
    void* body1;            // +0x58
    u8 pad_60[0x110];       // total stride 0x150 from +0x20 -> 0x170? wait stride 0x150
};

struct JointSlot_SPO
{
    s32 tag;                // +0x00 (base+0x20)
    u32 pad_04[3];
    u32 flags;              // +0x10 (base+0x30)
    u32 pad_14[3];
    void* body0;            // +0x20 (base+0x40)
    u64 pad_28[2];
    void* body1;            // +0x38 (base+0x58)
    u8 pad_40[0x110];       // total size 0x150
};

struct JointGroup_SPO
{
    u8 pad_00[0x20];
    JointSlot_SPO slots[1]; // +0x20
};

extern "C" Vector g_vecZero_SPO;
extern "C" CMatrix3x3_SPO g_matIdentity3x3_SPO;

extern "C" void AngleMatrix_SPO(const Vector* angles, CMatrix3x4_SPO* mat);
extern "C" void dBodySetRotation_SPO(void* body, const f32* R, bool bUpdate);
extern "C" void dBodySetPosition_SPO(void* body, f32 x, f32 y, f32 z, bool bFlag1, bool bFlag2);
extern "C" void dGeomMoved_SPO(dxGeom_SPO* g);

// @decomp va=0x140a888b0 symbol=PhysBody_SetPosAngles_140a888b0 status=cleaned name=sub_140a888b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PhysBody_SetPosAngles_140a888b0(void* pBody, const Vector* pPos, const Vector* pAngles, bool bFlag1, bool bFlag2)
{
    CMatrix3x4_SPO mat;
    AngleMatrix_SPO(pAngles, &mat);
    f32 R[12];
    R[0] = mat.m[0][0];
    R[1] = mat.m[0][1];
    R[2] = mat.m[0][2];
    R[4] = mat.m[1][0];
    R[5] = mat.m[1][1];
    R[6] = mat.m[1][2];
    R[8] = mat.m[2][0];
    R[9] = mat.m[2][1];
    R[10] = mat.m[2][2];
    dBodySetRotation_SPO(pBody, R, bFlag2);
    dBodySetPosition_SPO(pBody, pPos->x, pPos->y, pPos->z, bFlag1, bFlag2);
}

// @decomp va=0x140a89ac0 symbol=dxRay_CopyParams_140a89ac0 status=cleaned name=sub_140a89ac0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE dxRayCopyDst_SPO* dxRay_CopyParams_140a89ac0(dxRayCopyDst_SPO* dst, const dxRayCopySrc_SPO* src)
{
    f32 x = src->v00.x;
    f32 y = src->v00.y;
    f32 z = src->v00.z;
    dst->v2e90.x = x;
    dst->v2e90.y = y;
    dst->v2e90.z = z;
    dst->f2ea8 = src->f0c;
    dst->f2eb0 = src->f10;
    dst->f2ec0 = src->f18;
    dst->f2ec8 = src->f20;
    dst->f2ed0 = src->f28;
    dst->f2ed8 = src->f30;
    dst->f2ee0 = src->f38;
    return dst;
}

// @decomp va=0x140a6fcf0 symbol=dMULTIPLY0_333_140a6fcf0 status=cleaned name=dMULTIPLY0_333 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void dMULTIPLY0_333_140a6fcf0(f32* __restrict A, const f32* __restrict B, const f32* __restrict C)
{
    A[0] = B[0] * C[0] + B[1] * C[4] + B[2] * C[8];
    A[1] = B[0] * C[1] + B[1] * C[5] + B[2] * C[9];
    A[2] = B[0] * C[2] + B[1] * C[6] + B[2] * C[10];

    A[4] = B[4] * C[0] + B[5] * C[4] + B[6] * C[8];
    A[5] = B[4] * C[1] + B[5] * C[5] + B[6] * C[9];
    A[6] = B[4] * C[2] + B[5] * C[6] + B[6] * C[10];

    A[8] = B[8] * C[0] + B[9] * C[4] + B[10] * C[8];
    A[9] = B[8] * C[1] + B[9] * C[5] + B[10] * C[9];
    A[10] = B[8] * C[2] + B[9] * C[6] + B[10] * C[10];
}









// @decomp va=0x140aa6450 symbol=dBodyAddForceAtPos_140aa6450 status=cleaned name=sub_140aa6450 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void dBodyAddForceAtPos_140aa6450(dxBody_SPO* b, f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz)
{
    b->f_ec = 1.0f;
    b->facc.x += fx;
    b->facc.y += fy;
    b->facc.z += fz;
    f32 qx = px - b->pos.x;
    f32 qy = py - b->pos.y;
    f32 qz = pz - b->pos.z;
    b->tacc.x += qy * fz - qz * fy;
    b->tacc.y += qz * fx - qx * fz;
    b->tacc.z += qx * fy - qy * fx;
}




















// @decomp va=0x140a6f190 symbol=C_PhysicsObject_GetInertia_140a6f190 status=cleaned name=C_PhysicsObject::vfunc_28 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* C_PhysicsObject_GetInertia_140a6f190(C_PhysicsObject_SPO* self, Vector* out)
{
    out->x = 1.0f;
    out->y = 1.0f;
    out->z = 1.0f;
    return out;
}

// @decomp va=0x140a89640 symbol=C_PhysicsObject_LocalToWorld_140a89640 status=cleaned name=C_PhysicsObject::vfunc_52 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_LocalToWorld_140a89640(C_PhysicsObject_SPO* self, const Vector* localPos, const Vector* unused, Vector* worldPos)
{
    worldPos->x = localPos->x;
    worldPos->y = localPos->y;
    worldPos->z = localPos->z;
}

// @decomp va=0x140a6f170 symbol=C_PhysicsObject_IsAsleep_140a6f170 status=cleaned name=C_PhysicsObject::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_PhysicsObject_IsAsleep_140a6f170(C_PhysicsObject_SPO* self)
{
    return (self->m_pBody->flags >> 2) & 1;
}

// @decomp va=0x140a6f990 symbol=C_PhysicsObject_SetContents_140a6f990 status=cleaned name=C_PhysicsObject::vfunc_17 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_SetContents_140a6f990(C_PhysicsObject_SPO* self, u16 contents)
{
    self->m_nContents = contents;
}

// @decomp va=0x140a6f9a0 symbol=C_PhysicsObject_SetMaterialIndex_140a6f9a0 status=cleaned name=C_PhysicsObject::vfunc_19 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_SetMaterialIndex_140a6f9a0(C_PhysicsObject_SPO* self, u16 matIdx)
{
    self->m_nMaterialIndex = matIdx;
}

// =========================================================================
// Clean ODE, Sweep-Space, Ring-Buffer, and Physics Support Batch
// =========================================================================

struct SweepGlobal_SPO
{
    u8 pad_00[0x3e818];
    s32 m_nUsed;              // +0x3e818
    u16 m_nFreeHead;          // +0x3e81c
    u16 m_FreeList[0x400];    // +0x3e81e
    u8 pad_3f01e[2];
    u64 m_ActivePtrs[0x400];  // +0x3f020
    u8 m_SubTable[0x2580];    // +0x41020
};

struct SweepSlotEntry_SPO
{
    u8 pad_00[0x10];
    u16 m_nNext;
    u8 pad_12[6]; // stride 8 inside table
};

struct SweepBucket_SPO
{
    void* m_pPrev;    // +0x00
    void* m_pNext;    // +0x08
    s32 m_nId;        // +0x10
    u8 pad_14[0xa4];  // stride 0xb8
};

struct SweepTable_SPO
{
    s32 m_nCount;                 // +0x00
    u8 pad_04[0x0c];
    u8 m_Links[0x2570];           // +0x10 (stride 8)
    u16 m_nHead0;                 // +0x2580
    u8 pad_2582[2];
    u16 m_nHead1;                 // +0x2584
    u8 pad_2586[2];
    s32 m_nActive;                // +0x2588
    u8 m_ClearBuf[0x800];         // +0x258c
    u8 pad_2d8c[0x15c];
    SweepBucket_SPO m_Buckets[0x400]; // +0x2ee8
};

extern "C" SweepGlobal_SPO* g_pSweepGlobal_SPO;
extern "C" u32 g_uSweepTagA_SPO;
extern "C" u32 g_uSweepTagB_SPO;
extern "C" void SweepTable_InsertBatch_SPO(void* sub, void** items, s32 count);

// @decomp va=0x140aa3660 symbol=SweepTable_Reset_140aa3660 status=cleaned name=sub_140aa3660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SweepTable_Reset_140aa3660(SweepTable_SPO* self)
{
    self->m_nCount = 0;
    memset(self->m_ClearBuf, 0, 0x800);
    self->m_nActive = 0;
    self->m_nHead1 = 1;
    for (s32 i = 1; i < 0x4af; ++i)
        *(u16*)(self->m_Links + (s64)(i - 1) * 8) = (u16)(i + 1);
    self->m_nHead0 = 0;
    for (s32 i = 0; i < 0x400; ++i)
    {
        self->m_Buckets[i].m_pNext = nullptr;
        self->m_Buckets[i].m_pPrev = nullptr;
        self->m_Buckets[i].m_nId = -1;
    }
    g_uSweepTagA_SPO = 0x368bdc0fu;
    g_uSweepTagB_SPO = 0xc97423f0u;
}

struct ODEWorld_SPO
{
    u8 pad_00[0x38];
    struct ODEBodyFull_SPO* m_pFirstBody; // +0x38
    s32 m_nActiveBodies;                  // +0x40
    s32 pad_44;
    s32 m_nLockCount;                     // +0x48
};

struct ODEBodyFull_SPO
{
    ODEWorld_SPO* m_pWorld;       // +0x00
    u8 pad_08[0x20];
    ODEBodyFull_SPO* m_pPrev;     // +0x28
    u8 pad_30[0x08];
    u64 m_u38;                    // +0x38
    u32 m_nFlags;                 // +0x40
    u8 pad_44[0x7c];
    ODEBodyFull_SPO* m_pNext;     // +0xc0
    u8 pad_c8[0x24];
    f32 m_flWakeVal;              // +0xec
    u8 pad_f0[0xc0];
    u32 m_u1b0; u64 m_u1b4;       // +0x1b0..+0x1bb
    u32 pad_1bc;
    u32 m_u1c0; u64 m_u1c4;       // +0x1c0..+0x1cb
    u8 pad_1cc[0x54];
    u32 m_u220; u64 m_u224;       // +0x220..+0x22b
    u32 pad_22c;
    u32 m_u230; u64 m_u234;       // +0x230..+0x23b
};

struct PhysWorldHolder_SPO
{
    u8 pad_00[0x10];
    ODEWorld_SPO* m_pStaticWorld;
};

extern "C" PhysWorldHolder_SPO* g_pPhysWorldHolder_SPO;
extern "C" void ODEBody_EnableInternal_SPO(ODEBodyFull_SPO* body);
extern "C" void ODEBody_DisableInternal_SPO(ODEBodyFull_SPO* body);

struct RingQueue_SPO
{
    u64 pad_00;
    volatile s64 m_nHead; // +0x08
    u32* m_pBuf;          // +0x10
};

template <u32 PadAdd, u32 BitShift, u32 RetOff>
static __forceinline u8* RingQueue_Alloc_Impl_SPO(RingQueue_SPO* self, u8** pOutHdr, u32 nBytes)
{
    u64 words = ((u64)nBytes + PadAdd) >> 2;
    u32 step = (u32)words + 1u;
    u64 old = (u64)_InterlockedExchangeAdd64(&self->m_nHead, (s64)step);
    u32 idx = (u32)old & 0x1ffu;
    while ((u32)words != 0)
    {
        u32 end = ((u32)old + step) & 0x1ffu;
        if (end == 0 || end >= idx)
            break;
        self->m_pBuf[idx] = ((u32)words << 16) | 1u;
        old = (u64)_InterlockedExchangeAdd64(&self->m_nHead, (s64)step);
        idx = (u32)old & 0x1ffu;
    }
    self->m_pBuf[idx] = ((u32)words << 16) | (1u << BitShift);
    u8* base = (u8*)&self->m_pBuf[idx + 1];
    *pOutHdr = base;
    return base + RetOff;
}

struct IAttrMaskObj_SPO
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0;
    virtual u32 GetRawMask() = 0; // +0x38
};

struct IPhysTunnelEnt_SPO
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual u8* GetBaseEnt() = 0; // +0x30
};

struct CTraceFilterPhysTunnel_SPO
{
    u8 pad_00[0x10];
    void* m_pIgnore;   // +0x10
    void* m_pPassEnt;  // +0x18
    s32 m_nCollGroup;  // +0x20
};

extern "C" bool StandardTraceFilter_SPO(void* pEnt, void* pIgnore, void* pPass, s32 nMask, s32 nCollGroup);

struct AudioSlot_SPO
{
    u8 pad_00[0x10];
    void* m_pData;   // +0x10
    u64 pad_18;
    u32 m_nCount;    // +0x20
    u16 pad_24;
    u16 m_nState;    // +0x26
}; // stride 0x28

struct AudioAccumPair_SPO
{
    s32 a;
    s32 b;
};

struct AudioMgr_SPO
{
    u8 pad_00[0x40];
    void (*m_pfnFetch)(void* pData, u32 nCount, AudioAccumPair_SPO* pOut); // +0x40
    u8 pad_48[0x38];
    AudioSlot_SPO* m_pSlots;       // +0x80
    AudioAccumPair_SPO* m_pTotals; // +0x88
    u8 pad_90[0x20];
    s32 m_nParamB0;                // +0xb0
};

extern "C" void AudioMgr_ProcessSlots_SPO(AudioMgr_SPO* self, u16* indices, s32 param, void* ctx);

// @decomp va=0x140aa8150 symbol=AudioMgr_CollectActive_140aa8150 status=cleaned name=sub_140aa8150 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AudioMgr_CollectActive_140aa8150(AudioMgr_SPO* self, void* ctx)
{
    u16 indices[0x80];
    memset(indices, 0, sizeof(indices));
    u32 count = 0;
    for (u16 i = 0; i < 0x80; ++i)
    {
        if (self->m_pSlots[i].m_nState != 0)
            indices[count++] = i;
    }
    AudioMgr_ProcessSlots_SPO(self, indices, self->m_nParamB0, ctx);
}

struct JobBuf_SPO
{
    u8 pad_00[0x08];
    u8* m_pBase;   // +0x08
    u32 m_nWrite;  // +0x10
    u32 m_nRead;   // +0x14
};

struct JobItem40_SPO
{
    void (*m_pfn)(void*, void*, s32, void*);
    void* m_pObj;
    void* m_pArg2;
    s32 m_nArg3;
    u32 m_nPad;
    void* m_pArg4;
};

struct JobItem24_SPO
{
    void* m_pfn;
    void* m_pObj;
    void* m_pArg2;
};

extern "C" void* g_pAudioJobObj_SPO;
extern "C" JobBuf_SPO* (*g_pfnAllocJob_SPO)(void* execFn, s32 size, s32 align);
extern "C" void (*g_pfnCommitJob_SPO)(s32 size);
extern "C" void JobExec_aa89f0_SPO(JobBuf_SPO* buf);
extern "C" void JobTarget_aa81e0_SPO();
extern "C" void JobExec_1e9c20_SPO();
extern "C" void JobTarget_aa8150_SPO();

extern "C" void* g_pDefaultGeom_SPO;
extern "C" s32 CollidePair_a80e50_SPO(void* g1, void* g2, void* a3, void* contactsBuf);
extern "C" void ApplyContacts_a8d330_SPO(void* world, void* g1, void* g2, void* hdrBuf, s32 nContacts);

// @decomp va=0x140a83f60 symbol=PhysWorld_CollidePair_140a83f60 status=cleaned name=sub_140a83f60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PhysWorld_CollidePair_140a83f60(void* world, void* g1, u8* g2)
{
    u8 hdrBuf[0x30];
    u8 contactsBuf[0xad0];
    s32 n = CollidePair_a80e50_SPO(g1, g2, g2, contactsBuf);
    if (n > 0)
        ApplyContacts_a8d330_SPO(world, g1, *(void**)(g2 + 0x70) ? (void*)g2 : g_pDefaultGeom_SPO, hdrBuf, n);
}

struct ContactBatchEntry_SPO
{
    void* m_pObj;    // +0x00 (at +0x08 from batch)
    s32 m_nResult;   // +0x08 (at +0x10 from batch)
    u32 pad_0c;
    u8 m_Data[0x240]; // +0x10 (at +0x18 from batch)
}; // stride 0x250

struct ContactBatch_SPO
{
    s32 m_nCount;
    u32 pad_04;
    ContactBatchEntry_SPO m_Entries[1];
};

extern "C" s32 ContactSolve_a8be10_SPO(void* obj, void* data);

struct IParticleTrace_SPO
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0; virtual void vb() = 0;
    virtual void InitTrace(void* buf, s64 count) = 0; // +0x60
};

struct ParticleMgrHolder_SPO
{
    u8 pad_00[0x1a0];
    IParticleTrace_SPO* m_pTrace;
};

extern "C" ParticleMgrHolder_SPO* g_pParticleMgr_SPO;

extern "C" void PhysStep1_aa0470_SPO(void* self, void* a2, u32 a3);
extern "C" void PhysStep2_aa1e10_SPO(void* self);
extern "C" void PhysStep3_aa2150_SPO(void* self);

// @decomp va=0x140a85260 symbol=PhysStep_Run3_140a85260 status=cleaned name=sub_140a85260 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PhysStep_Run3_140a85260(u8* self, void* a2)
{
    PhysStep1_aa0470_SPO(self, a2, *(u32*)(self + 0x20));
    PhysStep2_aa1e10_SPO(self);
    PhysStep3_aa2150_SPO(self);
}

struct SettingsFieldEntry_SPO
{
    u16 m_nType;     // +0x00
    u16 pad_02;
    u32 m_nPacked;   // +0x04 (low 24 = offset, high 8 = array desc idx)
};

struct SettingsArrayDesc_SPO
{
    u8 pad_00[0x2c];
    u32 m_nFixedCount; // +0x2c
    u8 pad_30[0x18];   // stride 0x48
};

struct SettingsSchema_SPO
{
    u8 pad_00[0x40];
    SettingsArrayDesc_SPO* m_pArrays; // +0x40
};

extern "C" SettingsFieldEntry_SPO* Settings_FindField_SPO(SettingsSchema_SPO* schema, const char* name);

struct AssetHashEntry_SPO
{
    u64 m_nKey;
    u64 pad_08;
    u8* m_pValue;
    u64 pad_18;
}; // stride 0x20

struct AssetHashTable_SPO
{
    u8 pad_00[0x1000];
    AssetHashEntry_SPO m_Entries[0x40000];
};

extern "C" AssetHashTable_SPO g_AssetHashTable_SPO;

// @decomp va=0x140fb3b40 symbol=AssetHash_LookupVal8_140fb3b40 status=cleaned name=sub_140fb3b40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64* AssetHash_LookupVal8_140fb3b40(u64* out, u64 key)
{
    u32 idx = (u32)key & 0x3ffffu;
    u8* val;
    for (;;)
    {
        u64 k = g_AssetHashTable_SPO.m_Entries[idx].m_nKey;
        if (k == key)
        {
            val = g_AssetHashTable_SPO.m_Entries[idx].m_pValue;
            break;
        }
        if (k == 0)
        {
            val = nullptr;
            break;
        }
        idx = (idx + 1u) & 0x3ffffu;
    }
    *out = *(u64*)(val + 8);
    return out;
}

struct SvEntInfo_SPO
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0c[0x24];
}; // stride 0x30

extern "C" SvEntInfo_SPO g_SvEntList_SPO[];

struct PlacementVec_SPO
{
    u32* m_pData;
    u8 pad_08[0x10];
    s32 m_nSize; // +0x18
};

extern "C" PlacementVec_SPO g_PlacementVec_SPO;
extern "C" void BaseEnt_UpdateOnRemove_SPO(void* self);
extern "C" s32 PlacementVec_Find_SPO(PlacementVec_SPO* vec, const u32* pHandle);
extern "C" void BaseEnt_Spawn_SPO(void* self);
extern "C" void Coll_SetSolid0_SPO(void* coll, s32 solid);
extern "C" void PlacementHelper_Register_SPO(void* unused, void* self);

extern "C" void TraceInit_258cd0_SPO(void* tr, void* a, void* b, u32 mask);
extern "C" void TraceSetup_2dc940_SPO(void* ctx, void* tr, s32 zero);
extern "C" void TraceRun_220070_SPO(void* ctx, void* filter);



// ============================================================================
// Batch 1B: Physics Sweep Reset & Shared Combat Integer Singletons
// ============================================================================

struct EntInfo_Cl_P1
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad_0c[0x14];    // stride 0x20
};

struct EntInfo_Sv_P1
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad_0c[0x24];    // stride 0x30
};

extern "C" EntInfo_Cl_P1 g_ClEntList_P1[0x10000];
extern "C" EntInfo_Sv_P1 g_SvEntList_P1[0x10000];

static DECOMP_FORCEINLINE u8* ResolveClEHandle_P1(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_ClEntList_P1[(u16)h].m_SerialNumber == (h >> 16))
            return g_ClEntList_P1[(u16)h].m_pEntity;
    }
    return nullptr;
}

static DECOMP_FORCEINLINE u8* ResolveSvEHandle_P1(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_SvEntList_P1[(u16)h].m_SerialNumber == (h >> 16))
            return g_SvEntList_P1[(u16)h].m_pEntity;
    }
    return nullptr;
}

// --- 0x140aa2ec0 (258B): Global physics sweep table reset ---
struct SweepNode_P1
{
    u16 m_nNext;
    u8 pad_02[6];
};

struct SweepObj_P1
{
    u8 pad_00[0x10];
    u64 m_pA;
    u64 m_pB;
    s32 m_nId;
    u8 pad_24[0x94]; // total stride 0xb8
};

struct GlobalSweepState_P1
{
    u8 pad_00[0x3e818];
    s32 m_nCountA;          // +0x3e818 -> 0x165753f48
    u16 m_nHeadA;           // +0x3e81c -> 0x165753f4c
    u16 m_FreeA[0x400];     // +0x3e81e -> 0x165753f4e..0x16575474c
    u8 pad_3f01e[0x2002];
    s32 m_nCountB;          // +0x41020 -> 0x165756750
    u8 pad_41024[0xc];
    SweepNode_P1 m_Nodes[0x4b0]; // +0x41030 -> 0x165756760
    u16 m_nTailB;           // +0x435a0 -> 0x165758cd0
    u16 pad_435a2;
    u16 m_nHeadB;           // +0x435a4 -> 0x165758cd4
    u16 pad_435a6;
    s32 m_nCountC;          // +0x435a8 -> 0x165758cd8
    u8 m_HashBuf[0x800];    // +0x435ac -> 0x165758cdc
    u8 pad_43dac[0x14c];
    u8 m_ObjBase[0x2e000];  // +0x43ef8
};

extern "C" u8 g_GlobalSweepBase_P1[0x73000];
extern "C" u32 g_SweepSeedA_P1;
extern "C" u32 g_SweepSeedB_P1;
extern "C" u32 g_SweepInitFlag_P1;
extern "C" void* memset_119ffd0_P1(void* dst, s32 val, u64 len);

// --- 0x140a54e90 (93B): Cl predicted script timestamp setter ---
struct GlobalVars_P1
{
    u8 pad_00[0x28];
    u32 m_nCurTime; // +0x28
    u8 pad_2c[0x14];
    s32 m_nSimTick; // +0x40
};

struct ConVar_P1
{
    u8 pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

#define VTABLE_PAD_16_P1(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IEngineClient_P1
{
    VTABLE_PAD_16_P1(e0_) VTABLE_PAD_16_P1(e1_) VTABLE_PAD_16_P1(e2_) VTABLE_PAD_16_P1(e3_)
    VTABLE_PAD_16_P1(e4_) VTABLE_PAD_16_P1(e5_) VTABLE_PAD_16_P1(e6_) VTABLE_PAD_16_P1(e7_)
    VTABLE_PAD_16_P1(e8_) VTABLE_PAD_16_P1(e9_) VTABLE_PAD_16_P1(ea_) VTABLE_PAD_16_P1(eb_)
    VTABLE_PAD_16_P1(ec_) VTABLE_PAD_16_P1(ed_) VTABLE_PAD_16_P1(ee_)
    virtual void ef_0() = 0; virtual void ef_1() = 0; virtual void ef_2() = 0; virtual void ef_3() = 0;
    virtual void ef_4() = 0; virtual void ef_5() = 0; virtual void ef_6() = 0; virtual void ef_7() = 0;
    virtual void ef_8() = 0; virtual void ef_9() = 0; virtual void ef_a() = 0; virtual void ef_b() = 0;
    virtual void ef_c() = 0;
    virtual bool IsPlayingDemo() = 0; // +0x7e8 (slot 253)
};

extern "C" bool Weapon_IsPredicted_a386c0_P1(u8* self);
extern "C" void* g_pPredictionSystem_P1;
extern "C" GlobalVars_P1* g_pGlobals_Cl_P1;
extern "C" GlobalVars_P1* g_pGlobals_Sv_P1;
extern "C" IEngineClient_P1* g_pEngineClient_P1;
extern "C" void ScriptWarn_P1(const char* msg);
extern "C" void ScriptWarnFmt1_P1(const char* fmt, s32 a1, s32 a2);
extern "C" void ScriptWarnFmtVal_P1(const char* fmt, s32 val);

// @decomp va=0x140a54e90 symbol=Weapon_RecordPredTime_Cl_140a54e90 status=cleaned name=sub_140a54e90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_RecordPredTime_Cl_140a54e90(u8* self)
{
    if (Weapon_IsPredicted_a386c0_P1(self) && g_pPredictionSystem_P1)
    {
        *(u32*)(self + 0x155c) = g_pGlobals_Cl_P1->m_nCurTime;
        return;
    }
    if (!g_pEngineClient_P1->IsPlayingDemo())
        ScriptWarn_P1("Cannot be called from non-predicted client script.");
}

// --- 0x140faa670 (91B): Sv copy origin if dirty + tail-call ---
extern "C" void Ent_CalcAbsPosition_d00790_P1(u8* self);
extern "C" void BaseEnt_Think_bce560_P1(u8* self);

// --- 0x140a0f590 (87B): C_Zipline::vfunc_12 ---
struct IZiplineRender_P1
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual bool ShouldDraw(u8* ent) = 0; // +0x10
};

struct ZiplineRenderObj_P1
{
    void** vt;
};
extern "C" ZiplineRenderObj_P1 g_ZiplineRender_P1;

// --- 0x140a3c580 (87B): Cl weapon state bool setter ---
extern "C" void Weapon_StopBurstA_a3fa00_P1(u8* self);
extern "C" void Weapon_StopBurstB_a5df00_P1(u8* self);

// --- 0x1410310c0 (84B): CNPC_Titan::vfunc_351 ---
extern "C" void Titan_CleanupSub_f979e0_P1(u8* sub);
extern "C" void Ent_DestroyHandle_f9e990_P1(u8* ent);

// @decomp va=0x1410310c0 symbol=CNPC_Titan_Cleanup_1410310c0 status=cleaned name=CNPC_Titan::vfunc_351 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_Titan_Cleanup_1410310c0(u8* self)
{
    Titan_CleanupSub_f979e0_P1(self + 0x6ae8);
    u8* ent = ResolveSvEHandle_P1(*(const u32*)(self + 0x6ae0));
    Ent_DestroyHandle_f9e990_P1(ent);
}

// --- 0x14101dd30 (81B): Sv weapon ammo lookup ---
// --- 0x140faef70 (79B): shared_vfunc_faef70 ---
extern "C" void BaseEnt_UpdateOnRemove_cc5200_P1(u8* self);
extern "C" void Weapon_InitFromClass_faae10_P1(u8* self, s32 clsIdx, s32 mods);
extern "C" u8 g_ActiveList_27c9ed0_P1;
extern "C" void ActiveList_Add_1e97e0_P1(u8* list, u8** pEnt);

// @decomp va=0x140faef70 symbol=Projectile_PostRestore_Sv_140faef70 status=cleaned name=shared_vfunc_faef70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Projectile_PostRestore_Sv_140faef70(u8* self)
{
    BaseEnt_UpdateOnRemove_cc5200_P1(self);
    *(u8*)(self + 0x2388) = 0;
    Weapon_InitFromClass_faae10_P1(self, *(s32*)(self + 0x1200), *(s32*)(self + 0x120c));
    if (*(u8*)(self + 0x23e6))
    {
        u8* ent = self;
        ActiveList_Add_1e97e0_P1(&g_ActiveList_27c9ed0_P1, &ent);
    }
}

// --- 0x140a25f00 (76B): Cl owner vfunc + tail-call ---
extern "C" void Target_Notify_7d06c0_P1(void* obj, u8* self);

// --- 0x14102f9f0 (76B): Sv Titan target handle check ---
// --- 0x140a24870 (75B): ScriptMenu::vfunc_236 ---
struct MenuVec_P1
{
    void** m_pData; // +0x00
    u8 pad_08[0x10];
    s32 m_Size;     // +0x18
};

struct MenuSlot_P1
{
    u8 pad_00[0x28];
    MenuVec_P1* m_pVec; // +0x28 (total stride 0x30)
};

extern "C" void MenuVec_Grow_29f440_P1(MenuVec_P1* vec);

// --- 0x140a59a00 (75B): Cl prediction active check ---
extern "C" ConVar_P1* g_pConVarPred_P1;
extern "C" u8 g_bInPred_P1;
extern "C" u8 g_bFirstPred_P1;

// --- 0x1409e5b80 (74B): shared_vfunc_9e5b80 ---
extern "C" void BaseEnt_OnDataChanged_5f5fc0_P1(u8* self, s32 type);
extern "C" void Projectile_OnCreate_9e4590_P1(u8* ent, s32 a2, s32 a3);

// @decomp va=0x1409e5b80 symbol=C_Projectile_OnDataChanged_1409e5b80 status=cleaned name=shared_vfunc_9e5b80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Projectile_OnDataChanged_1409e5b80(u8* self, s32 type)
{
    BaseEnt_OnDataChanged_5f5fc0_P1(self, type);
    if (type == 1)
    {
        if (*(u8*)(self + 0x12e8))
            Projectile_OnCreate_9e4590_P1(self - 0x18, *(s32*)(self + 0x12ec), *(s32*)(self + 0x12f8));
        *(u8*)(self + 0x257a) = 1;
    }
}

// --- 0x140a41400 (73B): Cl release EHANDLE entity ---
extern "C" void Ent_Release_6207f0_P1(u8* ent);

// --- 0x140a5a880 (72B): Cl weapon ammo max ---
// --- 0x140a3b350 (71B): C_WeaponX::vfunc_27 ---
extern "C" void Ent_SetupBones_5eebc0_P1(u8* ent, u8* boneCache, s32 a3, void* a4, void* a5);

// --- 0x140a61780 (71B): Cl pro screen index switch ---
// --- 0x140fd2fc0 (71B): CZipline::vfunc_24 ---
struct IPhysEnvMgr_P1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void RegisterObj(bool flag, void* obj, s32 neg1, void* zero) = 0; // +0x40
    virtual void v9() = 0;
    virtual void* FindObj(s32 id) = 0; // +0x50
};

extern "C" IPhysEnvMgr_P1* g_pPhysEnvMgr_Sv_P1;

// --- 0x1409c8190 (69B): C_PredictedFirstPersonProxy::vfunc_209 ---
struct IRenderable_P1
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0;
    virtual void* GetModel() = 0; // +0x58
};

// --- 0x140a506d0 (68B) & 0x140a50720 (59B): Cl owner byte bit 3 check ---
// @decomp va=0x140a506d0 symbol=Weapon_IsOwnerBit3Guarded_Cl_140a506d0 status=cleaned name=sub_140a506d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsOwnerBit3Guarded_Cl_140a506d0(u8* self)
{
    if (!*(u8*)(self + 0x248c))
        return false;
    u8* owner = ResolveClEHandle_P1(*(const u32*)(self + 0x1300));
    if (!owner)
        return false;
    return ((*(u8*)(owner + 0x98)) >> 3) & 1u;
}

// @decomp va=0x140a50720 symbol=Weapon_IsOwnerBit3_Cl_140a50720 status=cleaned name=sub_140a50720 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsOwnerBit3_Cl_140a50720(u8* self)
{
    u8* owner = ResolveClEHandle_P1(*(const u32*)(self + 0x1300));
    if (!owner)
        return false;
    return ((*(u8*)(owner + 0x98)) >> 3) & 1u;
}

// --- 0x1409c91f0 (67B): C_GrappleHook::vfunc_103 ---
// @decomp va=0x1409c91f0 symbol=C_GrappleHook_IsOwnedBy_1409c91f0 status=cleaned name=C_GrappleHook::vfunc_103 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_GrappleHook_IsOwnedBy_1409c91f0(u8* self, u8* other)
{
    if (*(u8*)(self + 0x750) & 1u)
        return true;
    return other == ResolveClEHandle_P1(*(const u32*)(self + 0x43c));
}

// --- 0x140a5a830 (65B): Cl owner ammo array lookup ---
// @decomp va=0x140a5a830 symbol=Weapon_GetOwnerAmmo_Cl_140a5a830 status=cleaned name=sub_140a5a830 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetOwnerAmmo_Cl_140a5a830(u8* self)
{
    u8* owner = ResolveClEHandle_P1(*(const u32*)(self + 0x1300));
    u8* info = *(u8**)(self + 0x16b8);
    s64 ammoType = *(s32*)(info + 0x268);
    return *(s32*)(owner + ammoType * 4 + 0x1ec8);
}

// --- 0x1409e3fa0 (54B): shared_vfunc_9e3fa0 ---
extern "C" void BaseEnt_Think_84e930_P1(u8* self);

// --- 0x140a23d60 (52B): string compare < 0 ---
struct StrWrap_P1
{
    const char* m_pStr; // +0x00
    u64 pad_08;
    u64 pad_10;
    u64 m_nLen;         // +0x18
};

extern "C" s32 StrCmp_466d30_P1(const char* a, const char* b);

// @decomp va=0x140a23d60 symbol=ScriptMenu_StrLess_140a23d60 status=cleaned name=sub_140a23d60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ScriptMenu_StrLess_140a23d60(const StrWrap_P1* a, const StrWrap_P1* b)
{
    const char* sb = b->m_nLen == 0 ? "" : b->m_pStr;
    const char* sa = a->m_nLen == 0 ? "" : a->m_pStr;
    return (u32(StrCmp_466d30_P1(sa, sb)) >> 31) != 0;
}

// --- 0x1409ca9d0 (46B): clear dword + sub-call + tail vcall ---
extern "C" void ResetSub_898f30_P1(u8* sub);

// --- 0x1409f9c10 (45B): C_Turret::vfunc_26 ---
struct IModelInfo_P1
{
    virtual void v0() = 0; virtual void v1() = 0;
    virtual s32 GetModelIndex(const char* name) = 0; // +0x10
};

extern "C" const char* Ent_GetModelName_7dbd40_P1(u8* self);
extern "C" IModelInfo_P1* g_pModelInfo_Cl_P1;

// --- 0x140a4f6a0 (45B): 7-bool wrapper call ---
extern "C" void Weapon_FireInner_a4f230_P1(void* a1, void* a2, void* a3, void* a4,
    bool b5, bool b6, bool b7, bool b8, bool b9, bool b10, bool b11);

// --- 0x140fc4b80 (40B): CCrossbowBolt::vfunc_173 ---
extern "C" void BaseEnt_SetTransmit_b5d850_P1(u8* self, s32 a2, s32 a3, s32 a4, void* a5, bool flag);

// --- 0x141000170 (35B): CWeaponX::vfunc_40 ---
extern "C" void Weapon_NotifyRemove_141020da0(void* a1, u8** pSelf);

// --- 0x1409dfbf0 (34B): copy vec3 + set bool=1 ---
// @decomp va=0x1409dfbf0 symbol=Projectile_SetTargetPos_1409dfbf0 status=cleaned name=sub_1409dfbf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Projectile_SetTargetPos_1409dfbf0(u8* self, const u32* pos)
{
    *(u32*)(self + 0x2874) = pos[0];
    *(u32*)(self + 0x2878) = pos[1];
    *(u32*)(self + 0x287c) = pos[2];
    *(u8*)(self + 0x2880) = 1;
}

// --- 0x140a50c30 (32B): weapon energy cost setter ---
// @decomp va=0x140a50c30 symbol=Weapon_SetEnergyCost_Cl_140a50c30 status=cleaned name=sub_140a50c30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetEnergyCost_Cl_140a50c30(u8* self, s32 cost)
{
    if (cost < 0)
    {
        ScriptWarnFmtVal_P1("Can't set weapon energy cost to %i. Negative not allowed.", cost);
        return;
    }
    if (g_bInPred_P1)
        *(s32*)(self + 0x1690) = cost;
}

// --- 0x140fac350 (32B): CBaseGrenade::vfunc_305 ---
extern "C" void UTIL_Remove_e37010_P1(u8* ent);

// @decomp va=0x140fac350 symbol=CBaseGrenade_CheckExpire_140fac350 status=cleaned name=CBaseGrenade::vfunc_305 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CBaseGrenade_CheckExpire_140fac350(u8* self)
{
    s32 expireTick = *(s32*)(self + 0x23c4);
    if (expireTick > 0 && g_pGlobals_Sv_P1->m_nSimTick >= expireTick)
        UTIL_Remove_e37010_P1(self + 0x40);
}

// --- 0x140a5b150 (30B): Cl index check [0,5) ---
// @decomp va=0x140a5b150 symbol=Weapon_SetProScreenIndex_Cl_140a5b150 status=cleaned name=sub_140a5b150 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetProScreenIndex_Cl_140a5b150(u8* self, u32 idx)
{
    if (idx <= 4u)
    {
        *(u32*)(self + 0x13d8) = idx;
        return;
    }
    ScriptWarnFmt1_P1("Invalid index #%d. Must be within [0,%d).", (s32)idx, 5);
}

// --- 0x140f81350 (30B): CInfoPlacementHelper::vfunc_40 ---
extern "C" void PlacementHelper_Unreg_f81100_P1(u8* a1, u8* self);
extern "C" void BaseEnt_Release_cf9fd0_P1(u8* self);

// @decomp va=0x140f81350 symbol=CInfoPlacementHelper_UpdateOnRemove_140f81350 status=cleaned name=CInfoPlacementHelper::vfunc_40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CInfoPlacementHelper_UpdateOnRemove_140f81350(u8* self)
{
    PlacementHelper_Unreg_f81100_P1(self, self);
    BaseEnt_Release_cf9fd0_P1(self);
}

// --- 0x140aa9040 (29B): shared_vfunc_aa9040 ---
// @decomp va=0x140aa9040 symbol=ParticleOp_GetReadMask_140aa9040 status=cleaned name=shared_vfunc_aa9040 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 ParticleOp_GetReadMask_140aa9040(u8* self)
{
    return (1ull << *(s32*)(self + 0x84)) | (1ull << *(s32*)(self + 0x88));
}

// --- 0x1409e5a80 (27B): shared_vfunc_9e5a80 ---
// @decomp va=0x1409e5a80 symbol=C_Projectile_CheckExpire_1409e5a80 status=cleaned name=shared_vfunc_9e5a80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Projectile_CheckExpire_1409e5a80(u8* self)
{
    s32 expireTick = *(s32*)(self + 0x24cc);
    if (expireTick > 0 && g_pGlobals_Cl_P1->m_nSimTick >= expireTick)
        Ent_Release_6207f0_P1(self);
}

// --- 0x1409f5ec0 (27B): SmartAmmo burst count max(val, 1) ---
// @decomp va=0x1409f5ec0 symbol=SmartAmmo_GetBurstCount_Cl_1409f5ec0 status=cleaned name=sub_1409f5ec0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SmartAmmo_GetBurstCount_Cl_1409f5ec0(u8* self)
{
    s32 val = *(s32*)(self + 0x23f4);
    if (val <= 0)
        val = *(s32*)(self + 0x23f0);
    return val < 1 ? 1 : val;
}

// --- 0x140a89460 (27B): C_PhysicsObject::vfunc_34 ---
extern "C" void PhysObj_GetVelocity_a88530_P1(void* out, void* body, void* out2);

// --- 0x140aa8ae0 (26B): shared_vfunc_aa8ae0 ---


// ============================================================================
// Batch 5B: Pure leaf physics / ODE / geometry / math functions
// ============================================================================

#include <xmmintrin.h>

static DECOMP_FORCEINLINE f32 SqrtSS_P5(f32 x)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}

struct Vec3_P5 { f32 x, y, z; };

// --- 0x1409dfc40 (311B): Proj_CalcSegmentInterceptFrac ---
// --- 0x140a94bd0 (266B): dCylinderPointPlaneTest ---
// --- 0x140a82050 (241B): dCollideSpherePlane ---
// --- 0x140a7efc0 (228B): ConvexHull_ClassifyPoint ---
// --- 0x140a6f420 (179B): C_PhysicsObject::vfunc_43 ---
// --- 0x140a899c0 (175B): C_PhysicsMotionController::ClearObjects ---
// --- 0x140a701b0 (169B): ConvexHull_MinDotVertex ---
// --- 0x140f85360 (159B): Nav_CalcDirAlignment ---
extern "C" f32 g_MinNormEps_P5;

// --- 0x140aa2fd0 (158B): SweepSpace_BatchAdd ---
extern "C" u8* g_pSweepSpaceMgr_P5;
extern "C" void SweepSpace_InsertRange_aa3740_P5(u8* sub, u8** geoms, s32 count);

// --- 0x140aa66a0 (154B): dxBody_UnlinkAndDisable ---
// --- 0x140a81a90 (154B): dGeomPlane_Normalize ---
// --- 0x140a7e170 (148B): ConvexPoly_CopyFromGeom ---
// --- 0x140a6ef20 (137B), 0x140a6efb0 (137B), 0x140a6fbd0 (134B), 0x140a6fc60 (134B): 3x3 Mat-Vec ---
// --- 0x140a816d0 (134B): dGeomMoved ---
// --- 0x140a6ee20 (127B): Phys_VectorNormalize ---
// --- 0x140a6eea0 (119B): Phys_VectorSetLength ---
// --- 0x1409e92c0 (114B): Ballistic_EvalPosVel ---
// --- 0x140a8f170 (112B): PhysList_AddUniqueRecent ---
// @decomp va=0x140a8f170 symbol=PhysList_AddUniqueRecent_140a8f170 status=cleaned name=sub_140a8f170 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PhysList_AddUniqueRecent_140a8f170(u8* list, void* item)
{
    s32 n = *(s32*)list;
    if (n < 600)
    {
        s32 minIdx = (n - 12 >= 0) ? (n - 12) : 0;
        s32 i = n - 1;
        for (; i >= minIdx; --i)
        {
            if (item == *(void**)(list + (s64)i * 8 + 8))
                break;
        }
        if (i < minIdx)
        {
            *(void**)(list + (s64)n * 8 + 8) = item;
            *(s32*)list = n + 1;
        }
    }
    return true;
}

// --- 0x140a70490 (111B): Phys_Normalize3 ---
// --- 0x140a8d2c0 (98B): dxJointArray_AttachBodies ---
// --- 0x140a819a0 (95B): dxSpace_Client::getGeom ---
// --- 0x140a81a00 (66B): dxSpace_Client::add ---
extern "C" void dGeomMoved_a816d0_P5(u8* space);

// @decomp va=0x140a81a00 symbol=dxSpace_Client_add_140a81a00 status=cleaned name=dxSpace_Client::add subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void dxSpace_Client_add_140a81a00(u8* space, u8* geom)
{
    u8** head = (u8**)(space + 0x2e98);
    *(u8**)(geom + 0x30) = space;
    *(u8**)(geom + 0x20) = *head;
    *(u8***)(geom + 0x28) = head;
    if (*head)
        *(u8***)(*head + 0x28) = (u8**)(geom + 0x20);
    *head = geom;
    *(s32*)(space + 0x2e90) += 1;
    *(u64*)(space + 0x2ea8) = 0;
    *(u32*)(geom + 0x38) |= 0x43u;
    dGeomMoved_a816d0_P5(space);
}

// --- 0x140a81a50 (60B): dxSpace_Client::remove ---


// ============================================================================
// Batch 6C: Straight-line physics / ODE / collision functions (j<=2)
// ============================================================================

extern "C" void Mat3x4ToAngles_42aaa0_P6(const f32* mat, Vec3_P5* outAng);
extern "C" void dBodySetRotation_aa6230_P6(u8* body, const f32* rot3x4, bool flag);
extern "C" Vec3_P5* Phys_ConvertPos_a885c0_P6(Vec3_P5* out, u8* body, const Vec3_P5* inPos);
extern "C" void dBodySetPos_aa6020_P6(u8* body, f32 x, f32 y, f32 z, bool a5, bool a6);
extern "C" void dBodyGetTransform_a88cf0_P6(u8* body, f32* outMat3x4);
extern "C" void Phys_SetPosAngles_a888b0_P6(u8* body, const Vec3_P5* pos, const Vec3_P5* ang, bool a4, bool a5);
extern "C" s32 dCollideSpheres_f703e0_P6(const Vec3_P5* p1, f32 r1, const Vec3_P5* p2, f32 r2, void* contact);
extern "C" s32 dBoxBox_f5c970_P6(const f32* p1, const f32* r1, const f32* s1, const f32* p2, const f32* r2, const f32* s2,
                                 f32* normal, f32* depth, s32* retCode, s32 maxc, u8* contact, s32 skip);
extern "C" void dBodySetMass_aa6360_P6(u8* body, const void* mass);
extern "C" void Phys_GetPosQuat_a88750_P6(u8* body, f32 interp, Vec3_P5* outPos, f32* outQuat);
extern "C" void QuatToMat_42e410_P6(const f32* quat, f32* outMat);
extern "C" void SweepSpace_RemoveIdx_aa3070_P6(u8* space, s32* pIdx);
extern "C" void dBodyDisable_aa66a0_P6(u8* body);
extern "C" s32 Joint_Update_a8be10_P6(void* obj, u8* entry);
extern "C" void Phys_Sub_f59ce0_P6(u8* sub);
extern "C" void Phys_Sub_a7ef50_P6(u8* sub);
extern "C" void Phys_Sub_a7fe70_P6(u8* self, u8* state, void* unused3, s32 one);
extern "C" void Phys_Sub_a7dc10_P6(u8* self, f32 val);
extern "C" f32 g_PhysTimeA_P6;
extern "C" f32 g_PhysTimeB_P6;
extern "C" f32 g_PhysTimeC_P6;

// --- 0x140a6f2e0 (309B): C_PhysicsObject::vfunc_37 ---
// --- 0x140a82ac0 (247B): dCollideCapsuleSphere ---
// --- 0x140a82150 (201B): dCollideBoxBox ---
// --- 0x140a6f730 (198B): C_PhysicsObject::vfunc_47 ---
// --- 0x140a6f5b0 (193B): C_PhysicsObject::vfunc_45 ---
// --- 0x140a6f680 (173B): C_PhysicsObject::vfunc_48 ---
// --- 0x140a6f210 (165B): C_PhysicsObject::vfunc_35 ---
// --- 0x140a889b0 (165B): Phys_UpdateBodyPose ---
// --- 0x140a893b0 (160B): C_PhysicsObject::vfunc_25 ---
struct dMass_P6
{
    f32 mass;
    f32 pad[3];
    f32 c[4];
    f32 I[12];
};

// --- 0x140aa4400 (103B): dxSweepSpace_Client::remove ---
// --- 0x140a6f0c0 (100B): C_PhysicsObject::vfunc_54 ---
// --- 0x140a6f1b0 (95B): C_PhysicsObject::vfunc_38 ---
// --- 0x140a88850 (92B): Phys_SetPosNoWake ---
// --- 0x140aa4a20 (89B): JointList_UpdateAll ---
struct JointSlot_P6 { void* obj; s32 status; s32 pad; u8 data[0x240]; }; // 0x250
struct JointList_P6 { s32 count; s32 pad; JointSlot_P6 slots[1]; };

// --- 0x140aa43a0 (87B): dxSweepSpace_Client::add ---
// --- 0x140a89380 (36B): C_PhysicsObject::vfunc_24 ---
// --- 0x140a89460 (27B): C_PhysicsObject::vfunc_34 ---

// ============================================================================
// Batch 8: Zero-Callee-Save Physics Object & Geometry Functions (/fp:precise)
// ============================================================================

struct PhysForceMsg_B8
{
    s32 m_nEntIdx; // +0x00
    f32 m_flFx;    // +0x04
    f32 m_flFy;    // +0x08
    f32 m_flFz;    // +0x0c
    s32 m_nHasPos; // +0x10
    f32 m_flPx;    // +0x14
    f32 m_flPy;    // +0x18
    f32 m_flPz;    // +0x1c
};

struct PhysWorldMgr_B8
{
    void* m_p00;
    void* m_p08;
    void* m_p10;
};

struct ClEntSlot_B8Ph { u8* ent; u32 serial; u32 pad; u64 q1; u64 q2; };

extern "C" void dxGeom_MarkMoved_B8(void* geom);
extern "C" void dxGeom_UpdateTransform_B8(void* geom);
extern "C" void dxBody_ComputeAngVelQuat_B8(const f32* angVel, const f32* quat, f32* outDelta);
extern "C" PhysWorldMgr_B8* g_pPhysWorldMgr_B8;
extern "C" u8 g_bPhysThreaded_B8;
extern "C" u8 g_bPhysDeferred_B8;
extern "C" u8 g_PhysForceQueue_B8[];
extern "C" u8 g_PhysWakeQueue_B8[];
extern "C" void PhysQueue_PushForce_B8(void* queue, const PhysForceMsg_B8* msg);
extern "C" void Phys_ApplyForceImmediate_B8(const PhysForceMsg_B8* msg);
extern "C" void PhysQueue_PushWake_B8(void* queue, void** pObj);
extern "C" void Phys_WakeImmediate_B8(void* obj);
extern "C" ClEntSlot_B8Ph g_ClEntList_B8Ph[];
extern "C" void dxBody_WakeOuter_B8(void* body);
extern "C" void dxBody_DisableBody_B8(void* body);
extern "C" void dxBody_EnableBody_B8(void* body);

// @decomp va=0x140a6f8b0 symbol=CPhysObj_vfunc50_140a6f8b0 status=cleaned name=C_PhysicsObject::vfunc_50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysObj_vfunc50_140a6f8b0(u8* self, const f32* force, const f32* pos)
{
    u8* owner = *(u8**)(*(u8**)(self + 8) + 0x270);
    f32 fx = force[0] * 60.0f;
    f32 fy = force[1] * 60.0f;
    f32 fz = force[2] * 60.0f;
    u8* ent = *(u8**)(owner + 0x18);
    PhysForceMsg_B8 msg;
    msg.m_nEntIdx = ent ? *(s32*)(ent + 8) : -1;
    msg.m_flFx = fx;
    msg.m_flFy = fy;
    msg.m_flFz = fz;
    msg.m_nHasPos = 1;
    msg.m_flPx = pos[0];
    msg.m_flPy = pos[1];
    msg.m_flPz = pos[2];
    PhysWorldMgr_B8* mgr = g_pPhysWorldMgr_B8;
    if (mgr && mgr->m_p00 && mgr->m_p08 && g_bPhysThreaded_B8 != 0)
        PhysQueue_PushForce_B8(g_PhysForceQueue_B8, &msg);
    else
        Phys_ApplyForceImmediate_B8(&msg);
}

// @decomp va=0x140a6f800 symbol=CPhysObj_vfunc49_140a6f800 status=cleaned name=C_PhysicsObject::vfunc_49 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysObj_vfunc49_140a6f800(u8* self, const f32* force)
{
    u8* owner = *(u8**)(*(u8**)(self + 8) + 0x270);
    f32 fx = force[0] * 60.0f;
    f32 fy = force[1] * 60.0f;
    f32 fz = force[2] * 60.0f;
    u8* ent = *(u8**)(owner + 0x18);
    PhysForceMsg_B8 msg;
    msg.m_nEntIdx = ent ? *(s32*)(ent + 8) : -1;
    msg.m_flFx = fx;
    msg.m_flFy = fy;
    msg.m_flFz = fz;
    msg.m_nHasPos = 0;
    PhysWorldMgr_B8* mgr = g_pPhysWorldMgr_B8;
    if (mgr && mgr->m_p00 && mgr->m_p08 && g_bPhysThreaded_B8 != 0)
        PhysQueue_PushForce_B8(g_PhysForceQueue_B8, &msg);
    else
        Phys_ApplyForceImmediate_B8(&msg);
}



// ============================================================================
// Batch 9: Physics Trace Filters, Enumerators, Viewport & Containers (/fp:precise)
// ============================================================================

struct IHandleEnt30_B9H
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual u8* GetBaseEntity(); // +0x30 (slot 6)
};

struct IViewportPanel_B9H
{
    virtual void* GetVPanel(); // +0x00
    virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Refresh();    // +0x20 (slot 4)
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void va(); virtual void vb();
    virtual bool IsVisible();  // +0x60 (slot 12)
};

struct IVGuiPanelMgr_B9H
{
    VTABLE_PAD_16_P1(p0_) VTABLE_PAD_16_P1(p1_) VTABLE_PAD_16_P1(p2_) VTABLE_PAD_16_P1(p3_)
    VTABLE_PAD_16_P1(p4_)
    virtual void p5_0(); virtual void p5_1(); virtual void p5_2(); virtual void p5_3();
    virtual void SetVisible(void* vpanel); // +0x2a0 (slot 84)
};

struct Elem16_B9H { __m128 v; };

struct IEnt2c8_B9H
{
    VTABLE_PAD_16_P1(e0_) VTABLE_PAD_16_P1(e1_) VTABLE_PAD_16_P1(e2_) VTABLE_PAD_16_P1(e3_)
    VTABLE_PAD_16_P1(e4_)
    virtual void e5_0(); virtual void e5_1(); virtual void e5_2(); virtual void e5_3();
    virtual void e5_4(); virtual void e5_5(); virtual void e5_6(); virtual void e5_7();
    virtual void e5_8();
    virtual bool IsSolidForGrapple(); // +0x2c8 (slot 89)
};

struct IEngineTrace10_B9H
{
    virtual void v0(); virtual void v1();
    virtual void ClipRayToCollideable(void* ray, u32 mask, void* col, void* tr); // +0x10 (slot 2)
};

struct UtlHashBucket_B9H
{
    u64* m_pData;  // +0x00
    u8   pad_08[0x10];
    s32  m_Size;   // +0x18
    u32  pad_1c;   // stride 0x20
};

struct UtlHash_B9H
{
    UtlHashBucket_B9H* m_pBuckets; // +0x00
    u8  pad_08[0x10];
    u32 m_nBucketCount;            // +0x18
    u32 pad_1c;
    bool (*m_fnCompare)(const u64*, const u64*); // +0x20
    u32  (*m_fnKey)(const u64*);                 // +0x28
    u8  m_bPowerOfTwo;             // +0x30
    u8  pad_31[3];
    u32 m_nMask;                   // +0x34
};

struct UtlHandleVec_B9H
{
    u32* m_pData;
    u8   pad_08[0x10];
    s32  m_Size;
};

extern "C" bool TraceFilter_BaseShouldHit_B9H(void* handle, void* a2, void* a3, s32 mask, s32 cg);
extern "C" void BaseEnt_UpdateOnRemove_B9H(u8* self);
extern "C" UtlHandleVec_B9H g_PlacementHelpers_B9H;
extern "C" s32 UtlHandleVec_Find_B9H(UtlHandleVec_B9H* vec, u32* pHandle);
extern "C" void* memmove_B9H(void* dst, const void* src, u64 bytes);
extern "C" IVGuiPanelMgr_B9H* g_pVGuiPanelMgr_B9H;
extern "C" void Ray_Init_B9H(void* ray, void* start, void* end);
extern "C" IEngineTrace10_B9H* g_pEngineTraceSv_B9H;
extern "C" void UtlBucket_AddMultipleToTail_B9H(UtlHashBucket_B9H* bucket, s32 count);

