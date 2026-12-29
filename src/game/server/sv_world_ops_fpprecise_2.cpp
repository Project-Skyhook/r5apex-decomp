// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>

// --- Merged from sv_world_ops_fpprecise_14.cpp ---
namespace ag_u0 {
// CDynamicLight::Spawn: precaches, clears solid bounds, arms think if named, and clamps light style to [-127, 127].

namespace DynamicLightSpawn
{
struct GlobalVars
{
    byte pad00[0x10];
    float curtime;  // +0x10
    byte pad14[0x64];
    byte* pEdicts;  // +0x78
};

struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x30];
    void* m_pfnThink;   // +0x38
    byte pad40[0x18];
    s16 m_iEdict;       // +0x58
    byte pad5A[0x76];
    void* m_pTargetName; // +0xd0
    byte padD8[0x250];
    byte m_Collision[0x7e8]; // +0x328
    byte padB10[0x03];
    u8 m_bOn;           // +0xb13
    s32 m_iExponent;    // +0xb14 (pad)
    s32 m_iLightStyle;  // +0xb18
};

extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" Vector g_vecZero_167215060;
extern "C" void SetSolid_140B72690(void* collision, s32 solid);
extern "C" void SetCollisionBounds_140B73330(void* collision, const Vector* mins, const Vector* maxs);
extern "C" void SetNextThink_140B5CEC0(BaseEntity* self, float time, const char* ctx);
extern "C" void LightThink_140D33FD0();

using PrecacheFn = void (*)(BaseEntity*);
} // namespace DynamicLightSpawn

// @decomp va=0x140d33ef0 symbol=CDynamicLight_Spawn_140D33EF0 status=cleaned name=CDynamicLight::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CDynamicLight_Spawn_140D33EF0(DynamicLightSpawn::BaseEntity* self)
{
    using namespace DynamicLightSpawn;
    reinterpret_cast<PrecacheFn>(self->vtbl[0xc0 / 8])(self);
    SetSolid_140B72690(self->m_Collision, 0);
    self->m_bOn = 1;
    SetCollisionBounds_140B73330(self->m_Collision, &g_vecZero_167215060, &g_vecZero_167215060);
    if (self->m_pTargetName)
    {
        self->m_pfnThink = reinterpret_cast<void*>(&LightThink_140D33FD0);
        SetNextThink_140B5CEC0(self, static_cast<float>(g_pGlobals_14D4EC368->curtime + 0.1), nullptr);
    }

    s32 style = self->m_iLightStyle;
    s32 clamped;
    if (style < -127)
        clamped = -127;
    else if (style > 127)
        clamped = 127;
    else
        return;

    if (style != clamped)
    {
        if (self->m_iEdict != -1)
        {
            s64 idx = self->m_iEdict;
            _InterlockedOr16(reinterpret_cast<volatile short*>(g_pGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
        }
        self->m_iLightStyle = clamped;
    }
}
} // namespace ag_u0

// --- Merged from sv_world_ops_fpprecise_15.cpp ---
namespace ag_u1 {
// InitEntityShadow: computes target physics bounds, attaches shadow wrapper object, and schedules optional think.

namespace EntD8E420
{
struct Vector
{
    float x, y, z;
};

struct GlobalVars
{
    byte pad00[0x10];
    float curtime; // +0x10
};

struct PhysObj
{
    void** vtbl;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x30];
    void* m_pfnThink;      // +0x38
    byte pad40[0x378];
    PhysObj* m_pPhysObj;   // +0x3b8
    byte pad3C0[0x750];
    PhysObj* m_pShadow;    // +0xb10
    byte padB18[0x0c];
    float m_flDelay;       // +0xb24
    u32 m_hTarget;         // +0xb28
    byte padB2C[0x04];
    byte m_shadowWrap[0x0c]; // +0xb30
    Vector m_vec3C;        // +0xb3c
    Vector m_vec48;        // +0xb48
    Vector m_vec54;        // +0xb54
    Vector m_vec60;        // +0xb60
};

struct CEntInfo
{
    BaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad0C;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    byte pad20[0x10];
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" PhysObj* InitPhysWrap_140F63990(void* wrap);
extern "C" void SetNextThink_140B5CEC0(BaseEntity* self, float time, const char* ctx);
extern "C" void UpdateThink_140D8E5A0();

using GetBoundsFn = void (*)(BaseEntity*, PhysObj*, Vector*, Vector*);
using AttachFn = void (*)(PhysObj*, PhysObj*, bool);
using WakeFn = void (*)(PhysObj*);

static __forceinline BaseEntity* LookupEntity(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        u16 idx = static_cast<u16>(handle);
        u32 serial = handle >> 16;
        CEntInfo& info = g_EntInfoList_14241F1A8[idx];
        return (info.m_SerialNumber == serial) ? info.m_pEntity : nullptr;
    }
    return nullptr;
}
} // namespace EntD8E420

// @decomp va=0x140d8e420 symbol=InitEntityShadow_140D8E420 status=cleaned name=sub_140d8e420 subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitEntityShadow_140D8E420(EntD8E420::BaseEntity* self)
{
    using namespace EntD8E420;
    if (self->m_pShadow)
        return;

    u32 h = self->m_hTarget;
    if (LookupEntity(h))
    {
        PhysObj* phys = LookupEntity(h)->m_pPhysObj;
        if (phys)
        {
            Vector mins, maxs;
            reinterpret_cast<GetBoundsFn>(self->vtbl[0x898 / 8])(self, phys, &mins, &maxs);
            self->m_vec3C.x = mins.x;
            self->m_vec3C.y = mins.y;
            self->m_vec3C.z = mins.z;
            self->m_vec48.x = maxs.x;
            self->m_vec48.y = maxs.y;
            self->m_vec48.z = maxs.z;
            self->m_vec54.x = mins.x;
            self->m_vec54.y = mins.y;
            self->m_vec54.z = mins.z;
            self->m_vec60.x = maxs.x;
            self->m_vec60.y = maxs.y;
            self->m_vec60.z = maxs.z;

            PhysObj* wrap = InitPhysWrap_140F63990(self->m_shadowWrap);
            self->m_pShadow = wrap;
            reinterpret_cast<AttachFn>(wrap->vtbl[0x10 / 8])(wrap, phys, true);
            reinterpret_cast<WakeFn>(phys->vtbl[0xb8 / 8])(phys);
        }
    }

    if (self->m_flDelay != 0.0f)
    {
        SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime + self->m_flDelay, nullptr);
        self->m_pfnThink = reinterpret_cast<void*>(&UpdateThink_140D8E5A0);
    }
}
} // namespace ag_u1

// --- Merged from sv_world_ops_fpprecise_16.cpp ---
namespace ag_u2 {
// CSpriteOriented::WorldSpaceSurroundingBounds: computes world-space AABB from sprite scale and model dimensions.

namespace SpriteOrientedV15
{
struct Vector
{
    float x, y, z;
};

struct ModelInfo
{
    void** vtbl;
};

struct Sprite
{
    byte pad00[0xde];
    s16 m_nModelIndex;     // +0xde
    byte padE0[0x150];
    u32 m_iEFlags;         // +0x230
    byte pad234[0x21c];
    Vector m_vecAbsOrigin; // +0x450
    byte pad45C[0x6d4];
    float m_flScale;       // +0xb30
    byte padB34[0x04];
    u8 m_bUseRawScale;     // +0xb38
};

extern "C" ModelInfo* g_pModelInfo_14D4EC360;
extern "C" void CalcAbsPos_140D00790(Sprite* self);

using GetModelFn = void* (*)(ModelInfo*, s32);
using GetDimFn = s32 (*)(ModelInfo*, void*);

static __forceinline const Vector& GetAbsOrigin(Sprite* self)
{
    if (u8(self->m_iEFlags >> 11) & 1)
        CalcAbsPos_140D00790(self);
    return self->m_vecAbsOrigin;
}
} // namespace SpriteOrientedV15

// @decomp va=0x140c31cd0 symbol=CSpriteOriented_WorldSpaceSurroundingBounds_140C31CD0 status=cleaned name=CSpriteOriented::vfunc_15 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpriteOriented_WorldSpaceSurroundingBounds_140C31CD0(
    SpriteOrientedV15::Sprite* self, SpriteOrientedV15::Vector* pVecMins, SpriteOrientedV15::Vector* pVecMaxs)
{
    using namespace SpriteOrientedV15;
    float radius = self->m_flScale * 0.5f;
    if (!self->m_bUseRawScale)
    {
        s32 modelIdx = self->m_nModelIndex;
        void* m1 = reinterpret_cast<GetModelFn>(g_pModelInfo_14D4EC360->vtbl[0x08 / 8])(
            g_pModelInfo_14D4EC360, modelIdx);
        float w = static_cast<float>(reinterpret_cast<GetDimFn>(g_pModelInfo_14D4EC360->vtbl[0x100 / 8])(
            g_pModelInfo_14D4EC360, m1));
        void* m2 = reinterpret_cast<GetModelFn>(g_pModelInfo_14D4EC360->vtbl[0x08 / 8])(
            g_pModelInfo_14D4EC360, self->m_nModelIndex);
        float h = static_cast<float>(reinterpret_cast<GetDimFn>(g_pModelInfo_14D4EC360->vtbl[0x108 / 8])(
            g_pModelInfo_14D4EC360, m2));
        radius *= (w >= h) ? w : h;
    }

    pVecMins->x = -radius;
    pVecMins->y = -radius;
    pVecMins->z = -radius;
    pVecMaxs->x = radius;
    pVecMaxs->y = radius;
    pVecMaxs->z = radius;

    const Vector& org1 = GetAbsOrigin(self);
    pVecMins->x += org1.x;
    pVecMins->y += org1.y;
    pVecMins->z += org1.z;

    const Vector& org2 = GetAbsOrigin(self);
    pVecMaxs->x += org2.x;
    pVecMaxs->y += org2.y;
    pVecMaxs->z += org2.z;
}
} // namespace ag_u2

// --- Merged from sv_world_ops_fpprecise_17.cpp ---
namespace ag_u3 {
// IsWithinBounds: validates entity absolute origin and velocity lie within safe world coordinate bounds.

namespace IsWithinWorldBounds
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    byte pad00[0x58];
    s16 m_iEdict;       // +0x58
    byte pad5A[0x1d6];
    u32 m_iEFlags;      // +0x230
    byte pad234[0x21c];
    Vector m_vecAbsOrigin; // +0x450
};

