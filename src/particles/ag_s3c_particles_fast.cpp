// Wave 3 (< 400 B) particles subsystem helpers compiled with default flags (/fp:fast).

#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

struct Vec3
{
    float x;
    float y;
    float z;
};

struct Matrix3x4
{
    float m[3][4];
};

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    u16 flags[1];
};

struct GlobalVars
{
    u8              pad_00[0x78];
    DirtyFlagTable* dirty; // +0x78
};

struct SQObject
{
    u32 type;
    u32 pad04;
    u64 value;
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct ScriptDamageInfo
{
    u8  pad_00[0x34];
    u16 sourceId; // +0x34
    u8  pad_36[0x3e];
    u32 flags;    // +0x74
};

struct ScriptDamageWrap
{
    ScriptDamageInfo* mutableInfo; // +0x00
    ScriptDamageInfo* info;        // +0x08
};

struct DamageSourceEntry
{
    u8    pad_00[0x06];
    char  name[0x692];
    float scale; // +0x698
};

struct PhysFrame
{
    u8        pad_00[0x60];
    Matrix3x4 rot; // +0x60
};

struct PhysJoint
{
    u8         pad_00[0x40];
    PhysFrame* frameA; // +0x40
    u8         pad_48[0x10];
    PhysFrame* frameB; // +0x58
    u8         pad_60[0x60];
    Vec3       localA; // +0xc0
    u32        pad_cc;
    Vec3       localB; // +0xd0
    u32        pad_dc;
    u8         pad_e0[0x10];
    Vec3       axisX;  // +0xf0
    u32        pad_fc;
    Vec3       axisY;  // +0x100
};

struct StudioHdrWrap
{
    u8  pad_00[0x08];
    u8* hdr; // +0x08
};

extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" void*       g_DamageSources_142391238;
extern "C" u8          g_ScriptDamageInfoType_142348d70[];
extern "C" u8          g_RngObj_14241d000[];
extern "C" void*       g_pModelInfo_14d4ec360;
extern "C" Vec3        g_VecZero_167215060;
extern "C" Vec3        g_AngZero_167215070;

extern "C" void*             sq_getinstance_141056980(void* vm, SQObject* obj, void* typeTag);
extern "C" u16               DamageSource_InvalidId_140c73030();
extern "C" void              Warning_1408ddb70(const char* fmt, ...);
extern "C" float             Atan2Vec_1402fe780(const __m128* v);
extern "C" void              Coll_GetMatrix_140b72d70(void* coll, const Vec3* local, Vec3* out);
extern "C" bool              SQDbgServer_BlockingSend_140b25200(void* self, const char* buf, s32 len);
extern "C" void*             CopyMem_14119e100(void* dst, const void* src, size_t n);
extern "C" void              CBaseAnimating__LockStudioHdr(void* self);
extern "C" const char*       Entity_GetDebugName_140b61e30(void* ent);
extern "C" void              Entity_SetParent_140ce6680(void* ent, void* parent, s32 flags, s32 bone);
extern "C" void              Entity_SetLocalOrigin_140d02110(void* ent, const Vec3* pos);
extern "C" void              Entity_SetLocalAngles_140d02300(void* ent, const Vec3* ang);

static FORCEINLINE ScriptDamageWrap* GetDamageInfo(SQObject* obj)
{
    if (obj)
        return static_cast<ScriptDamageWrap*>(sq_getinstance_141056980(obj, obj, g_ScriptDamageInfoType_142348d70));
    return nullptr;
}

static FORCEINLINE bool IsFlagSet(u32 flags, u32 mask)
{
    return (flags & mask) != 0;
}

static FORCEINLINE void MarkEntityDirty(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        DirtyFlagTable* dt = g_pGlobals_14d4ec368->dirty;
        _InterlockedOr16(reinterpret_cast<short*>(&dt->flags[idx]), 0x200);
    }
}

