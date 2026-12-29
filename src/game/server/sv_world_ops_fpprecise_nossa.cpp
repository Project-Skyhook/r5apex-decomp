// @decomp-flags /fp:precise /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sv_world_ops_fpprecise_nossa.cpp ---
namespace ag_u0 {
// Server entity script binding: offset mode query.

namespace AgNm1ServerNoSSA
{
struct SqVM
{
    u8 pad00[0x60];
    u8* m_pSharedState; // +0x60
};
} // namespace AgNm1ServerNoSSA

extern "C" bool SqGetEntity_1410586E0(AgNm1ServerNoSSA::SqVM* vm, u8** outEnt);
extern "C" void SqPushStringAlt_141061A50(AgNm1ServerNoSSA::SqVM* vm, const char* s, s32 len);
extern "C" void SqRaiseError_141055B50(u8* ctx, AgNm1ServerNoSSA::SqVM* vm);

// @decomp va=0x140e7be10 symbol=Sq_GetOffsetMode_140E7BE10 status=cleaned name=sub_140e7be10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_GetOffsetMode_140E7BE10(AgNm1ServerNoSSA::SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    const char* s;
    if (ent[0x65a7] != 0)
    {
        if (ent[0x65a8] != 0)
            s = "scriptOffsetClientOnly";
        else
            s = "scriptOffset";
    }
    else
    {
        s = "convar";
    }
    s32 len = -1;
    SqPushStringAlt_141061A50(vm, s, len);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        len = 1;
    else
        SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return len;
}
} // namespace ag_u0

// --- Merged from sv_world_ops_fpprecise_nossa_2.cpp ---
namespace ag_u1 {
// Wave 8 server_and_world (< 400 B) exact match: save/restore block header writer.


namespace AgS2HSaveHeaders
{
// @decomp va=0x140c11f70 symbol=CSaveRestoreBlockSet_WriteSaveHeaders_140C11F70 status=cleaned name=CSaveRestoreBlockSet::vfunc_7 subsys=server_and_world
// Iterates registered save/restore block handlers to write headers relative to the current save buffer offset.
extern "C" DECOMP_NOINLINE void CSaveRestoreBlockSet_WriteSaveHeaders_140C11F70(u8* self, u8* pSave, bool bFlag)
{
    s32 base = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(pSave)))(pSave);
    s32 count = *reinterpret_cast<s32*>(self + 0x40);
    for (s32 i = 0; i < count; ++i)
    {
        void** handlers = *reinterpret_cast<void***>(self + 0x28);
        (*reinterpret_cast<void (**)(u8*, void*, s32, u8*, bool)>(*reinterpret_cast<u8**>(self) + 0x58))(
            self, handlers[i], base, pSave, bFlag);
        count = *reinterpret_cast<s32*>(self + 0x40);
    }
    s32 total = base + *reinterpret_cast<s32*>(self + 0x4c);
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(pSave) + 8))(pSave, total);
}

} // namespace AgS2HSaveHeaders
} // namespace ag_u1