extern "C" void CalcAbsolutePosition_140D00790(BaseEntity* ent);
extern "C" const Vector* GetAbsVelocity_140B38820(BaseEntity* ent);

static __forceinline const Vector& GetAbsOrigin(BaseEntity* ent)
{
    if (u8(ent->m_iEFlags >> 11) & 1)
        CalcAbsolutePosition_140D00790(ent);
    return ent->m_vecAbsOrigin;
}
} // namespace IsWithinWorldBounds

// @decomp va=0x140cf95f0 symbol=IsWithinBounds_140CF95F0 status=cleaned name=sub_140cf95f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsWithinBounds_140CF95F0(IsWithinWorldBounds::BaseEntity* ent)
{
    using namespace IsWithinWorldBounds;
    if (ent->m_iEdict == -1)
        return true;

    if (GetAbsOrigin(ent).x >= 65536.0f) return false;
    if (GetAbsOrigin(ent).y >= 65536.0f) return false;
    if (GetAbsOrigin(ent).z >= 65536.0f) return false;
    if (GetAbsOrigin(ent).x <= -65536.0f) return false;
    if (GetAbsOrigin(ent).y <= -65536.0f) return false;
    if (GetAbsOrigin(ent).z <= -65536.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->x >= 2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->y >= 2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->z >= 2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->x <= -2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->y <= -2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->z <= -2000.0f) return false;
    return true;
}
} // namespace ag_u3

// --- Merged from sv_world_ops_fpprecise_18.cpp ---
namespace ag_u4 {
// CWorld::Spawn: resets world entity origin/angles/movetype/bounds, sets effect flags, and runs world precache.

namespace WorldSpawn
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x22c];
    u32 m_fEffects;        // +0x234
    byte pad238[0xf0];
    byte m_Collision[0x22c]; // +0x328
    Vector m_vecOrigin554; // +0x554
    byte pad560[0x724];
    s32 m_iFieldC84;       // +0xc84
};

extern "C" Vector g_vecZero_167215060;
extern "C" Vector g_vecAngleZero_167215070;
extern "C" void SetSolid_140B5DFD0(BaseEntity* self, s32 solid);
extern "C" void SetOrigin_140D02180(BaseEntity* self, const Vector* org);
extern "C" void SetAngles_140D02300(BaseEntity* self, const Vector* ang);
extern "C" void SetMoveType_140B61940(BaseEntity* self, s32 type);
extern "C" void SetCollisionBounds_140B73330(void* collision, const Vector* mins, const Vector* maxs);
extern "C" void WorldPrecache_140E56540(BaseEntity* self);

using NotifyFn = void (*)(BaseEntity*, void*);
} // namespace WorldSpawn

// @decomp va=0x140e56440 symbol=CWorld_Spawn_140E56440 status=cleaned name=CWorld::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CWorld_Spawn_140E56440(WorldSpawn::BaseEntity* self)
{
    using namespace WorldSpawn;
    if (g_vecZero_167215060.x != self->m_vecOrigin554.x ||
        g_vecZero_167215060.y != self->m_vecOrigin554.y ||
        g_vecZero_167215060.z != self->m_vecOrigin554.z)
    {
        SetSolid_140B5DFD0(self, 1);
        SetOrigin_140D02180(self, &g_vecZero_167215060);
    }
    SetAngles_140D02300(self, &g_vecAngleZero_167215070);
    SetMoveType_140B61940(self, 1);
    SetCollisionBounds_140B73330(self->m_Collision, &g_vecZero_167215060, &g_vecZero_167215060);

    u32 newFlags = self->m_fEffects | 0x200000u;
    if (self->m_fEffects != newFlags)
    {
        reinterpret_cast<NotifyFn>(self->vtbl[0x6f8 / 8])(self, &self->m_fEffects);
        self->m_fEffects = newFlags;
    }

    WorldPrecache_140E56540(self);
    self->m_iFieldC84 = 0x3fff;
}
} // namespace ag_u4

// --- Merged from sv_world_ops_fpprecise_19.cpp ---
namespace ag_u5 {
// Server AI position checks, pathfinding heap rebuild, and Squirrel entity property setter.


namespace AgW2CAiAndSq
{

struct Vector
{
    float x, y, z;
};

struct CEntOffset
{
    void** vtable;
    u8 pad08[0x564];
    Vector m_vecOffset; // +0x56c
};

struct CChildRadius
{
    void** vtable;
};

struct CEntWithChild
{
    void** vtable;
    CChildRadius* m_pChild; // +0x08
};

struct PathNode
{
    u8 pad00[0xf8];
    s32 heapIdx; // +0xf8
};

struct PathHeapEntry
{
    PathNode* node;
    float cost;
    u32 pad0C;
};

struct SQVal
{
    u8 pad00[0x10];
    s32 type; // +0x10
    u32 pad14;
    union
    {
        float f;
        s32 i;
    } val; // +0x18
};

struct EntLinkTarget
{
    u8 pad00[0x258];
    float m_fl258; // +0x258
};

struct EntLink
{
    u8 pad00[0x08];
    EntLinkTarget* m_pTarget; // +0x08
};

struct SQEnt
{
    u8 pad00[0x3b8];
    EntLink* m_pLink; // +0x3b8
};

struct SQVMInner
{
    u8 pad00[0x4428];
    void* m_pErrorState; // +0x4428
    u8 pad4430[0x08];
    s32 m_nErrorCount;   // +0x4438
};

struct HSquirrelVM
{
    u8 pad00[0x58];
    SQVal* m_stackTop;   // +0x58
    SQVMInner* m_pInner; // +0x60
};

typedef s32 (*CheckPosFn)(CEntOffset* self, void* arg2, const Vector* offset);

extern "C"
{
    bool CheckWorldPos_140EBA610(CEntOffset* self, void* arg2, const Vector* worldPos);
    void DispatchWithRadius_140CAA6F0(CEntWithChild* self, CheckPosFn fn, void* p1, float f1, float scaled, s32 count, void* p2);

    extern s32 g_nPathHeapCount_141728110;
    extern PathHeapEntry g_PathHeap_16953AED0[];
    extern s32 g_nPathHeapDirty_16953AEA4;
    float CalcPathNodeCost_140D64490(PathNode* node);

    bool sq_getentity_1410586E0(HSquirrelVM* sqvm, SQEnt** outEnt);
    void SQ_ReportError_141055B50(void* errorState, HSquirrelVM* sqvm);
}

// @decomp va=0x140ca8820 symbol=CheckPosCallback_140CA8820 status=cleaned name=sub_140ca8820 subsys=server_and_world
// Tests whether a candidate local offset passes both world-space and entity-specific placement checks.
extern "C" DECOMP_NOINLINE s32 CheckPosCallback_140CA8820(CEntOffset* self, void* arg2, const Vector* offset)
{
    Vector worldPos;
    worldPos.x = self->m_vecOffset.x + offset->x;
    worldPos.y = self->m_vecOffset.y + offset->y;
    worldPos.z = self->m_vecOffset.z + offset->z;
    if (CheckWorldPos_140EBA610(self, arg2, &worldPos) &&
        reinterpret_cast<bool (*)(CEntOffset*, const Vector*, s32)>(self->vtable[0xe30 / 8])(self, offset, 0))
    {
        return 0;
    }
    return 1;
}

// @decomp va=0x140ca88b0 symbol=CallWithRadius_140CA88B0 status=cleaned name=sub_140ca88b0 subsys=server_and_world
// Dispatches the offset placement search using four times the child's clamped minimum radius.
extern "C" DECOMP_NOINLINE void CallWithRadius_140CA88B0(CEntWithChild* self, void* p1, float f1, void* p2)
{
    CChildRadius* child = self->m_pChild;
    float r = reinterpret_cast<float (*)(CChildRadius*)>(child->vtable[0xb48 / 8])(child);
    float minR = (r > 48.0f) ? reinterpret_cast<float (*)(CChildRadius*)>(child->vtable[0xb48 / 8])(child) : 48.0f;
    DispatchWithRadius_140CAA6F0(self, &CheckPosCallback_140CA8820, p1, f1, minR * 4.0f, 4, p2);
}

// @decomp va=0x140d640e0 symbol=PathHeap_Rebuild_140D640E0 status=cleaned name=sub_140d640e0 subsys=server_and_world
// Re-evaluates every node cost in the 1-indexed pathfinding min-heap and sifts improved entries upward.
extern "C" DECOMP_NOINLINE void PathHeap_Rebuild_140D640E0()
{
    for (s32 i = 1; i < g_nPathHeapCount_141728110; i++)
    {
        PathHeapEntry* entry = &g_PathHeap_16953AED0[i];
        float newCost = CalcPathNodeCost_140D64490(entry->node);
        if (newCost >= entry->cost)
            continue;
        PathNode* node = entry->node;
        s32 idx = i;
        PathHeapEntry* cur = &g_PathHeap_16953AED0[idx];
        while (idx > 1)
        {
            s32 parent = idx / 2;
            PathHeapEntry* par = &g_PathHeap_16953AED0[parent];
            if (newCost >= par->cost)
                break;
            *cur = *par;
            cur->node->heapIdx = idx;
            cur = par;
            idx = parent;
        }
        cur->cost = newCost;
        cur->node = node;
        node->heapIdx = idx;
    }
    g_nPathHeapDirty_16953AEA4 = 0;
}

// @decomp va=0x140d13300 symbol=SQ_SetEntValue258_140D13300 status=cleaned name=sub_140d13300 subsys=server_and_world
// Squirrel native that clamps a numeric argument to non-negative and stores it on the linked entity target.
extern "C" DECOMP_NOINLINE s32 SQ_SetEntValue258_140D13300(HSquirrelVM* sqvm)
{
    SQEnt* ent;
    if (!sq_getentity_1410586E0(sqvm, &ent))
        return -1;

    SQVal* top = sqvm->m_stackTop;
    float val = (top->type == 0x5000004) ? top->val.f : static_cast<float>(top->val.i);
    if (EntLink* link = ent->m_pLink)
    {
        link->m_pTarget->m_fl258 = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(val)));
    }

    SQVMInner* inner = sqvm->m_pInner;
    if (inner->m_nErrorCount == 0)
        return 0;
    SQ_ReportError_141055B50(inner->m_pErrorState, sqvm);
    return -1;
}

} // namespace AgW2CAiAndSq
} // namespace ag_u5