// @decomp va=0x140bb2fa0 symbol=ScriptDamageInfo_GetSourceScale_140BB2FA0 status=cleaned name=sub_140bb2fa0 subsys=particles
extern "C" DECOMP_NOINLINE float ScriptDamageInfo_GetSourceScale_140BB2FA0(SQObject* obj)
{
    ScriptDamageWrap* wrap = GetDamageInfo(obj);
    if (!wrap)
    {
        Warning_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return 0.0f;
    }
    ScriptDamageInfo* info = wrap->info;
    if (info)
    {
        u16 id = info->sourceId;
        if (id != DamageSource_InvalidId_140c73030())
        {
            auto* tbl = reinterpret_cast<u8*>(g_DamageSources_142391238);
            auto* entry = *reinterpret_cast<DamageSourceEntry**>(tbl + static_cast<u32>(id) * 0x18 + 0x10);
            if (entry)
                return entry->scale;
        }
    }
    return 1.0f;
}

// @decomp va=0x140b8ade0 symbol=CGameMovement_SetMoveTarget_140B8ADE0 status=cleaned name=CGameMovement::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE void CGameMovement_SetMoveTarget_140B8ADE0(u8* self, u8* ent)
{
    if (!IsFlagSet(*reinterpret_cast<u32*>(ent + 0x234), 1u << 7))
        *reinterpret_cast<u8**>(self + 0x08) = ent;
}

// @decomp va=0x140f74a90 symbol=PhysJoint_GetAngle_140F74A90 status=cleaned name=sub_140f74a90 subsys=particles
extern "C" DECOMP_NOINLINE float PhysJoint_GetAngle_140F74A90(PhysJoint* self)
{
    PhysFrame* fb = self->frameB;
    float x = self->localB.x, y = self->localB.y, z = self->localB.z;
    float bx = x * fb->rot.m[0][0] + y * fb->rot.m[0][1] + z * fb->rot.m[0][2];
    float by = x * fb->rot.m[1][0] + y * fb->rot.m[1][1] + z * fb->rot.m[1][2];
    float bz = x * fb->rot.m[2][0] + y * fb->rot.m[2][1] + z * fb->rot.m[2][2];

    PhysFrame* fa = self->frameA;
    float lx = bx * fa->rot.m[0][0] + by * fa->rot.m[1][0] + bz * fa->rot.m[2][0];
    float ly = bx * fa->rot.m[0][1] + by * fa->rot.m[1][1] + bz * fa->rot.m[2][1];
    float lz = bx * fa->rot.m[0][2] + by * fa->rot.m[1][2] + bz * fa->rot.m[2][2];

    float d1 = lx * self->axisX.x + ly * self->axisX.y + lz * self->axisX.z;
    float d2 = lx * self->axisY.x + ly * self->axisY.y + lz * self->axisY.z;
    __m128 v = _mm_shuffle_ps(_mm_set_ss(d2), _mm_set_ss(d1), 0);
    return Atan2Vec_1402fe780(&v) * -6.28318548f;
}

// @decomp va=0x140b73890 symbol=Coll_RandomPointInBox_140B73890 status=cleaned name=sub_140b73890 subsys=particles
extern "C" DECOMP_NOINLINE void Coll_RandomPointInBox_140B73890(u8* coll, const Vec3* lo, const Vec3* hi, Vec3* out)
{
    using RandFn = float (*)(void*, float, float);
    void** rngVtbl = *reinterpret_cast<void***>(g_RngObj_14241d000);
    float rx = reinterpret_cast<RandFn>(rngVtbl[2])(g_RngObj_14241d000, lo->x, hi->x);
    rngVtbl = *reinterpret_cast<void***>(g_RngObj_14241d000);
    float ry = reinterpret_cast<RandFn>(rngVtbl[2])(g_RngObj_14241d000, lo->y, hi->y);
    rngVtbl = *reinterpret_cast<void***>(g_RngObj_14241d000);
    float rz = reinterpret_cast<RandFn>(rngVtbl[2])(g_RngObj_14241d000, lo->z, hi->z);
    Vec3* mins = reinterpret_cast<Vec3*>(coll + 0x10);
    Vec3* maxs = reinterpret_cast<Vec3*>(coll + 0x1c);
    Vec3 local;
    local.x = mins->x + (maxs->x - mins->x) * rx;
    local.y = mins->y + (maxs->y - mins->y) * ry;
    local.z = mins->z + (maxs->z - mins->z) * rz;
    reinterpret_cast<void (*)(void*, const Vec3*, Vec3*)>(Coll_GetMatrix_140b72d70)(coll, &local, out);
}