// --- Merged from sv_world_ops_fpprecise_nossa_3.cpp ---
namespace ag_u2 {
// Server script string pair helpers compiled with /d2SSAOptimizer-.


namespace AgW2BWorldNoSsa
{
struct SQString
{
    u8 pad00[0x40];
    char m_szVal[1];        // +0x40
};

struct SQObject
{
    u32 m_type;             // +0x00
    u32 m_pad04;            // +0x04
    SQString* m_pStr;       // +0x08
};

struct SQStackBase
{
    u8 pad00[0x10];
    SQObject m_args[3];     // +0x10
};

struct SQSharedState
{
    u8 pad00[0x4428];
    void* m_pErrCtx;        // +0x4428
    u64 m_pad4430;          // +0x4430
    s32 m_nError;           // +0x4438
};

struct SQVM
{
    u8 pad00[0x58];
    SQStackBase* m_pStack;  // +0x58
    SQSharedState* m_pSS;   // +0x60
};

struct CBaseEntity
{
    u8 pad00[0x08];
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x588];
    u32 m_nTeam594;         // +0x594
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity; // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct PingTraceFilter
{
    void** vftable;         // +0x00
    u8 pad08[0x08];
    void* m_p10;            // +0x10
    void* m_p18;            // +0x18
    u32 m_n20;              // +0x20
    u32 m_pad24;            // +0x24
    u32 m_n28;              // +0x28
};

struct StrOut
{
    const char* m_psz;
};

extern "C"
{
    extern CEntInfo48 g_EntList_14241F1A8[];

    StrOut* StrOpA_140C478A0(StrOut* out, const char* a, const char* b);
    StrOut* StrOpB_140C47740(StrOut* out, const char* a, const char* b);
    void SqPushString_141061B50(SQVM* vm, const char* str, s32 len);
    void SqThrowError_141055B50(void* ctx, SQVM* vm);
    bool TraceFilterUseCheck_140C412D0(CBaseEntity* ent, void* p10, void* p18, u32 mask, u32 n20);
    bool TeamCompare_140BB6A40(u32 team, u32 other);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        u32 idx = static_cast<u16>(h);
        CEntInfo48* tbl = g_EntList_14241F1A8;
        if (tbl[idx].m_SerialNumber == static_cast<s32>(h >> 16))
            return tbl[idx].m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140c83230 symbol=ScriptStrPairA_140C83230 status=cleaned name=sub_140c83230 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ScriptStrPairA_140C83230(SQVM* vm)
{
    StrOut out;
    SQObject* args = vm->m_pStack->m_args;
    SqPushString_141061B50(vm, StrOpA_140C478A0(&out, args[0].m_pStr->m_szVal, args[1].m_pStr->m_szVal)->m_psz, -1);
    if (vm->m_pSS->m_nError == 0)
        return 1;
    SqThrowError_141055B50(vm->m_pSS->m_pErrCtx, vm);
    return -1;
}

// @decomp va=0x140c832a0 symbol=ScriptStrPairB_140C832A0 status=cleaned name=sub_140c832a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ScriptStrPairB_140C832A0(SQVM* vm)
{
    StrOut out;
    SQObject* args = vm->m_pStack->m_args;
    SqPushString_141061B50(vm, StrOpB_140C47740(&out, args[0].m_pStr->m_szVal, args[1].m_pStr->m_szVal)->m_psz, -1);
    if (vm->m_pSS->m_nError == 0)
        return 1;
    SqThrowError_141055B50(vm->m_pSS->m_pErrCtx, vm);
    return -1;
}

// @decomp va=0x140c49110 size=129 symbol=CPingTraceFilter_vfunc_1_140C49110 status=cleaned name=CPingTraceFilter::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPingTraceFilter_vfunc_1_140C49110(PingTraceFilter* self, CBaseEntity* ent, u32 mask)
{
    if (!TraceFilterUseCheck_140C412D0(ent, self->m_p10, self->m_p18, mask, self->m_n20))
        return false;
    CBaseEntity* resolved = ResolveHandle(ent->m_hEnt);
    return !TeamCompare_140BB6A40(resolved->m_nTeam594, self->m_n28);
}

} // namespace AgW2BWorldNoSsa
} // namespace ag_u2

// --- Merged from sv_world_ops_fpprecise_nossa_4.cpp ---
namespace ag_u3 {
// Server entity position updates, spotlight think, vehicle launch, and prop damage.


namespace AgW6AWorldNoSSA
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct DamageInfo16
{
    float scale;        // +0x00
    float x;            // +0x04
    float y;            // +0x08
    float z;            // +0x0c
};

extern "C"
{
    extern CEntInfo48 g_EntList_14241F1A8[];

    void SpotlightUpdate_140DEBD10(u8* self);
    void Warning_1408DDB70(const char* fmt, ...);
    void VehicleLaunch_140C44810(u8* self);
    void NotifyVecChanged_140B5DFD0(u8* self, s32 mode);
    void ApplyVec_140D02180(u8* self, const Vector* v);
    void VecClampA_140D043B0(u8* self, Vector* v);
    void VecClampB_140D04470(Vector* v);
    void SetVecB_140D02300(u8* self, const Vector* v);
    s32 PhysicsPropDamageBase_140DF23A0(u8* self, DamageInfo16* info);
    void PhysicsPropBreak_140DFF080(u8* self);
}

static __forceinline u8* ResolveHandle(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        const CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (info->m_SerialNumber == static_cast<s32>(handle >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140dec070 symbol=CPointSpotlight_Think_140DEC070 status=cleaned name=CPointSpotlight::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPointSpotlight_Think_140DEC070(u8* self)
{
    if (ResolveHandle(*reinterpret_cast<u32*>(self + 0x310)))
    {
        self[0xb11] = 0;
        return;
    }
    if (self[0xb11])
    {
        if (self[0xb10])
            SpotlightUpdate_140DEBD10(self);
        *reinterpret_cast<u64*>(self + 0x38) = 0;
    }
}

// @decomp va=0x140e3ea70 symbol=Vehicle_ForceLaunch_140E3EA70 status=cleaned name=sub_140e3ea70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Vehicle_ForceLaunch_140E3EA70(u8* self)
{
    if (!ResolveHandle(*reinterpret_cast<u32*>(self + 0x11f0)))
    {
        Warning_1408DDB70("Cannot force launch a vehicle with no driver!");
        return;
    }
    if (*reinterpret_cast<float*>(self + 0x1218) == 0.0f)
    {
        VehicleLaunch_140C44810(self);
        return;
    }
    Warning_1408DDB70("Cannot force launch a vehicle that is already launched!");
}

// @decomp va=0x140d02110 symbol=Entity_SetPosIfChanged_140D02110 status=cleaned name=sub_140d02110 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetPosIfChanged_140D02110(u8* self, const Vector* pos)
{
    Vector copy = *pos;
    if (copy.x != *reinterpret_cast<float*>(self + 0x554) ||
        copy.y != *reinterpret_cast<float*>(self + 0x558) ||
        copy.z != *reinterpret_cast<float*>(self + 0x55c))
    {
        NotifyVecChanged_140B5DFD0(self, 1);
        ApplyVec_140D02180(self, pos);
    }
}

// @decomp va=0x140d0a0d0 symbol=Entity_ClampAndUpdateVecs_140D0A0D0 status=cleaned name=sub_140d0a0d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ClampAndUpdateVecs_140D0A0D0(u8* self)
{
    Vector a = *reinterpret_cast<Vector*>(self + 0x554);
    Vector b = *reinterpret_cast<Vector*>(self + 0x560);
    VecClampA_140D043B0(self, &a);
    VecClampB_140D04470(&b);
    if (a.x == *reinterpret_cast<float*>(self + 0x554) &&
        a.y == *reinterpret_cast<float*>(self + 0x558) &&
        a.z == *reinterpret_cast<float*>(self + 0x55c))
    {
    }
    else
    {
        NotifyVecChanged_140B5DFD0(self, 1);
        ApplyVec_140D02180(self, &a);
    }
    SetVecB_140D02300(self, &b);
}

// @decomp va=0x140e00260 symbol=CPhysicsProp_OnTakeDamage_140E00260 status=cleaned name=CPhysicsProp::vfunc_63 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPhysicsProp_OnTakeDamage_140E00260(u8* self, DamageInfo16* info)
{
    s32 ret = PhysicsPropDamageBase_140DF23A0(self, info);
    float s = info->scale;
    float fx = s * info->x;
    float fy = s * info->y;
    float fz = s * info->z;
    float thresh = *reinterpret_cast<float*>(self + 0x140c);
    if (thresh != 0.0f && (fy * fy + fx * fx + fz * fz) >= thresh * thresh)
    {
        PhysicsPropBreak_140DFF080(self);
        *reinterpret_cast<float*>(self + 0x140c) = 0.0f;
    }
    s32 minHealth = *reinterpret_cast<s32*>(self + 0x1408);
    if (minHealth > 0 && *reinterpret_cast<s32*>(self + 0x48c) < minHealth)
    {
        *reinterpret_cast<s32*>(self + 0x1408) = 0;
        if (*reinterpret_cast<u8**>(self + 0x3b8))
        {
            PhysicsPropBreak_140DFF080(self);
            (*reinterpret_cast<void (**)(u8*, DamageInfo16*)>(*reinterpret_cast<u8**>(self) + 0x588))(self, info);
        }
    }
    return ret;
}

} // namespace AgW6AWorldNoSSA
} // namespace ag_u3