// --- Merged from sv_world_ops_fpprecise_20.cpp ---
namespace ag_u6 {
// Server animation dispatch and cached inverse matrix update helpers.


namespace AgW2CAnimAndMatrix
{

struct Matrix3x4
{
    __m128 row[3];
};
static_assert(sizeof(Matrix3x4) == 0x30, "Matrix3x4 size");

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

struct CModelInfoVtbl
{
    u8 pad00[0x08];
    void* (*GetModel)(void*, s32); // +0x08
};

struct CModelInfo
{
    CModelInfoVtbl* vtable;
};

struct CStudioHdr
{
    u8 pad00[0x08];
    void* m_pStudioHdr; // +0x08
};

struct CBaseEnt
{
    u8 pad00[0xde];
    s16 m_nModelIndex;              // +0xde
    u8 padE0[0x150];
    u32 m_iEFlags;                  // +0x230
    u8 pad234[0x1cc];
    Matrix3x4 m_rgflCoordinateFrame; // +0x400
    u8 pad430[0xba8];
    CStudioHdr* m_pStudioHdr;       // +0xfd8
    s32 m_nAnimFlag;                // +0xfe0
    u8 padFE4[0x45c];
    Matrix3x4 m_mat1440;            // +0x1440
    Matrix3x4 m_mat1470;            // +0x1470
    float m_flLastMatTime;          // +0x14a0
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern CModelInfo* g_pModelInfo_14D4EC360;
    extern u8 g_Callback_140B388E0;

    void LockStudioHdr_140B4F170(CBaseEnt* self);
    void AnimDispatch_140B405D0(s32 flag, void* cb, CStudioHdr* hdr, s32 arg, bool b, void* p, s32 z, s32 animFlag);
    void CalcAbsOrigin_140D00790(CBaseEnt* self);
    void MatrixInvert_14042B730(const Matrix3x4* in, Matrix3x4* out);
    void MatrixConcat_14042BF70(const Matrix3x4* a, const Matrix3x4* b, Matrix3x4* out);
}

// @decomp va=0x140cc53a0 symbol=Entity_DispatchAnim_140CC53A0 status=cleaned name=sub_140cc53a0 subsys=server_and_world
// Ensures the studio header is locked when a model is present and dispatches the animation callback.
extern "C" DECOMP_NOINLINE void Entity_DispatchAnim_140CC53A0(CBaseEnt* self, s32 arg)
{
    s32 animFlag = self->m_nAnimFlag;
    if (!self->m_pStudioHdr)
    {
        s32 mdlIdx = self->m_nModelIndex;
        if (g_pModelInfo_14D4EC360->vtable->GetModel(g_pModelInfo_14D4EC360, mdlIdx))
            LockStudioHdr_140B4F170(self);
    }
    CStudioHdr* hdr = (self->m_pStudioHdr && self->m_pStudioHdr->m_pStudioHdr) ? self->m_pStudioHdr : nullptr;
    AnimDispatch_140B405D0(1, &g_Callback_140B388E0, hdr, arg, false, nullptr, 0, animFlag);
}

// @decomp va=0x140c1bfc0 symbol=UpdateCachedMatrix_140C1BFC0 status=cleaned name=sub_140c1bfc0 subsys=server_and_world
// Recomputes the cached inverse-transformed matrix once per simulation timestamp.
extern "C" DECOMP_NOINLINE void UpdateCachedMatrix_140C1BFC0(CBaseEnt* self)
{
    float curtime = gpGlobals_14D4EC368->curtime;
    if (self->m_flLastMatTime == curtime)
        return;
    self->m_flLastMatTime = curtime;
    if (u8(self->m_iEFlags >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    Matrix3x4 src = self->m_rgflCoordinateFrame;
    Matrix3x4 inv;
    MatrixInvert_14042B730(&src, &inv);
    MatrixConcat_14042BF70(&self->m_mat1440, &inv, &self->m_mat1470);
}

} // namespace AgW2CAnimAndMatrix
} // namespace ag_u6

// --- Merged from sv_world_ops_fpprecise_21.cpp ---
namespace ag_u7 {
// Server entity think state, trace hit predicate, position setter, timer reset, notify list removal, and helicopter debug draw.


namespace AgW2CEasyEntities
{

struct Vector
{
    float x, y, z;
};

struct CThinkEntity
{
    u8 pad00[0x38];
    void* m_pfnThink;    // +0x38
    u8 pad40[0x88];
    u32 m_fFlags;        // +0xc8
    u8 padCC[0xa54];
    float m_flNextThink; // +0xb20
};

struct CFlagCheckEntity
{
    u8 pad00[0x350];
    u8 m_nFlags; // +0x350
};

struct CTraceResult
{
    u8 pad00[0x30];
    float fraction; // +0x30
    u8 pad34[0x04];
    u8 startsolid;  // +0x38
    u8 allsolid;    // +0x39
};

struct CPosEntity
{
    u8 pad00[0x6d54];
    u8 m_bActive;    // +0x6d54
    u8 pad6D55[0x03];
    Vector m_vecPos; // +0x6d58
};

struct CBaseEnt
{
    u8 pad00[0x230];
    u32 m_iEFlags;      // +0x230
    u8 pad234[0x21c];
    Vector m_absOrigin; // +0x450
    u8 pad45C[0x158];
    u32 m_fFlags5B4;    // +0x5b4
    u8 pad5B8[0x608];
    s32 m_nTimerVal;    // +0xbc0
    u8 padBC4[0x14];
    float m_flTimer;    // +0xbd8
};

struct CNotifyPair
{
    void* a;
    void* b;
};

struct CNotifyList
{
    u8 pad00[0x10];
    CNotifyPair* m_pData; // +0x10
    u8 pad18[0x10];
    s32 m_nCount;         // +0x28
};

struct CConVar
{
    u8 pad00[0x6c];
    s32 m_nValue; // +0x6c
};

struct IConVarVtbl
{
    u8 pad00[0x18];
    s32 (*Check)(void*, s32, s32);
};

struct CConVarObj
{
    IConVarVtbl* vtable;
};

extern "C"
{
    extern CConVar* g_pCvar_14241D1C8;
    extern CConVarObj g_CvarObj_14241D000;

    void RemoveFlag_140B59DB0(void* self, s32 flag);
    void SetNextThink_140B5CEC0(void* self, float time, s32 context);
    void EntityThinkDone_140C32590(CThinkEntity* self);
    bool CheckGate_140CC9EA0(CFlagCheckEntity* self, void* a, void* b, CTraceResult* tr);
    void SetFlag6D54_140DD4800(CPosEntity* self, bool active);
    void CalcAbsOrigin_140D00790(CBaseEnt* self);
    void DebugDrawSphere_140E03E70(const Vector* origin, float radius, float duration);
}

// @decomp va=0x140c32820 symbol=Entity_StopOrFinish_140C32820 status=cleaned name=sub_140c32820 subsys=server_and_world
// Stops thinking when flag bit 5 is clear, or runs the completion routine when set.
extern "C" DECOMP_NOINLINE void Entity_StopOrFinish_140C32820(CThinkEntity* self)
{
    if ((u8(self->m_fFlags >> 5) & 1) == 0)
    {
        RemoveFlag_140B59DB0(self, 0x20);
        SetNextThink_140B5CEC0(self, -1.0f, 0);
        return;
    }
    EntityThinkDone_140C32590(self);
}

// @decomp va=0x140cc9d20 symbol=CheckTraceHit_140CC9D20 status=cleaned name=shared_vfunc_cc9d20 subsys=server_and_world
// Returns true if the entity passes flag bit 0 and either fails the gate or hits a solid trace.
extern "C" DECOMP_NOINLINE bool CheckTraceHit_140CC9D20(CFlagCheckEntity* self, void* a, void* b, CTraceResult* tr)
{
    if (self->m_nFlags & 1)
    {
        if (!CheckGate_140CC9EA0(self, a, b, tr))
            return true;
        if (tr->fraction < 1.0f || tr->startsolid != 0 || tr->allsolid != 0)
            return true;
    }
    return false;
}

// @decomp va=0x140dd4bb0 symbol=SetActivePosition_140DD4BB0 status=cleaned name=sub_140dd4bb0 subsys=server_and_world
// Activates the entity state flag and copies the supplied position vector.
extern "C" DECOMP_NOINLINE void SetActivePosition_140DD4BB0(CPosEntity* self, const Vector* pos)
{
    self->m_bActive = 1;
    SetFlag6D54_140DD4800(self, true);
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;
    _ReadWriteBarrier();
    self->m_vecPos.x = x;
    self->m_vecPos.y = y;
    self->m_vecPos.z = z;
}

// @decomp va=0x140d40ee0 symbol=Entity_ClearTimer_140D40EE0 status=cleaned name=sub_140d40ee0 subsys=server_and_world
// Clears the entity timer counter, optionally clears flag 0x20, and cancels the next think callback.
extern "C" DECOMP_NOINLINE void Entity_ClearTimer_140D40EE0(CBaseEnt* self)
{
    self->m_nTimerVal = 0;
    if (self->m_flTimer == 0.0f && (u8(self->m_fFlags5B4 >> 3) & 1) == 0)
        RemoveFlag_140B59DB0(self, 0x20);
    SetNextThink_140B5CEC0(self, -1.0f, 0);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x38) = nullptr;
}

// @decomp va=0x140d37f60 symbol=CNotifyList_vfunc4_140D37F60 status=cleaned name=CNotifyList::vfunc_4 subsys=server_and_world
// Removes all pair entries referencing target using swap-with-last compaction.
extern "C" DECOMP_NOINLINE void CNotifyList_vfunc4_140D37F60(CNotifyList* self, void* target)
{
    for (s32 i = self->m_nCount - 1; i >= 0; i--)
    {
        CNotifyPair* p = &self->m_pData[i];
        if (p->a == target || p->b == target)
        {
            s32 n = self->m_nCount;
            if (n > 0)
            {
                if (i != n - 1)
                    *p = self->m_pData[n - 1];
                self->m_nCount--;
            }
        }
    }
}

// @decomp va=0x140d2d610 symbol=CBaseHelicopter_vfunc496_140D2D610 status=cleaned name=CBaseHelicopter::vfunc_496 subsys=server_and_world
// Draws a debug sphere at the helicopter's world origin when enabled by console variables.
extern "C" DECOMP_NOINLINE void CBaseHelicopter_vfunc496_140D2D610(CBaseEnt* self, float radius)
{
    if (g_pCvar_14241D1C8->m_nValue != 0 &&
        g_CvarObj_14241D000.vtable->Check(&g_CvarObj_14241D000, 0, 2) == 0)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(self);
        DebugDrawSphere_140E03E70(&self->m_absOrigin, radius, 128.0f);
    }
}

} // namespace AgW2CEasyEntities
} // namespace ag_u7