// @decomp va=0x140b25130 symbol=SQDbgServer_SendString_140B25130 status=cleaned name=sub_140b25130 subsys=particles
extern "C" DECOMP_NOINLINE bool SQDbgServer_SendString_140B25130(u8* self, const char* str)
{
    s32 len = static_cast<s32>(std::strlen(str));
    u32 cur = *reinterpret_cast<u32*>(self + 0x1314);
    if (cur + static_cast<u32>(len) > 0x400u)
    {
        if (cur != 0)
        {
            if (SQDbgServer_BlockingSend_140b25200(self, reinterpret_cast<const char*>(self + 0xf14), static_cast<s32>(cur)))
            {
                cur = 0;
                *reinterpret_cast<u32*>(self + 0x1314) = 0;
            }
            else
                return false;
        }
        if (cur + static_cast<u32>(len) > 0x400u)
            return SQDbgServer_BlockingSend_140b25200(self, str, len);
    }
    CopyMem_14119e100(self + 0xf14 + cur, str, len);
    *reinterpret_cast<u32*>(self + 0x1314) += len;
    return true;
}

// @decomp va=0x140b4f2e0 symbol=CBaseAnimating_GetBodygroupCount_140B4F2E0 status=cleaned name=sub_140b4f2e0 subsys=particles
extern "C" DECOMP_NOINLINE s32 CBaseAnimating_GetBodygroupCount_140B4F2E0(u8* self, s32 group)
{
    if (!*reinterpret_cast<StudioHdrWrap**>(self + 0xfd8))
    {
        using GetFn = void* (*)(void*, s32);
        s32 modelIdx = *reinterpret_cast<s16*>(self + 0xde);
        if (reinterpret_cast<GetFn>((*reinterpret_cast<void***>(g_pModelInfo_14d4ec360))[1])(g_pModelInfo_14d4ec360, modelIdx))
            CBaseAnimating__LockStudioHdr(self);
    }
    StudioHdrWrap* wrap = *reinterpret_cast<StudioHdrWrap**>(self + 0xfd8);
    if (!wrap || !wrap->hdr)
        wrap = nullptr;
    if (group < 0 || group >= *reinterpret_cast<s32*>(wrap->hdr + 0xec))
    {
        Warning_1408ddb70("Body group index must be in [0, %i)", *reinterpret_cast<s32*>(wrap->hdr + 0xec));
        return -1;
    }
    s32 off = *reinterpret_cast<s32*>(wrap->hdr + 0xf0);
    return *reinterpret_cast<s32*>(wrap->hdr + off + static_cast<s64>(group) * 0x10 + 4);
}

// @decomp va=0x140bfe2e0 symbol=Player_FollowSkydiver_140BFE2E0 status=cleaned name=sub_140bfe2e0 subsys=particles
extern "C" DECOMP_NOINLINE void Player_FollowSkydiver_140BFE2E0(u8* self, u8* target)
{
    if (*reinterpret_cast<s32*>(self + 0x7b60) == 0)
    {
        Warning_1408ddb70("Player (%s) not currently skydiving", Entity_GetDebugName_140b61e30(self));
        return;
    }
    if (!target)
    {
        Warning_1408ddb70("No entity given to follow");
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(target);
    if (!reinterpret_cast<bool (*)(u8*)>(vtbl[0x2e8 / 8])(target))
    {
        Warning_1408ddb70("Given entity to follow is not a player (%s)", Entity_GetDebugName_140b61e30(target));
        return;
    }
    s32 bone = 0;
    if (*reinterpret_cast<s32*>(self + 0x2f8) == 0)
        bone = *reinterpret_cast<s32*>(self + 0x2fc);
    Entity_SetParent_140ce6680(self, target, 0, bone);
    Entity_SetLocalOrigin_140d02110(self, &g_VecZero_167215060);
    Entity_SetLocalAngles_140d02300(self, &g_AngZero_167215070);
    MarkEntityDirty(self);
    self[0x7ba0] = 1;
}