// --- Merged from sv_world_ops_fpprecise_22.cpp ---
namespace ag_u8 {
// Server math conversion helpers, curve/state queries, and Squirrel entity natives.


namespace AgW2CMathAndSq
{

struct Vector
{
    float x, y, z;
};

struct CBaseEnt
{
    u8 pad00[0x230];
    u32 m_iEFlags;       // +0x230
    u8 pad234[0xf4];
    u8 m_transformObj[0x28]; // +0x328
    u8 pad350[0x04];
    u8 m_bBodyActive;    // +0x354
    u8 pad355[0x5b];
    s32 m_nBodyVal;      // +0x3b0
    u8 pad3B4[0x9c];
    Vector m_absOrigin;  // +0x450
};

struct CEntState
{
    u8 pad00[0x14dc];
    s32 m_nMode;       // +0x14dc
    u8 pad14E0[0x68];
    float m_flDefault; // +0x1548
};

struct SQVMInner
{
    u8 pad00[0x4428];
    void* m_pErrorState; // +0x4428
    u8 pad4430[0x08];
    s32 m_nErrorCount;   // +0x4438
};

struct HSquirrelVM
{
    u8 pad00[0x58];
    void* m_stackBase;   // +0x58
    SQVMInner* m_pInner; // +0x60
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8 g_bUseOverride_169582EEC;
    extern float g_flOverrideTime_169582EE8;
    extern float g_flGlobalTime_14D4ED1E8;
    extern u8* g_pWorldCurve_14D4ECEF8;

    float AngleFromDir_1402FE780(const __m128* dir);
    const char* GetEntClassName_140B61E30(CEntState* self);
    void Warning_1408DDB70(const char* fmt, ...);
    float Mode4Func_140C26D60(CEntState* self, float time);

    bool sq_getentity_1410586E0(HSquirrelVM* sqvm, CBaseEnt** outEnt);
    void sq_pushbool_141061CD0(HSquirrelVM* sqvm, bool val);
    void SQ_ReportError_141055B50(void* errorState, HSquirrelVM* sqvm);

    void CalcAbsOrigin_140D00790(CBaseEnt* self);
    bool CheckOrigin_140BFD500(CBaseEnt* self, const Vector* origin, s32 unk);
    void SetBodyVal_140B72690(void* transformObj, s32 unk);
}

// @decomp va=0x140c40e80 symbol=VecToYawDeg_140C40E80 status=cleaned name=sub_140c40e80 subsys=server_and_world
// Converts a 2D direction vector into a yaw angle normalized to [0, 360) degrees.
extern "C" DECOMP_NOINLINE float VecToYawDeg_140C40E80(const Vector* v)
{
    if (v->y == 0.0f && v->x == 0.0f)
        return 0.0f;
    __m128 dir = _mm_shuffle_ps(_mm_set_ss(v->y), _mm_set_ss(v->x), 0);
    float yaw = AngleFromDir_1402FE780(&dir) * 6.2831854820251465f * 57.2957763671875f;
    if (yaw < 0.0f)
        yaw += 360.0f;
    return yaw;
}

// @decomp va=0x140c24ff0 symbol=GetStateFloat_140C24FF0 status=cleaned name=sub_140c24ff0 subsys=server_and_world
// Evaluates a state float using the active override, global, or current world time.
extern "C" DECOMP_NOINLINE float GetStateFloat_140C24FF0(CEntState* self)
{
    float t;
    if (g_bUseOverride_169582EEC)
        t = g_flOverrideTime_169582EE8;
    else if (g_flGlobalTime_14D4ED1E8 != 0.0f)
        t = g_flGlobalTime_14D4ED1E8;
    else
        t = gpGlobals_14D4EC368->curtime;

    if (self->m_nMode == 4)
        return Mode4Func_140C26D60(self, t);
    if (self->m_nMode != 0)
    {
        Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", GetEntClassName_140B61E30(self));
        return 0.0f;
    }
    return self->m_flDefault;
}

// @decomp va=0x140c42e60 symbol=GetCurveFloat_140C42E60 status=cleaned name=sub_140c42e60 subsys=server_and_world
// Remaps an input value through the global world curve parameters when enabled.
extern "C" DECOMP_NOINLINE float GetCurveFloat_140C42E60(float val)
{
    u8* obj = g_pWorldCurve_14D4ECEF8;
    if (!obj[0xb3c])
        return 3.4028234663852886e+38f;
    float b = *reinterpret_cast<float*>(obj + 0xb58);
    float a = *reinterpret_cast<float*>(obj + 0xb54);
    float d = *reinterpret_cast<float*>(obj + 0xb50);
    float c = *reinterpret_cast<float*>(obj + 0xb4c);
    if (a == b)
        return (val - b >= 0.0f) ? d : c;
    float t = (val - a) / (b - a);
    t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(0.0f)));
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    return c + (d - c) * t;
}

// @decomp va=0x140e6d9e0 symbol=SQ_CheckEntOrigin_140E6D9E0 status=cleaned name=sub_140e6d9e0 subsys=server_and_world
// Squirrel native that updates the entity's absolute origin if dirty and pushes the origin check result.
extern "C" DECOMP_NOINLINE s32 SQ_CheckEntOrigin_140E6D9E0(HSquirrelVM* sqvm)
{
    CBaseEnt* ent;
    if (sq_getentity_1410586E0(sqvm, &ent))
    {
        CBaseEnt* e = ent;
        if (u8(e->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(e);
        bool res = CheckOrigin_140BFD500(e, &e->m_absOrigin, 0);
        sq_pushbool_141061CD0(sqvm, res);

        SQVMInner* inner = sqvm->m_pInner;
        if (inner->m_nErrorCount == 0)
            return 1;
        SQ_ReportError_141055B50(inner->m_pErrorState, sqvm);
    }
    return -1;
}

// @decomp va=0x140d18b60 symbol=SQ_UpdateBodyVal_140D18B60 status=cleaned name=sub_140d18b60 subsys=server_and_world
// Squirrel native that synchronizes an entity's body value when active.
extern "C" DECOMP_NOINLINE s32 SQ_UpdateBodyVal_140D18B60(HSquirrelVM* sqvm)
{
    CBaseEnt* ent;
    if (sq_getentity_1410586E0(sqvm, &ent))
    {
        CBaseEnt* e = ent;
        if (e->m_bBodyActive != 0)
        {
            e->m_nBodyVal = e->m_bBodyActive;
            SetBodyVal_140B72690(e->m_transformObj, 0);
        }

        SQVMInner* inner = sqvm->m_pInner;
        if (inner->m_nErrorCount == 0)
            return 0;
        SQ_ReportError_141055B50(inner->m_pErrorState, sqvm);
    }
    return -1;
}

} // namespace AgW2CMathAndSq
} // namespace ag_u8

// --- Merged from sv_world_ops_fpprecise_23.cpp ---
namespace ag_u9 {
// Wave 2c server_and_world entity utilities.


namespace AgW2CMiscEntities
{

struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;    // +0x10
    u8 pad14[0x28];
    s32 gameState3C;  // +0x3c
    u8 pad40[0x38];
    u8* pEdicts;      // +0x78
};

struct CTetherSlot
{
    u8 pad00[0x14];
    float m_flTimer;  // +0x14
    u8 pad18[0x08];
    u32 m_nId;        // +0x20
    u8 pad24[0x04];
};

struct CBaseEnt
{
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict;           // +0x58
    u8 pad5A[0xa86];
    CBaseEnt* m_pOwnerAE0; // +0xae0
};

struct CClassDesc
{
    u8 pad00[0x25a];
    u16 m_wOffset25A;      // +0x25a
};

struct CTitanEnt
{
    u8 pad00[0x15a8];
    CClassDesc* m_pDesc15A8; // +0x15a8
    u8 pad15B0[0x11a0];
    s32 m_nKind2750;         // +0x2750
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    void Dispatch47710_140C7D600(void* a, void* b, void* c, Vector* d);
    void Warning_1408DDB70(const char* fmt, ...);
}

static DECOMP_FORCEINLINE void NetworkStateChanged_Edict(CBaseEnt* ent)
{
    if (ent->m_edict != -1)
    {
        s64 idx = ent->m_edict;
        _InterlockedOr16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
    }
}

// @decomp va=0x140c33110 symbol=Entity_MarkNetworkDirty_140C33110 status=cleaned name=sub_140c33110 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_MarkNetworkDirty_140C33110(CBaseEnt* self)
{
    if (reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2e8 / 8])(self))
    {
        CBaseEnt* target = reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2e8 / 8])(self) ? self : nullptr;
        NetworkStateChanged_Edict(target);
        return;
    }
    if (reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x230 / 8])(self))
    {
        CBaseEnt* target = reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x230 / 8])(self) ? self : nullptr;
        NetworkStateChanged_Edict(target);
        return;
    }
    if (reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2f8 / 8])(self))
    {
        NetworkStateChanged_Edict(self);
        return;
    }
    NetworkStateChanged_Edict(self->m_pOwnerAE0);
}

// @decomp va=0x140c47710 symbol=Wrapper47710_140C47710 status=cleaned name=sub_140c47710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Wrapper47710_140C47710(void* a, void* b, void* c)
{
    Vector tmp;
    Vector copy = tmp;
    Dispatch47710_140C7D600(a, b, c, &copy);
    return a;
}

// @decomp va=0x140cdfcb0 symbol=Entity_IsTetherValid_140CDFCB0 status=cleaned name=sub_140cdfcb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_IsTetherValid_140CDFCB0(u8* self, u32 tetherId)
{
    u32 slot = tetherId & 0xf;
    if (slot < 2)
    {
        CTetherSlot* p = reinterpret_cast<CTetherSlot*>(self + (s64(slot) + 0x94) * 40);
        if (p->m_nId == tetherId && p->m_flTimer > 0.0f)
            return true;
    }
    else
    {
        Warning_1408DDB70("Tether ID %d can never be valid", tetherId);
    }
    return false;
}

// @decomp va=0x140cd75d0 symbol=IsValidTitanTarget_140CD75D0 status=cleaned name=sub_140cd75d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsValidTitanTarget_140CD75D0(CBaseEnt* self, CTitanEnt* target)
{
    if (target && static_cast<u32>(target->m_nKind2750 - 1) > 4)
    {
        if (!reinterpret_cast<bool (*)(CBaseEnt*)>(self->vtable[0x2f0 / 8])(self))
        {
            CClassDesc* desc = target->m_pDesc15A8;
            const char* name = reinterpret_cast<const char*>(desc) + desc->m_wOffset25A + 0x6f8;
            if (strcmp(name, "titan") != 0)
                return false;
        }
        return static_cast<u32>(gpGlobals_14D4EC368->gameState3C - 1) > 1;
    }
    return false;
}

} // namespace AgW2CMiscEntities
} // namespace ag_u9

// --- Merged from sv_world_ops_fpprecise_24.cpp ---
namespace ag_u10 {
// Server script mover yaw control, priority heaps, AI difficulty lookup, and active entity enumeration.


namespace AgW2CMoverAndAI
{

struct Vector
{
    float x, y, z;
};

struct CScriptMover
{
    u8 pad00[0x230];
    u32 m_iEFlags;          // +0x230
    u8 pad234[0x21c];
    Vector m_absOrigin;     // +0x450
    u8 pad45C[0xf64];
    s32 m_nMoveMode;        // +0x13c0
    u8 pad13C4[0x4];
    Vector m_vecGoalPos;    // +0x13c8
    u8 pad13D4[0x1c];
    float m_flGoalYaw;      // +0x13f0
    u8 pad13F4[0x4];
    u8 m_bLockYaw;          // +0x13f8
    u8 pad13F9[0x1d3];
    u8 m_bPhysicsMovement;  // +0x15cc
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
    u8 pad14[0x64];
    u8* pEdicts;   // +0x78
};

struct HeapNode
{
    u8 pad00[0x10];
    float priority; // +0x10
};

struct PointerHeap
{
    HeapNode** data; // +0x00
    u8 pad08[0x04];
    s32 count;       // +0x0c
};

struct TimedSlot
{
    s32 value;
    float expireTime;
};

struct SlotHolder
{
    u8 pad00[0x100];
    TimedSlot slots[2];
};

struct PathNode
{
    u8 pad00[0xf8];
    s32 heapIdx;
};

struct PathHeapEntry
{
    PathNode* node;
    float cost;
    u32 pad0C;
};

struct DifficultyOwner
{
    u8 pad00[0x5a6c];
    s32 m_iDifficulty; // +0x5a6c
    u8 pad5A70[0xd0];
    s32 m_iType;       // +0x5b40
};

struct DifficultyWrapper
{
    u8 pad00[0x08];
    DifficultyOwner* owner; // +0x08
    u8 pad10[0x0c];
    float overrideVal;      // +0x1c
};

struct CEntity
{
    u8 pad00[0x230];
    u32 m_iEFlags;       // +0x230
    u8 pad234[0x265];
    u8 m_bDormant;       // +0x499
};

struct IEntEnum
{
    bool (**vtable)(IEntEnum*, CEntity*);
    CEntity* result;
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    void CalcAbsOrigin_140D00790(void* ent);
    void Warning_1408DDB70(const char* fmt, ...);
    Vector* Entity_GetOrigin_140B38600(CScriptMover* ent);
    float AngleFromDir_1402FE780(const __m128* dir);
    struct EntityRefHolder { void** vtable; };
    struct HandleObj { u8 pad00[0x08]; u32 id; };
    EntityRefHolder* GetEntityRef_140B5E5F0(void* obj);
    Vector* CalcRelativeOffset_140C1C150(Vector* out, HandleObj* parent, const Vector* target);

    extern PathHeapEntry g_PathHeap_16953AED0[];
    extern u8* g_pNpcTypeTable_165E4B850;

    extern void* g_FindMatchingVtbl_1415103E8;
    extern CEntity** g_pEntList_1657894A8;
    extern s32 g_nEntListCount_1657894C0;
}

static DECOMP_FORCEINLINE float ComputeYawDeg(float dy, float dx)
{
    if (dy == 0.0f && dx == 0.0f)
        return 0.0f;
    __m128 vy = _mm_set_ss(dy);
    __m128 vx = _mm_set_ss(dx);
    __m128 dir = _mm_shuffle_ps(vy, vx, 0);
    float yaw = AngleFromDir_1402FE780(&dir) * 6.2831854820251465f * 57.2957763671875f;
    if (yaw < 0.0f)
        yaw += 360.0f;
    return yaw;
}

// @decomp va=0x140c1f6f0 symbol=CScriptMover_MoveToPos_140C1F6F0 status=cleaned name=sub_140c1f6f0 subsys=server_and_world
// Sets a physics-movement script mover goal position and updates its target yaw unless yaw is locked.
extern "C" DECOMP_NOINLINE void CScriptMover_MoveToPos_140C1F6F0(CScriptMover* self, const Vector* target)
{
    if (!self->m_bPhysicsMovement)
    {
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    if (self->m_iEFlags & 1)
    {
        Warning_1408DDB70("Trying to move a script_mover marked for deletion\n");
        return;
    }

    self->m_nMoveMode = 0;
    *reinterpret_cast<u32*>(&self->m_vecGoalPos.x) = *reinterpret_cast<const u32*>(&target->x);
    *reinterpret_cast<u32*>(&self->m_vecGoalPos.y) = *reinterpret_cast<const u32*>(&target->y);
    *reinterpret_cast<u32*>(&self->m_vecGoalPos.z) = *reinterpret_cast<const u32*>(&target->z);
    _ReadWriteBarrier();
    if (!self->m_bLockYaw)
    {
        Vector* cur = Entity_GetOrigin_140B38600(self);
        float dy = target->y - cur->y;
        float dx = target->x - cur->x;
        self->m_flGoalYaw = ComputeYawDeg(dy, dx);
    }
}

// @decomp va=0x140c1fb40 symbol=CScriptMover_ClearYawLock_140C1FB40 status=cleaned name=sub_140c1fb40 subsys=server_and_world
// Unlocks yaw on a physics-movement script mover and recomputes target yaw toward its current goal.
extern "C" DECOMP_NOINLINE void CScriptMover_ClearYawLock_140C1FB40(CScriptMover* self)
{
    if (!self->m_bPhysicsMovement)
    {
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }

    self->m_bLockYaw = 0;
    if (self->m_nMoveMode == 0)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(self);
        float dy = self->m_vecGoalPos.y - self->m_absOrigin.y;
        float dx = self->m_vecGoalPos.x - self->m_absOrigin.x;
        self->m_flGoalYaw = ComputeYawDeg(dy, dx);
    }
}

// @decomp va=0x140ca75d0 symbol=MinHeap_UpdateKey_140CA75D0 status=cleaned name=sub_140ca75d0 subsys=server_and_world
// Sifts an existing node upward in a min-heap after its priority decreases.
extern "C" DECOMP_NOINLINE void MinHeap_UpdateKey_140CA75D0(PointerHeap* heap, HeapNode* target)
{
    s32 idx = 0;
    s32 n = heap->count;
    if (n <= 0)
        return;

    while (idx < n)
    {
        if (heap->data[idx] == target)
        {
            s32 parent = (idx - 1) / 2;
            while (idx > 0 && heap->data[parent]->priority > target->priority)
            {
                heap->data[idx] = heap->data[parent];
                idx = parent;
                parent = (parent - 1) / 2;
            }
            heap->data[idx] = target;
            return;
        }
        idx++;
    }
}

// @decomp va=0x140ca6510 symbol=CAI_HasActiveSlotInRange_140CA6510 status=cleaned name=sub_140ca6510 subsys=server_and_world
// Returns true if either timed AI slot has not expired and holds a value within [minVal, maxVal].
extern "C" DECOMP_NOINLINE bool CAI_HasActiveSlotInRange_140CA6510(SlotHolder* self, s32 minVal, s32 maxVal)
{
    float curtime = gpGlobals_14D4EC368->curtime;
    for (s64 i = 0; i < 2; i++)
    {
        if (self->slots[i].expireTime > curtime && minVal <= self->slots[i].value && self->slots[i].value <= maxVal)
            return true;
    }
    return false;
}

// @decomp va=0x140d63cc0 symbol=PathHeap_SiftUp_140D63CC0 status=cleaned name=sub_140d63cc0 subsys=server_and_world
// Inserts or promotes a pathfinding node upward in the 1-indexed binary min-heap.
extern "C" DECOMP_NOINLINE void PathHeap_SiftUp_140D63CC0(s32 idx, PathNode* node, float cost)
{
    PathHeapEntry* cur = &g_PathHeap_16953AED0[idx];
    while (idx > 1)
    {
        s32 parent = idx / 2;
        PathHeapEntry* par = &g_PathHeap_16953AED0[parent];
        if (cost >= par->cost)
            break;
        *cur = *par;
        cur->node->heapIdx = idx;
        cur = par;
        idx = parent;
    }
    cur->cost = cost;
    cur->node = node;
    node->heapIdx = idx;
}

// @decomp va=0x140ca3140 symbol=CAI_GetDifficultyFloat_140CA3140 status=cleaned name=sub_140ca3140 subsys=server_and_world
// Returns an override float or the NPC table value corresponding to the clamped difficulty level.
extern "C" DECOMP_NOINLINE float CAI_GetDifficultyFloat_140CA3140(DifficultyWrapper* self)
{
    if (self->overrideVal < 0.0f)
    {
        DifficultyOwner* owner = self->owner;
        s32 diff = owner->m_iDifficulty;
        if (diff < 1)
            diff = 1;
        else if (diff > 3)
            diff = 3;

        s32 offset;
        switch (diff)
        {
        case 1:
            offset = 0xa1c;
            break;
        case 2:
            offset = 0xa20;
            break;
        case 3:
            offset = 0xa24;
            break;
        default:
            offset = 0xa1c;
            break;
        }

        u8* entry = g_pNpcTypeTable_165E4B850 + static_cast<s64>(owner->m_iType) * 0x1e10;
        return *reinterpret_cast<float*>(entry + offset);
    }
    return self->overrideVal;
}

// @decomp va=0x140cb4dd0 symbol=FindFirstActiveEntity_140CB4DD0 status=cleaned name=sub_140cb4dd0 subsys=server_and_world
// Iterates the active non-dormant entity list and returns the first match accepted by the enumerator.
extern "C" DECOMP_NOINLINE CEntity* FindFirstActiveEntity_140CB4DD0()
{
    IEntEnum enumerator;
    enumerator.vtable = reinterpret_cast<bool (**)(IEntEnum*, CEntity*)>(&g_FindMatchingVtbl_1415103E8);
    enumerator.result = nullptr;

    s32 count = g_nEntListCount_1657894C0;
    CEntity** list = (count > 0) ? g_pEntList_1657894A8 : nullptr;
    for (s32 i = 0; i < count; i++)
    {
        CEntity* ent = list[i];
        if ((ent->m_iEFlags & 1) == 0 && ent->m_bDormant == 0)
        {
            if (!enumerator.vtable[0](&enumerator, ent))
                break;
        }
        count = g_nEntListCount_1657894C0;
    }
    return enumerator.result;
}

static DECOMP_FORCEINLINE HandleObj* UnwrapRef(void* p)
{
    EntityRefHolder* holder = GetEntityRef_140B5E5F0(p);
    return reinterpret_cast<HandleObj* (*)(EntityRefHolder*)>(holder->vtable[0x258 / 8])(holder);
}

// @decomp va=0x140c1f7f0 symbol=CScriptMover_MoveToRelative_140C1F7F0 status=cleaned name=sub_140c1f7f0 subsys=server_and_world
// Sets a script mover goal position relative to an optional parent entity.
extern "C" DECOMP_NOINLINE void CScriptMover_MoveToRelative_140C1F7F0(CScriptMover* self, const Vector* target, void* parentArg)
{
    if (!self->m_bPhysicsMovement)
    {
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    if (self->m_iEFlags & 1)
    {
        Warning_1408DDB70("Trying to move a script_mover marked for deletion\n");
        return;
    }

    HandleObj* parent = parentArg ? UnwrapRef(parentArg) : nullptr;
    if (parent)
    {
        self->m_nMoveMode = 1;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x13c4) = parent->id;
        Vector tmp;
        Vector* rel = CalcRelativeOffset_140C1C150(&tmp, parent, target);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.x) = *reinterpret_cast<const u32*>(&rel->x);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.y) = *reinterpret_cast<const u32*>(&rel->y);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.z) = *reinterpret_cast<const u32*>(&rel->z);
    }
    else
    {
        self->m_nMoveMode = 0;
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.x) = *reinterpret_cast<const u32*>(&target->x);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.y) = *reinterpret_cast<const u32*>(&target->y);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.z) = *reinterpret_cast<const u32*>(&target->z);
    }
}

} // namespace AgW2CMoverAndAI
} // namespace ag_u10

// --- Merged from sv_world_ops_fpprecise_25.cpp ---
namespace ag_u11 {
// Server radar ping entry updater.


namespace AgW2CRadar
{

struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

struct CBaseEnt
{
    u8 pad00[0x08];
    s32 m_iHandle;      // +0x08
    u8 pad0C[0x4c];
    s16 m_edict;        // +0x58
    u8 pad5A[0x1d6];
    u32 m_iEFlags;      // +0x230
    u32 m_nNetFlags;    // +0x234
    u8 pad238[0x218];
    Vector m_absOrigin; // +0x450
};

struct RadarEntry
{
    s32 hEnt;      // +0x00
    u32 pad04;     // +0x04
    float f1;      // +0x08
    float expire;  // +0x0c
    u32 pad10;     // +0x10
    s32 type;      // +0x14
    Vector origin; // +0x18
    u32 pad24;     // +0x24
};
static_assert(sizeof(RadarEntry) == 0x28, "RadarEntry size");

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8* g_pRadarEntries_14D4ECC58;
    void CalcAbsOrigin_140D00790(CBaseEnt* self);
}

// @decomp va=0x140dbed50 symbol=UpdateRadarPing_140DBED50 status=cleaned name=sub_140dbed50 subsys=server_and_world
// Updates the radar ping entry for an entity unless it is suppressed or a longer ping is active.
extern "C" DECOMP_NOINLINE void UpdateRadarPing_140DBED50(CBaseEnt* self, float f1, float duration, bool force)
{
    if (!g_pRadarEntries_14D4ECC58)
        return;
    RadarEntry* entry = reinterpret_cast<RadarEntry*>(g_pRadarEntries_14D4ECC58) + (self->m_edict + 0x46);
    if (!entry)
        return;
    if (self->m_nNetFlags & 0x8000u)
        return;
    float expire = duration + gpGlobals_14D4EC368->curtime;
    if (!force && entry->expire > expire)
        return;
    if (u8(self->m_iEFlags >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    entry->origin.x = self->m_absOrigin.x;
    entry->origin.y = self->m_absOrigin.y;
    entry->origin.z = self->m_absOrigin.z;
    entry->hEnt = self->m_iHandle;
    _ReadWriteBarrier();
    entry->f1 = f1;
    entry->expire = expire;
    entry->type = 0x4000002;
}

} // namespace AgW2CRadar
} // namespace ag_u11

// --- Merged from sv_world_ops_fpprecise_26.cpp ---
namespace ag_u12 {
// Wave 2D server_and_world (< 400 B) exact matches: entity setters, netvars, spawn points, and AI path nodes.


namespace AgW2DBatch1
{

struct Vec3
{
    float x;
    float y;
    float z;
};

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    u8* pEdicts; // +0x78
};

struct NetVarEntry
{
    u8 pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 pad14[0x0C];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

struct HintData
{
    const char* m_pszName; // +0x00
    Vec3 m_vecOrigin;      // +0x08
    u16 m_nType;           // +0x14
    u16 pad16;
    s32 m_nNode;           // +0x18
    u8 pad1C[0x34];
};
static_assert(sizeof(HintData) == 0x50, "HintData size");

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern NetVarEntry g_NetVars_169509820[];
    extern void* g_pNetVarMgr_1695075E8;

    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void Warning_1408DDB70(const char* fmt, ...);
    void Error_140464C60(const char* fmt, ...);
    bool FindNetVar_140C197B0(const char* name, s32* outIdx);
    void CalcAbsOrigin_140D00790(u8* ent);
    void SpawnPointBase_140E157F0(u8* self);
    void CreateHint_140EFBE70(HintData* data, s32 a, s32 b);
    void* PathNodeCtor_140F29B50(void* mem, s32 idx, const Vec3* pos, float yaw);
}

static __forceinline IMemAlloc* EnsureMemAlloc()
{
    IMemAlloc* p = g_pMemAlloc_14D40B538;
    if (!p)
    {
        p = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = p;
    }
    return p;
}

static __forceinline bool IsFiniteFloat(float v)
{
    u32 bits = *reinterpret_cast<const u32*>(&v);
    return (bits & 0x7F800000u) != 0x7F800000u;
}

static __forceinline void MarkDirty(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        _InterlockedOr16(
            reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(idx) * 2 + 0x40),
            0x200);
    }
}

// @decomp va=0x140c24c40 size=265 status=cleaned symbol=SetRollParams_140C24C40
extern "C" DECOMP_NOINLINE void SetRollParams_140C24C40(u8* ent, float strength, float rollMax, float lookAhead)
{
    if (!IsFiniteFloat(strength))
    {
        Warning_1408DDB70("Roll strength needs to be a valid number.");
        return;
    }
    if (!IsFiniteFloat(rollMax))
    {
        Warning_1408DDB70("Roll max needs to be a valid number.");
        return;
    }
    if (rollMax <= 0.0f)
    {
        Warning_1408DDB70("Roll max needs to be a positive number.");
        return;
    }
    if (!IsFiniteFloat(*reinterpret_cast<float*>(ent + 0x1584)))
    {
        Warning_1408DDB70("Look ahead distance needs to be a valid number.");
        return;
    }
    MarkDirty(ent);
    *reinterpret_cast<float*>(ent + 0x1580) = strength;
    _ReadWriteBarrier();
    MarkDirty(ent);
    *reinterpret_cast<float*>(ent + 0x1584) = lookAhead;
    _ReadWriteBarrier();
    MarkDirty(ent);
    *reinterpret_cast<float*>(ent + 0x1588) = rollMax;
}

// @decomp va=0x140c19a00 size=126 status=cleaned symbol=GetNetVarBool_140C19A00
extern "C" DECOMP_NOINLINE bool GetNetVarBool_140C19A00(const char* name)
{
    s32 idx;
    if (!FindNetVar_140C197B0(name, &idx))
        return false;
    bool res = false;
    if (g_NetVars_169509820[idx].m_nType != 0)
    {
        Warning_1408DDB70("Network var \"%s\" is not a bool", name);
    }
    else
    {
        using GetBoolFn = bool (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetBoolFn**>(g_pNetVarMgr_1695075E8))[0x8C8 / 8](
            g_pNetVarMgr_1695075E8, g_NetVars_169509820[idx].m_nOffset);
    }
    return res;
}

// @decomp va=0x140c19a80 size=128 status=cleaned symbol=GetNetVarTime_140C19A80
extern "C" DECOMP_NOINLINE float GetNetVarTime_140C19A80(const char* name)
{
    s32 idx;
    if (!FindNetVar_140C197B0(name, &idx))
        return 0.0f;
    float res = 0.0f;
    if (g_NetVars_169509820[idx].m_nType != 6)
    {
        Warning_1408DDB70("Network var \"%s\" is not a time", name);
    }
    else
    {
        using GetTimeFn = float (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetTimeFn**>(g_pNetVarMgr_1695075E8))[0x8E0 / 8](
            g_pNetVarMgr_1695075E8, g_NetVars_169509820[idx].m_nOffset);
    }
    return res;
}

// @decomp va=0x140cde900 size=96 status=cleaned symbol=RecordSlotOrigin_140CDE900
extern "C" DECOMP_NOINLINE void RecordSlotOrigin_140CDE900(u8* self, s32 idx, s32 val)
{
    s64 i = idx;
    *reinterpret_cast<s32*>(self + i * 4 + 0x17AC) = val;
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    Vec3* dst = reinterpret_cast<Vec3*>(self + i * 12 + 0x17C0);
    Vec3* src = reinterpret_cast<Vec3*>(self + 0x450);
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

// @decomp va=0x140e190f0 size=144 status=cleaned symbol=CNPCProwlerSpawnPoint_vfunc_29_140E190F0
extern "C" DECOMP_NOINLINE void CNPCProwlerSpawnPoint_vfunc_29_140E190F0(u8* self)
{
    SpawnPointBase_140E157F0(self);
    HintData hint;
    memset(&hint, 0, sizeof(hint));
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    hint.m_vecOrigin.x = *reinterpret_cast<float*>(self + 0x450);
    hint.m_vecOrigin.y = *reinterpret_cast<float*>(self + 0x454);
    hint.m_vecOrigin.z = *reinterpret_cast<float*>(self + 0x458);
    hint.m_nType = 0x67;
    hint.m_pszName = "hint_prowler_spawn";
    hint.m_nNode = -1;
    CreateHint_140EFBE70(&hint, 0, 0);
}

// @decomp va=0x140f1cf70 size=300 status=cleaned symbol=CAI_Network_AddPathNode_140F1CF70
extern "C" DECOMP_NOINLINE void* CAI_Network_AddPathNode_140F1CF70(u8* self, const Vec3* pos, float yaw)
{
    void** nodes = *reinterpret_cast<void***>(self + 0x1070);
    if (!nodes || !nodes[0])
    {
        if (nodes)
            EnsureMemAlloc()->Free(nodes);
        *reinterpret_cast<void**>(self + 0x1070) = EnsureMemAlloc()->Alloc(0xFA00);
    }
    if (*reinterpret_cast<s32*>(self + 0x1068) >= 0x1F40)
    {
        Error_140464C60("Too many path nodes in map (more than %d)\n", 0x1F40);
        return nullptr;
    }
    void* mem = EnsureMemAlloc()->Alloc(0xA8);
    void* node = mem ? PathNodeCtor_140F29B50(mem, *reinterpret_cast<s32*>(self + 0x1068), pos, yaw) : nullptr;
    s64 idx = *reinterpret_cast<s32*>(self + 0x1068);
    (*reinterpret_cast<void***>(self + 0x1070))[idx] = node;
    idx = *reinterpret_cast<s32*>(self + 0x1068);
    *reinterpret_cast<s32*>(self + 0x1068) = static_cast<s32>(idx + 1);
    return (*reinterpret_cast<void***>(self + 0x1070))[idx];
}

} // namespace AgW2DBatch1
} // namespace ag_u12

// --- Merged from sv_world_ops_fpprecise_27.cpp ---
namespace ag_u13 {
// Wave 2D server_and_world (< 400 B) exact matches batch 2: rating grid, fraction query, and precache.


namespace AgW2DBatch2
{

struct Vec3
{
    float x;
    float y;
    float z;
};

struct RateGrid
{
    u8 m_data[0x1800];
};

struct ConVarPtr
{
    u8 pad00[0x6C];
    s32 m_nVal;
};

extern "C"
{
    extern u8 g_bRatingsStarted_14D4ECC63;
    extern u8* g_pRatingEnt_14D4ECCC8;
    extern ConVarPtr* g_pPrecacheCvar_14231B898;
    extern u8 g_bAllowPrecache_14D4E6F1B;
    extern u32 g_dwMainThread_1641E443C;
    extern void* g_pEngineServer_14D4EC388;

    u32 (__stdcall *__imp_GetCurrentThreadId_141296978)();
    void Warning_1408DDB70(const char* fmt, ...);
    void CalcAbsOrigin_140D00790(u8* ent);
    void BuildRateGrid_140E17130(Vec3* origin, RateGrid* outGrid);
    void RatePos_140E185E0(u8* slot, Vec3* origin, s32 a, s32 b, bool isCurrent, float dist);
    float Sub_cc5940_140CC5940(u8* self, void* target, s32 idx);
    float Sub_b4cbf0_140B4CBF0(u8* self, void* target, s32 idx);
    void PrecacheModelPost_140CFD4C0(s32 idx);
}

// @decomp va=0x140e18880 size=214 status=cleaned symbol=RatePosGrid_140E18880
extern "C" DECOMP_NOINLINE void RatePosGrid_140E18880(u8* self, s32 a, s32 slotIdx, float dist)
{
    if (!g_bRatingsStarted_14D4ECC63)
        Warning_1408DDB70("Must start ratings");
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    struct { u8 pad[0x10]; RateGrid g; } wrap;
    BuildRateGrid_140E17130(reinterpret_cast<Vec3*>(self + 0x450), &wrap.g);
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    s64 i = slotIdx;
    bool isCurrent = (g_pRatingEnt_14D4ECCC8 == self);
    RatePos_140E185E0(wrap.g.m_data + i * 0x30, reinterpret_cast<Vec3*>(self + 0x450), a, slotIdx, isCurrent, dist);
}

// @decomp va=0x140cc59d0 size=130 status=cleaned symbol=GetTargetFraction_140CC59D0
extern "C" DECOMP_NOINLINE float GetTargetFraction_140CC59D0(u8* self, void* target, s32 idx)
{
    if (!target)
        return 0.0f;
    using CheckFn = bool (__fastcall*)(u8*);
    if ((*reinterpret_cast<CheckFn**>(self))[0x3C0 / 8](self))
        return 0.0f;
    float denom = Sub_cc5940_140CC5940(self, target, idx);
    if (denom > 0.0f)
        return Sub_b4cbf0_140B4CBF0(self, target, idx) / denom;
    return 0.0f;
}

// @decomp va=0x140cfdcc0 size=148 status=cleaned symbol=PrecacheModelByName_140CFDCC0
extern "C" DECOMP_NOINLINE s32 PrecacheModelByName_140CFDCC0(const char* name)
{
    if (!name || !name[0])
        return -1;
    using IsPrecachedFn = bool (__fastcall*)(void*, const char*);
    if (!(*reinterpret_cast<IsPrecachedFn**>(g_pEngineServer_14D4EC388))[0x40 / 8](g_pEngineServer_14D4EC388, name))
    {
        if (!g_bAllowPrecache_14D4E6F1B && g_pPrecacheCvar_14231B898->m_nVal != 0)
        {
            Warning_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                name, "PrecacheModel", name);
        }
        if (__imp_GetCurrentThreadId_141296978() != g_dwMainThread_1641E443C)
            return -1;
    }
    using PrecacheFn = s32 (__fastcall*)(void*, const char*);
    s32 idx = (*reinterpret_cast<PrecacheFn**>(g_pEngineServer_14D4EC388))[0x38 / 8](g_pEngineServer_14D4EC388, name);
    if (idx != -1)
        PrecacheModelPost_140CFD4C0(idx);
    return idx;
}

} // namespace AgW2DBatch2
} // namespace ag_u13

// --- Merged from sv_world_ops_fpprecise_28.cpp ---
namespace ag_u14 {
// Wave 2D Batch 3: Exact matches promoted from server_and_world (< 400 B).


namespace AgW2DBatch3
{

struct Vec3 { float x, y, z; };

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

struct SQObj { u32 type; u32 pad; s32 val; u32 pad2; };
struct SQVM { u8 pad0[0x58]; SQObj* base; };
struct WeaponSettingDesc { const char* name; const char* enumType; u8 pad[0x10]; };
struct WeaponEnumEntry { s32 id; u32 pad[3]; };

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern WeaponSettingDesc g_WeaponSettings_165C41D60[];
    extern WeaponEnumEntry g_WeaponEnumIds_141725B38[];

    Vec3* GetEyePos_140E9B940(u8* self, Vec3* out);
    bool CheckRange_140EC8C30(u8* self, u8* target, Vec3* eye, float frac, bool flag);
    bool CheckWeaponSetting_140C73A70(SQVM* vm, u8* ctx, s32 idx, u8* out, u8 mode);
    void Warning_1408DDB70(const char* fmt, ...);
    void* GetTarget_140EA46A0(u8* self);
    bool CheckLOS_140EF4750(Vec3* from, void* target, float range, Vec3* out1, float* out2);
}

// @decomp va=0x140d70fb0 size=180 status=cleaned symbol=AI_CheckEnemyInRange_140D70FB0
extern "C" DECOMP_NOINLINE s32 AI_CheckEnemyInRange_140D70FB0(u8* self)
{
    if (!*reinterpret_cast<void**>(self + 0x5ED8))
        return 0x71;
    using GetTargetFn = u8* (__fastcall*)(u8*);
    u8* target = (*reinterpret_cast<GetTargetFn**>(self))[0x3F8 / 8](self);
    if (!target)
        return 0;
    u32 flags = *reinterpret_cast<u32*>(self + 0x5A34);
    if (!(u8(flags >> 6) & 1))
        return 0;
    if (u8(flags >> 24) & 1)
        return 0;
    *reinterpret_cast<float*>(self + 0x5D08) = gpGlobals_14D4EC368->curtime;
    Vec3 eye;
    Vec3* pEye = GetEyePos_140E9B940(self, &eye);
    if (!CheckRange_140EC8C30(self, target, pEye, 0.5f, true))
        return 0;
    *reinterpret_cast<float*>(target + 0x220) = gpGlobals_14D4EC368->curtime;
    return 0x38;
}

// @decomp va=0x140c73c00 size=165 status=cleaned symbol=SQ_GetWeaponSettingEnum_140C73C00
extern "C" DECOMP_NOINLINE s32 SQ_GetWeaponSettingEnum_140C73C00(SQVM* vm, u8* ctx, s32 unused, s32 expectId)
{
    SQObj* args = vm->base;
    s32 idx = -1;
    u32 t = args[1].type;
    if (t & 0x04000000u)
    {
        if (t == 0x05000004u)
            idx = static_cast<s32>(*reinterpret_cast<float*>(&args[1].val));
        else
            idx = args[1].val;
    }
    if (!CheckWeaponSetting_140C73A70(vm, ctx, idx, ctx, 8))
        return 0;
    WeaponSettingDesc* entry = &g_WeaponSettings_165C41D60[idx];
    if (expectId >= 0 && expectId != g_WeaponEnumIds_141725B38[idx - 0x39a].id)
    {
        Warning_1408DDB70("Weapon setting '%s' is enum type '%s', not the type provided.\n", entry->name, entry->enumType);
    }
    return 1;
}

// @decomp va=0x140d719e0 size=161 status=cleaned symbol=CNPC_Goliath_vfunc_461_140D719E0
extern "C" DECOMP_NOINLINE void CNPC_Goliath_vfunc_461_140D719E0(u8* self)
{
    u8* cfg = *reinterpret_cast<u8**>(self + 0x5ED8);
    float val = *reinterpret_cast<float*>(self + 0x5BA0);
    if (val < *reinterpret_cast<float*>(cfg + 0x224C) || val > *reinterpret_cast<float*>(cfg + 0x2250))
    {
        *reinterpret_cast<u32*>(self + 0x5A34) |= 0x1000000u;
        return;
    }
    void* target = GetTarget_140EA46A0(self);
    Vec3 eye;
    Vec3 out1;
    float out2;
    if (!CheckLOS_140EF4750(GetEyePos_140E9B940(self, &eye), target, *reinterpret_cast<float*>(cfg + 0x1C30), &out1, &out2))
        *reinterpret_cast<u32*>(self + 0x5A34) |= 0x1000000u;
}

} // namespace AgW2DBatch3
} // namespace ag_u14

// --- Merged from sv_world_ops_fpprecise_29.cpp ---
namespace ag_u15 {
// Server and world math clamps, half-space checks, and IMemAlloc container cleanup.


namespace AgW2DWave1
{

struct Vec3
{
    float x, y, z;
};

struct CPlaneEnt
{
    u8 pad00[0x230];
    u32 m_iEFlags;       // +0x230
    u8 pad234[0x1CC];
    Vec3 m_planeNormal;  // +0x400 (stride 0x10)
    float pad40C;
    float m_planeY;      // +0x410
    u8 pad414[0x0C];
    float m_planeZ;      // +0x420
    u8 pad424[0x18C];
    float m_flPlaneDist; // +0x5B0
};

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct StrItem32
{
    const char* m_pszStr;
    u64 pad08;
    u64 pad10;
    s64 m_nLen;
};
static_assert(sizeof(StrItem32) == 0x20, "StrItem32 stride");

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    extern u8 g_vtbl_Base_1414D92F8[];
    extern void* g_pFileSys_14D40B390;

    void CalcAbsOrigin_140D00790(CPlaneEnt* self);
    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void Dtor_489ff0_140489FF0(void* sub);
    void BaseDtor_bbf470_140BBF470(void* self);
    void FindFiles_c936a0_140C936A0(void* outVec, const char* dir, s32 flag, const char* ext, bool b);
    void FreeStrVec_1e2e60_1401E2E60(void* vec);
}

struct UtlMem
{
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = CreateGlobalMemAlloc_140462930();
                    pMem = m_pMemory;
                    g_pMemAlloc_14D40B538 = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

    __forceinline ~UtlMem()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = CreateGlobalMemAlloc_140462930();
                    pMem = m_pMemory;
                    g_pMemAlloc_14D40B538 = pAlloc;
                }
                pAlloc->Free(pMem);
            }
        }
    }
};

struct Obj_c0c840
{
    void* vtbl;
    u8 pad08[0x28];
    UtlMem m_mem30; // +0x30
};

static __forceinline void ClampAxis(float* x)
{
    float v = *x;
    *x = (v < -65535.0f) ? -65535.0f : ((v > 65535.0f) ? 65535.0f : v);
}

// @decomp va=0x140e39820 size=94 status=cleaned symbol=ClampVector65535_140E39820
extern "C" DECOMP_NOINLINE void ClampVector65535_140E39820(Vec3* v)
{
    ClampAxis(&v->x);
    ClampAxis(&v->y);
    ClampAxis(&v->z);
}

// @decomp va=0x140c42d50 size=160 status=cleaned symbol=CheckPlaneHalfSpace_140C42D50
extern "C" DECOMP_NOINLINE bool CheckPlaneHalfSpace_140C42D50(CPlaneEnt* self, s32, const Vec3* dir)
{
    float dist = self->m_flPlaneDist;
    if (dist != 0.0f)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(self);
        float dot = self->m_planeNormal.x * dir->x + self->m_planeY * dir->y + self->m_planeZ * dir->z;
        if (dist * dot > 0.0f || dot * dot < dist * dist)
            return false;
    }
    return true;
}

// @decomp va=0x140c0c840 size=184 status=cleaned symbol=UtlMemOwner_Dtor_140C0C840
extern "C" DECOMP_NOINLINE void UtlMemOwner_Dtor_140C0C840(Obj_c0c840* self)
{
    Dtor_489ff0_140489FF0(&self->m_mem30);
    self->m_mem30.Purge();
    self->m_mem30.Purge();
    self->vtbl = g_vtbl_Base_1414D92F8;
    BaseDtor_bbf470_140BBF470(self);
}

// @decomp va=0x140c93f80 size=305 status=cleaned symbol=RemoveExcessRpakFiles_140C93F80
extern "C" DECOMP_NOINLINE void RemoveExcessRpakFiles_140C93F80(const char* dir, s32 unused, s32 maxCount)
{
    struct { UtlMem m; s32 c; } files;
    files.m.m_pMemory = nullptr;
    files.m.m_nAllocCount = 0;
    files.m.m_nGrowSize = 0;
    files.c = 0;
    FindFiles_c936a0_140C936A0(&files, dir, 0, "rpak", false);
    if (files.c > maxCount)
    {
        for (s32 i = 0; i < files.c; ++i)
        {
            StrItem32* item = static_cast<StrItem32*>(files.m.m_pMemory) + i;
            const char* name = "";
            if (item->m_nLen != 0)
                name = item->m_pszStr;
            using RmFn = void (__fastcall*)(void*, const char*, s32);
            (*reinterpret_cast<RmFn**>(g_pFileSys_14D40B390))[0xA0 / 8](g_pFileSys_14D40B390, name, 0);
        }
    }
    FreeStrVec_1e2e60_1401E2E60(&files);
    files.m.Purge();
}

} // namespace AgW2DWave1
} // namespace ag_u15

// --- Merged from sv_world_ops_fpprecise_30.cpp ---
namespace ag_u16 {
// Server weapon keyfield asset getters and entity dissolve precache.

namespace AgW2EWeaponAndPrecache {

struct WeaponFieldResult {
    const char* m_pszValue;
    u8 pad08[0x06];
    u16 m_nType;
};

struct ConVarPtr {
    u8 pad00[0x6C];
    s32 m_nVal;
};

extern "C" {
extern void* g_pEngineServer_14D4EC388;
extern u8 g_bAllowPrecache_14D4E6F1B;
extern ConVarPtr* g_pPrecacheCvar_14231B898;
extern u32 g_dwMainThread_1641E443C;

WeaponFieldResult* __fastcall sub_140c47e90(WeaponFieldResult* out, const char* weapon, const void* mods, const char* field);
void Warning_1408DDB70(const char* fmt, ...);
u32 (__stdcall* __imp_GetCurrentThreadId_141296978)();
s32 __fastcall PrecacheModel_140cfdcc0(const char* name);
void __fastcall PrecacheModelPost_140CFD4C0(s32 idx);
}

// @decomp va=0x140c482a0 size=111 status=cleaned symbol=sub_140c482a0
extern "C" DECOMP_NOINLINE const char** sub_140c482a0(const char** out, const char* weapon, const void* mods, const char* field) {
    WeaponFieldResult res;
    sub_140c47e90(&res, weapon, mods, field);
    if (res.m_nType == 0) {
        *out = "";
        return out;
    }
    if (res.m_nType != 0x22) {
        Warning_1408DDB70("%s: Field %s for weapon %s is not an asset.", "GetWeaponInfoFileKeyFieldAsset_WithMods_Global", field, weapon);
        *out = "";
        return out;
    }
    *out = res.m_pszValue;
    return out;
}

// @decomp va=0x140c48220 size=117 status=cleaned symbol=sub_140c48220
extern "C" DECOMP_NOINLINE const char** sub_140c48220(const char** out, const char* weapon, const char* field) {
    WeaponFieldResult res;
    sub_140c47e90(&res, weapon, nullptr, field);
    if (res.m_nType == 0) {
        *out = "";
        return out;
    }
    if (res.m_nType != 0x22) {
        Warning_1408DDB70("%s: Field %s for weapon %s is not an asset.", "GetWeaponInfoFileKeyFieldAsset_Global", field, weapon);
        *out = "";
        return out;
    }
    *out = res.m_pszValue;
    return out;
}

// @decomp va=0x140d360c0 size=159 status=cleaned symbol=CEntityDissolve_vfunc_24
extern "C" DECOMP_NOINLINE void CEntityDissolve_vfunc_24(u8* self) {
    const char* model = *reinterpret_cast<const char**>(self + 0x68);
    if (!model) {
        const char* name = "sprites/blueglow1.vmt";
        using IsPrecachedFn = bool (__fastcall*)(void*, const char*);
        if (!(*reinterpret_cast<IsPrecachedFn**>(g_pEngineServer_14D4EC388))[0x40 / 8](g_pEngineServer_14D4EC388, name)) {
            if (!g_bAllowPrecache_14D4E6F1B && g_pPrecacheCvar_14231B898->m_nVal != 0) {
                Warning_1408DDB70(
                    "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                    name, "PrecacheModel", name);
            }
            if (__imp_GetCurrentThreadId_141296978() != g_dwMainThread_1641E443C)
                return;
        }
        using PrecacheFn = s32 (__fastcall*)(void*, const char*);
        s32 idx = (*reinterpret_cast<PrecacheFn**>(g_pEngineServer_14D4EC388))[0x38 / 8](g_pEngineServer_14D4EC388, name);
        if (idx != -1)
            PrecacheModelPost_140CFD4C0(idx);
    } else {
        PrecacheModel_140cfdcc0(model);
    }
}

} // namespace AgW2EWeaponAndPrecache
} // namespace ag_u16

// --- Merged from sv_world_ops_fpprecise_31.cpp ---
namespace ag_u17 {
// Server timestamp offset calculation helper.
typedef unsigned int u32;
typedef long long s64;

struct ConVarFloat {
    unsigned char pad00[0x68];
    float m_val; // 0x68
};

extern "C" {
    extern ConVarFloat* g_cvar_142388778; // 0x142388778
    void __cdecl sub_1411bbd44(s64* out); // 0x1411bbd44
}

extern "C" {

// @decomp va=0x140c68120 size=87 status=cleaned symbol=sub_140c68120
s64 __fastcall sub_140c68120() {
    s64 t;
    sub_1411bbd44(&t);
    float hrs = g_cvar_142388778->m_val;
    if (hrs == 0.0f)
        return static_cast<u32>(t);
    t += static_cast<s64>(hrs * 24.0f * 60.0f * 60.0f);
    return t;
}

} // extern "C"
} // namespace ag_u17
