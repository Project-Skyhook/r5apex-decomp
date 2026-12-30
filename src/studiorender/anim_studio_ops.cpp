// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

// --- Merged from anim_studio_ops.cpp ---
namespace ag_u0 {
// Animation subsystem (studiorender) - small function exact-match units (< 400 B).

struct EntSlot_S3E
{
    void* ent;
    u32 serial;
    u8 pad0c[0x14];
};
static_assert(sizeof(EntSlot_S3E) == 0x20, "EntSlot_S3E");

extern "C" EntSlot_S3E g_entList_141F33F58[];

struct CHandle_S3E
{
    u32 v;

    FORCEINLINE void* Get() const
    {
        if (v == 0xffffffffu)
            return nullptr;
        const EntSlot_S3E* s = &g_entList_141F33F58[static_cast<u16>(v)];
        return (s->serial == (v >> 16)) ? s->ent : nullptr;
    }
};

// =============================================================================
// 0x1407c0af0: AnimTrack_InitSlot_1407C0AF0 (238 B)
// Initializes an animation track slot and marks owning entity state dirty.
// =============================================================================
struct TrackOwner_7c0af0
{
    u8 pad00[0xa8];
    s16 modelIndex;     // +0xa8
    u8 padAa[0xe3e];
    u8 flagEe8;         // +0xee8
    u8 padEe9[0x53b];
    u8 dirty[2];        // +0x1424
    u8 pad1426[0x76];
    s32 modelIdx[9];    // +0x149c
    s32 state14c0[9];   // +0x14c0
    u8 pad14e4[0x24];
    s32 state1508[9];   // +0x1508
    u8 pad152c[0x6c];
    s32 state1598[9];   // +0x1598
};

struct TrackSlot_7c0af0
{
    void* vtbl;
    TrackOwner_7c0af0* owner; // +0x08
    s32 index;                // +0x10
    u32 pad14;
};

struct TrackEnt_7c0af0
{
    u8 pad00[0x1308];
    TrackSlot_7c0af0 slots[1];
};

extern "C" void AnimEnt_MarkDirty_1407D7E40(TrackOwner_7c0af0* owner, s32 bits);
extern "C" void AnimTrack_Set_1407BFCF0(TrackSlot_7c0af0* slot, f32 val);

// @decomp va=0x1407c0af0 symbol=AnimTrack_InitSlot_1407C0AF0 status=cleaned name=AnimTrack_InitSlot_1407C0AF0 subsys=animation
extern "C" DECOMP_NOINLINE void AnimTrack_InitSlot_1407C0AF0(TrackEnt_7c0af0* self, s32 idx, TrackOwner_7c0af0* owner)
{
    TrackSlot_7c0af0* slot = &self->slots[idx];
    slot->index = idx;
    slot->owner = owner;
    s32 mi = owner->modelIndex;
    if (owner->modelIdx[idx] != mi || owner->state14c0[idx] != 0)
    {
        owner->modelIdx[idx] = mi;
        slot->owner->state14c0[slot->index] = 0;
        if (!slot->owner->flagEe8)
            AnimEnt_MarkDirty_1407D7E40(slot->owner, 0x28);
    }
    slot->owner->state1598[slot->index] = 0;
    if (!slot->owner->flagEe8)
        AnimEnt_MarkDirty_1407D7E40(slot->owner, 8);
    slot->owner->dirty[slot->index] = 0;
    AnimTrack_Set_1407BFCF0(slot, 0.0f);
    if (slot->owner->state1508[slot->index] != 9)
    {
        slot->owner->state1508[slot->index] = 9;
        AnimEnt_MarkDirty_1407D7E40(slot->owner, 0x10);
    }
}

// =============================================================================
// 0x1407e81d0: C_BaseViewModel::vfunc_28 (200 B)
// Transforms attachment matrix translation through the owning entity when active.
// =============================================================================
struct EntVtbl_7e82c0
{
    void* pad0[170];
    void* (*GetOwner)(void*);
};

struct ViewModel_7e82c0
{
    u8 pad00[0x1088];
    u8 data1088[0x5e8];
    u8 active1670;     // +0x1670
    u8 pad1671[0x57];
    u32 ownerHandle;   // +0x16c8
};

extern "C" bool Ent_CheckBone_1405EEBC0(void* baseMinus10, void* d, s32 a3, void* a4, void* a5);
extern "C" bool Ent_CheckMat_1405EECD0(void* self, void* a2, f32* mat);
extern "C" void Vec_Transform_140626C10(void* owner, void* vec, s32 flag);

static FORCEINLINE void* GetEntFromHandle_7e82c0(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot_S3E& s = g_entList_141F33F58[static_cast<u16>(h)];
    if (s.serial != (h >> 16))
        return nullptr;
    return s.ent;
}

// @decomp va=0x1407e81d0 symbol=CBaseViewModel_vfunc_28 status=cleaned name=C_BaseViewModel::vfunc_28 subsys=animation
extern "C" DECOMP_NOINLINE bool CBaseViewModel_vfunc_28(ViewModel_7e82c0* self, void* a2, f32* mat)
{
    if (!Ent_CheckMat_1405EECD0(self, a2, mat))
        return false;
    if (self->active1670)
    {
        void* ent = GetEntFromHandle_7e82c0(self->ownerHandle);
        void* owner = ent ? (*reinterpret_cast<EntVtbl_7e82c0**>(ent))->GetOwner(ent) : nullptr;
        f32 pos[3] = { mat[3], mat[7], mat[11] };
        Vec_Transform_140626C10(owner, pos, 0);
        mat[3] = pos[0];
        mat[7] = pos[1];
        mat[11] = pos[2];
    }
    return true;
}

// =============================================================================
// 0x1407d1d60: Char_GetActiveWeaponAmmo_1407D1D60 (189 B)
// Returns loaded primary ammo for the active weapon slot of a local player.
// =============================================================================
struct WeaponSlots_7d1d60
{
    u8 pad00[0x44];
    u32 activeWeapons[3]; // +0x44
};

struct WeaponEnt_7d1d60
{
    u8 pad00[0x1334];
    s32 ammoLoaded; // +0x1334
};

struct CharacterEnt_7d1d60
{
    struct Vtbl
    {
        void* pad0[151];
        bool (*IsPlayer)(CharacterEnt_7d1d60*);              // +0x4b8
        void* pad1[113];
        WeaponSlots_7d1d60* (*GetInv)(CharacterEnt_7d1d60*); // +0x848
    }* vtbl;
    u8 pad08[0x3a8a];
    u8 isLocal; // +0x3a92
};

extern "C" void Warning_1408DDB70(const char* fmt, ...);

// @decomp va=0x1407d1d60 symbol=Char_GetActiveWeaponAmmo_1407D1D60 status=cleaned name=Char_GetActiveWeaponAmmo_1407D1D60 subsys=animation
extern "C" DECOMP_NOINLINE s32 Char_GetActiveWeaponAmmo_1407D1D60(CharacterEnt_7d1d60* self, u32 slot)
{
    if (slot >= 3)
    {
        Warning_1408DDB70("GetActiveWeaponPrimaryAmmoLoaded: invalid active slot specified %d.", slot);
        return 0;
    }
    u32 h = self->vtbl->GetInv(self)->activeWeapons[slot];
    if (h != 0xffffffffu)
    {
        EntSlot_S3E& s = g_entList_141F33F58[static_cast<u16>(h)];
        if (s.serial == (h >> 16) && s.ent)
        {
            WeaponEnt_7d1d60* wep = static_cast<WeaponEnt_7d1d60*>(s.ent);
            if (self->vtbl->IsPlayer(self) && self->isLocal)
                return wep->ammoLoaded;
            Warning_1408DDB70("Cannot be called on non-local players");
            return 0;
        }
    }
    Warning_1408DDB70("GetActiveWeaponPrimaryAmmoLoaded: Character doesn't have an active weapon");
    return 0;
}

// =============================================================================
// 0x1407dcd50: Anim_GetPoseInt_1407DCD50 (162 B)
// Looks up a named pose/netvar integer on the owning entity or global store.
// =============================================================================
struct PoseEnt_S3E
{
    u8 pad00[0x734];
    CHandle_S3E owner;
};

extern "C" s32 Anim_LookupPoseParam_1407DCAA0(PoseEnt_S3E* self, const char* name);
extern "C" void Pose_GetIntOnEnt_140889920(void* owner, const char* name, s32 idx, s32* out);
extern "C" void Pose_GetIntGlobal_140889AF0(const char* name, s32 idx, s32* out);

// @decomp va=0x1407dcd50 symbol=Anim_GetPoseInt_1407DCD50 status=cleaned name=Anim_GetPoseInt_1407DCD50 subsys=animation
extern "C" DECOMP_NOINLINE s32 Anim_GetPoseInt_1407DCD50(PoseEnt_S3E* self, const char* name)
{
    s32 idx = Anim_LookupPoseParam_1407DCAA0(self, name);
    if (idx < 0)
        return 0;
    s32 val = 0;
    if (self->owner.Get())
        Pose_GetIntOnEnt_140889920(self->owner.Get(), name, idx, &val);
    else
        Pose_GetIntGlobal_140889AF0(name, idx, &val);
    return val;
}

// =============================================================================
// 0x1407dce00: Anim_GetPoseFloat_1407DCE00 (157 B)
// Looks up a named pose/netvar float on the owning entity or global store.
// =============================================================================
extern "C" void Pose_GetFloatOnEnt_1408899D0(void* owner, const char* name, s32 idx, f32* out);
extern "C" void Pose_GetFloatGlobal_140889BA0(const char* name, s32 idx, f32* out);

// @decomp va=0x1407dce00 symbol=Anim_GetPoseFloat_1407DCE00 status=cleaned name=Anim_GetPoseFloat_1407DCE00 subsys=animation
extern "C" DECOMP_NOINLINE f32 Anim_GetPoseFloat_1407DCE00(PoseEnt_S3E* self, const char* name)
{
    s32 idx = Anim_LookupPoseParam_1407DCAA0(self, name);
    if (idx < 0)
        return 0.0f;
    f32 val = 0.0f;
    if (self->owner.Get())
        Pose_GetFloatOnEnt_1408899D0(self->owner.Get(), name, idx, &val);
    else
        Pose_GetFloatGlobal_140889BA0(name, idx, &val);
    return val;
}

// =============================================================================
// 0x1407e82c0: C_BaseViewModel::vfunc_27 (150 B)
// Transforms attachment origin through the owning entity when active.
// =============================================================================
// @decomp va=0x1407e82c0 symbol=CBaseViewModel_vfunc_27 status=cleaned name=C_BaseViewModel::vfunc_27 subsys=animation
extern "C" DECOMP_NOINLINE bool CBaseViewModel_vfunc_27(ViewModel_7e82c0* self, s32 a2, void* a3, void* a4)
{
    if (!Ent_CheckBone_1405EEBC0(reinterpret_cast<u8*>(self) - 0x10, self->data1088, a2, a3, a4))
        return false;
    if (self->active1670)
    {
        void* ent = GetEntFromHandle_7e82c0(self->ownerHandle);
        Vec_Transform_140626C10(ent ? (*reinterpret_cast<EntVtbl_7e82c0**>(ent))->GetOwner(ent) : nullptr, a3, 0);
    }
    return true;
}

// =============================================================================
// 0x1407fd9d0: C_TEScriptParticleSystemOnEntity::vfunc_9 (141 B)
// Dispatches a scripted particle effect bound to an entity handle.
// =============================================================================
struct ParticleTE_7fd9d0
{
    u8 pad00[0x18];
    s32 effectIndex;
    CHandle_S3E entHandle;
    s32 attachType;
    s32 attachIdx;
    s32 field28;
    s32 field2c;
};

extern "C" const f32 g_vecOrigin_167215060[3];
extern "C" void Particle_Dispatch_1407F9D20(
    void* ent, s32 effectIdx, s32 attachType, s32 attachIdx,
    const f32* pos, void* mat, s32 f28, s32 f2c, bool flag);

// @decomp va=0x1407fd9d0 symbol=TEParticleOnEnt_Dispatch_1407FD9D0 status=cleaned name=C_TEScriptParticleSystemOnEntity::vfunc_9 subsys=animation
extern "C" DECOMP_NOINLINE void TEParticleOnEnt_Dispatch_1407FD9D0(ParticleTE_7fd9d0* self)
{
    if (self->entHandle.Get())
    {
        f32 pos[3] = { g_vecOrigin_167215060[0], g_vecOrigin_167215060[1], g_vecOrigin_167215060[2] };
        Particle_Dispatch_1407F9D20(
            self->entHandle.Get(), self->effectIndex, self->attachType, self->attachIdx,
            pos, nullptr, self->field28, self->field2c, true);
    }
}

// =============================================================================
// 0x1407ee150: Anim_UnlockCollision_1407EE150 (72 B)
// Releases the thread-local collision recursion count and shared lock.
// =============================================================================
extern "C" void Coll_Fn_1407EE4E0(s32 a, s32 b);
extern "C" u8 g_collTlsCount_142302A28[];
extern "C" SRWLOCK g_collLock_142302A20;

static FORCEINLINE u32 GetCollisionThreadIndex()
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 off = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x08));
    return *reinterpret_cast<u32*>(slots[0] + off);
}

// @decomp va=0x1407ee150 symbol=Anim_UnlockCollision_1407EE150 status=cleaned name=Anim_UnlockCollision_1407EE150 subsys=animation
extern "C" DECOMP_NOINLINE void Anim_UnlockCollision_1407EE150()
{
    Coll_Fn_1407EE4E0(0, 0x1ff);
    u32 slot = GetCollisionThreadIndex();
    g_collTlsCount_142302A28[slot] -= 2;
    if (g_collTlsCount_142302A28[slot] == 0)
    {
        ReleaseSRWLockShared(&g_collLock_142302A20);
    }
}

extern "C" u8 g_spatialDepths_142364ae8[];
extern "C" SRWLOCK g_spatialLock_142364ae0;

// @decomp va=0x1407eeda0 symbol=Anim_ReleaseCollisionRead_1407EEDA0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_ReleaseCollisionRead_1407EEDA0()
{
    if ((g_collTlsCount_142302A28[GetCollisionThreadIndex()] -= 2) == 0)
        ReleaseSRWLockShared(&g_collLock_142302A20);
}

// @decomp va=0x140b71e50 symbol=Spatial_ReleaseRead_140B71E50 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void Spatial_ReleaseRead_140B71E50()
{
    if ((g_spatialDepths_142364ae8[GetCollisionThreadIndex()] -= 2) == 0)
        ReleaseSRWLockShared(&g_spatialLock_142364ae0);
}
} // namespace ag_u0

// --- Merged from anim_studio_ops_2.cpp ---
namespace ag_u1 {
// Source Engine: Animation/entity data table cell accessor and 64-bit mask array helper.

struct DataTableCol_AN
{
    u8 pad_00[0x08];
    s32 m_nType;            // +0x08
    s32 m_nOffset;          // +0x0c
};
static_assert(sizeof(DataTableCol_AN) == 0x10, "DataTableCol_AN size");

struct DataTable_AN
{
    u32 m_nNumCols;         // +0x00
    u32 m_nNumRows;         // +0x04
    DataTableCol_AN* m_pCols; // +0x08
    u8* m_pData;            // +0x10
    u8 pad_18[0x08];
    s32 m_nRowStride;       // +0x20
};

struct SQObjectRefObj_AN
{
    void* vtbl;
    u32 m_nRefCount;
};

struct SQObjectRefVTable_AN
{
    void* pad_00;
    void (*Release)(SQObjectRefObj_AN*);
};

struct SQObject_AN
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        s32 m_Integer;
        f32 m_Float;
        SQObjectRefObj_AN* m_pRef;
        u64 m_Raw;
    };
};
static_assert(sizeof(SQObject_AN) == 0x10, "SQObject_AN size");

struct HSQUIRRELVM_DT_AN
{
    u8 pad_00[0x58];
    SQObject_AN* m_pStackBase;
};

struct HSQUIRRELVM_Arr_AN
{
    u8 pad_00[0x78];
    u32 m_nTop;             // +0x78
    u8 pad_7c[0x88 - 0x7c];
    SQObject_AN* m_pStack;  // +0x88
};

struct MaskSource_AN
{
    u8 pad_00[0x9e8];
    u64 m_Mask;             // +0x9e8
};

extern "C" const char* g_DataTableTypeNames_14131B080[];
extern "C" DataTable_AN* DataTable_FromStack_1407F1B40(HSQUIRRELVM_DT_AN* vm);
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void SQ_NewArray_141062040(HSQUIRRELVM_Arr_AN* vm, s32 initialCap);
extern "C" void SQ_ArrayAppend_1410621F0(HSQUIRRELVM_Arr_AN* vm, s32 idx);

static FORCEINLINE u32 GetSQInt_AN(const SQObject_AN& obj)
{
    return static_cast<u32>((obj.m_Type == 0x05000002u) ? obj.m_Integer : static_cast<s32>(obj.m_Float));
}

// Validates row, column, and column type before returning a pointer into the data table row buffer.
// @decomp va=0x1407f1dd0 symbol=DataTable_GetCellPtr_1407F1DD0 status=cleaned name=sub_1407f1dd0 subsys=animation
extern "C" DECOMP_NOINLINE u8* DataTable_GetCellPtr_1407F1DD0(HSQUIRRELVM_DT_AN* vm, s32 expectedType, s32 altType)
{
    DataTable_AN* dt = DataTable_FromStack_1407F1B40(vm);
    if (!dt)
        return nullptr;
    u32 row = GetSQInt_AN(vm->m_pStackBase[2]);
    u32 col = GetSQInt_AN(vm->m_pStackBase[3]);
    if (row >= dt->m_nNumRows)
    {
        Warning_1408DDB70("Row index %d is past the end of the data table (%d rows)", row, dt->m_nNumRows);
        return nullptr;
    }
    if (col >= dt->m_nNumCols)
    {
        Warning_1408DDB70("Column index %d is past the end of the data table (%d columns)", col, dt->m_nNumCols);
        return nullptr;
    }
    DataTableCol_AN& colDef = dt->m_pCols[col];
    if (colDef.m_nType != expectedType && colDef.m_nType != altType)
    {
        Warning_1408DDB70("Column index %d is type \"%s\"; can't return requested type \"%s\"",
            col, g_DataTableTypeNames_14131B080[colDef.m_nType], g_DataTableTypeNames_14131B080[expectedType]);
        return nullptr;
    }
    return dt->m_pData + static_cast<u32>(dt->m_nRowStride * row) + colDef.m_nOffset;
}

// Pushes the indices of all set bits in a 64-bit entity mask into a new Squirrel array.
// @decomp va=0x1407dc770 symbol=MaskSource_PushBitsArray_1407DC770 status=cleaned name=sub_1407dc770 subsys=animation
extern "C" DECOMP_NOINLINE s32 MaskSource_PushBitsArray_1407DC770(MaskSource_AN* self, HSQUIRRELVM_Arr_AN* vm)
{
    SQ_NewArray_141062040(vm, 0);
    for (u32 i = 0; i < 64; ++i)
    {
        if ((self->m_Mask & (1ull << i)) != 0)
        {
            SQObject_AN obj;
            obj.m_Type = 0x05000002u;
            obj.m_Pad = 0;
            obj.m_Raw = 0;
            obj.m_Integer = static_cast<s32>(i);

            u32 top = vm->m_nTop;
            vm->m_nTop = top + 1;
            SQObject_AN* dst = &vm->m_pStack[top];
            if (dst->m_Type & 0x08000000u)
            {
                SQObjectRefObj_AN* oldRef = dst->m_pRef;
                *dst = obj;
                if (--oldRef->m_nRefCount == 0)
                    reinterpret_cast<SQObjectRefVTable_AN*>(oldRef->vtbl)->Release(oldRef);
            }
            else
            {
                *dst = obj;
            }
            SQ_ArrayAppend_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace ag_u1

// --- Merged from anim_studio_ops_3.cpp ---
namespace ag_u2 {
// Source Engine: Particle effect handle command queue dispatch helpers.

struct EffectVec3
{
    f32 x, y, z;
};

struct EffectEntity
{
    u8 pad00[8];
    s32 entIndex; // +0x08
};

struct EffectInstance
{
    u8 pad00[0x7a0];
};

struct EffectSlot
{
    s32 handle;          // +0x00
    u8 pad04[4];
    u8 flag8;            // +0x08
    u8 flag9;            // +0x09
    u8 pad0A[0x16];
    EffectInstance* inst;// +0x20
};

struct EffectCmd
{
    s32 handle;          // +0x00
    s32 type;            // +0x04
    s32 entIndex;        // +0x08
    u32 pad0C;
    union {
        s32 i10;
        f32 f10;
        struct {
            u8 b10;
            u8 b11;
        };
    };                   // +0x10
    union {
        u8 b14;
        f32 f14;
    };                   // +0x14
    union {
        s32 i18;
        f32 f18;
    };                   // +0x18
    f32 f1c;             // +0x1c
    s32 attachType;      // +0x20
    s32 attachment;      // +0x24
    u8 pad28[0x18];
};
static_assert(sizeof(EffectCmd) == 0x40, "EffectCmd size");

struct EffectConVar
{
    u8 pad00[0x6c];
    s32 intVal; // +0x6c
};

extern CRITICAL_SECTION g_EffectLock;     // 0x16432bfc8
extern EffectSlot g_EffectSlots[0x4b0];   // 0x1647ccfd0
extern s32 g_EffectCmdCount;              // 0x1647c4f30
extern EffectCmd g_EffectCmdQueue[0x200]; // 0x1647c4f38
extern u8 g_EffectDeferred;               // 0x16432aac4
extern EffectConVar* g_EffectConVar;      // 0x1422e44c8

extern "C" {
    void Effect_FlushCmdQueue();                                                    // 0x1407fb960
    void Effect_Warn(const char* fmt, ...);                                         // 0x1408ddb70
    void Effect_ApplyCmd2(s32 handle, u8 a, u8 b);                                  // 0x1407fa2b0
    void Effect_ApplyCmd6_Immediate(s32 handle);                                    // 0x1407fadd0
    void Effect_SetFloatParam(EffectInstance* inst, f32 val);                       // 0x140b158f0
    void Effect_SetFadeParam(EffectInstance* inst, f32 val, u8 flag);               // 0x140b1c6f0
    void Effect_SetControlPoint(EffectInstance* inst, s32 idx, const EffectVec3* p);// 0x1405a8b20
    void Effect_ApplyCmd8(s32 handle, s32 idx, const EffectVec3* pos);              // 0x1407fb280
    void Effect_ApplyCmd9(s32 handle, s32 idx, const EffectEntity* ent);            // 0x1407fb410
}

// @decomp va=0x1407fae30 symbol=Effect_QueueStop status=cleaned name=sub_1407fae30 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueStop(s32 handle)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.handle = handle;
                cmd.type = 6;
                cmd.b10 = 1;
            }
            else
            {
                Effect_ApplyCmd6_Immediate(handle);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fabd0 symbol=Effect_QueueSetFloat5 status=cleaned name=sub_1407fabd0 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetFloat5(s32 handle, f32 val)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.f10 = val;
                cmd.handle = handle;
                cmd.type = 5;
            }
            else if (g_EffectSlots[idx].handle == handle)
            {
                EffectInstance* inst = g_EffectSlots[idx].inst;
                if (inst)
                    Effect_SetFloatParam(inst, val);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fa3a0 symbol=Effect_QueueCmd2 status=cleaned name=sub_1407fa3a0 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueCmd2(s32 handle, u8 a, u8 b)
{
    if (handle == -1)
        return;
    EnterCriticalSection(&g_EffectLock);
    u32 idx = handle & 0xffffu;
    if (idx < 0x4b0)
    {
        EffectSlot* slot = &g_EffectSlots[idx];
        if (slot->handle == handle && (slot->inst || slot->flag8))
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.handle = handle;
                cmd.type = 2;
                cmd.b10 = a;
                cmd.b11 = b;
            }
            else
            {
                Effect_ApplyCmd2(handle, a, b);
                EffectSlot* s = (slot->handle == handle) ? slot : 0;
                if (s->flag8)
                {
                    s->flag8 = 0;
                    s->flag9 = 1;
                }
            }
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407facc0 symbol=Effect_QueueSetFade6 status=cleaned name=sub_1407facc0 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetFade6(s32 handle, f32 val, u8 flag)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.f14 = val;
                cmd.handle = handle;
                cmd.type = 6;
                cmd.b10 = 0;
                cmd.b11 = flag;
            }
            else if (g_EffectSlots[idx].handle == handle)
            {
                EffectInstance* inst = g_EffectSlots[idx].inst;
                if (inst)
                    Effect_SetFadeParam(inst, val, flag);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407faf20 symbol=Effect_QueueSetCP7 status=cleaned name=sub_1407faf20 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetCP7(s32 handle, s32 cpIdx, const EffectVec3* pos)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if ((u32)cpIdx <= 0x3f)
            {
                if (g_EffectCmdCount >= 0x200)
                    Effect_FlushCmdQueue();
                if (g_EffectDeferred && g_EffectConVar->intVal)
                {
                    EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                    cmd.handle = handle;
                    cmd.type = 7;
                    cmd.i10 = cpIdx;
                    cmd.f14 = pos->x;
                    cmd.f18 = pos->y;
                    cmd.f1c = pos->z;
                }
                else if (g_EffectSlots[idx].handle == handle)
                {
                    EffectInstance* inst = g_EffectSlots[idx].inst;
                    if (inst)
                        Effect_SetControlPoint(inst, cpIdx, pos);
                }
            }
            else
            {
                Effect_Warn("Invalid control point index '%d'.", cpIdx);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fb310 symbol=Effect_QueueSetCP8 status=cleaned name=sub_1407fb310 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetCP8(s32 handle, s32 cpIdx, const EffectVec3* pos)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if ((u32)cpIdx <= 0x3f)
            {
                if (g_EffectCmdCount >= 0x200)
                    Effect_FlushCmdQueue();
                if (g_EffectDeferred && g_EffectConVar->intVal)
                {
                    EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                    cmd.handle = handle;
                    cmd.type = 8;
                    cmd.i10 = cpIdx;
                    cmd.f14 = pos->x;
                    cmd.f18 = pos->y;
                    cmd.f1c = pos->z;
                }
                else
                {
                    Effect_ApplyCmd8(handle, cpIdx, pos);
                }
            }
            else
            {
                Effect_Warn("Invalid control point index '%d'.", cpIdx);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fb480 symbol=Effect_QueueSetCPEnt9 status=cleaned name=sub_1407fb480 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetCPEnt9(s32 handle, s32 cpIdx, const EffectEntity* ent)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if ((u32)cpIdx <= 0x3f)
            {
                if (g_EffectCmdCount >= 0x200)
                    Effect_FlushCmdQueue();
                if (g_EffectDeferred && g_EffectConVar->intVal)
                {
                    EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                    cmd.handle = handle;
                    cmd.type = 9;
                    cmd.i10 = cpIdx;
                    cmd.entIndex = ent ? ent->entIndex : -1;
                }
                else
                {
                    Effect_ApplyCmd9(handle, cpIdx, ent);
                }
            }
            else
            {
                Effect_Warn("Invalid control point index '%d'.", cpIdx);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}
} // namespace ag_u2

// --- Merged from anim_studio_ops_4.cpp ---
namespace ag_u3 {
// Source Engine: Particle effect flag command queueing and animation active-state check.

struct EffectSlot_W3A
{
    s32 handle;     // +0x00
    u8 pad04[0x24];
};
static_assert(sizeof(EffectSlot_W3A) == 0x28, "EffectSlot_W3A size");

struct EffectCmd_W3A
{
    s32 handle;     // +0x00
    s32 type;       // +0x04
    u8 pad08[0x0c];
    u8 b14;         // +0x14
    u8 pad15[0x2b];
};
static_assert(sizeof(EffectCmd_W3A) == 0x40, "EffectCmd_W3A size");

struct EffectConVar_W3A
{
    u8 pad00[0x6c];
    s32 intVal;     // +0x6c
};

extern CRITICAL_SECTION g_EffectLock;         // 0x16432bfc8
extern EffectSlot_W3A g_EffectSlots[0x4b0];   // 0x1647ccfd0
extern s32 g_EffectCmdCount;                  // 0x1647c4f30
extern EffectCmd_W3A g_EffectCmdQueue[0x200]; // 0x1647c4f38
extern u8 g_EffectDeferred;                   // 0x16432aac4
extern EffectConVar_W3A* g_EffectConVar;      // 0x1422e44c8

extern "C" {
    void Effect_FlushCmdQueue();              // 0x1407fb960
    void Effect_Warn(const char* fmt, ...);   // 0x1408ddb70
    void Effect_ApplyCmd3(s32 handle, u8 flag); // 0x1407fa4b0
}

// Queues or immediately applies an effect flag toggle command (type 3).
// @decomp va=0x1407fa590 symbol=Effect_QueueSetFlag3 status=cleaned name=sub_1407fa590 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetFlag3(s32 handle, u8 flag)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        s32 idx = handle & 0xffff;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd_W3A* cmd = &g_EffectCmdQueue[g_EffectCmdCount++];
                cmd->handle = handle;
                cmd->type = 3;
                cmd->b14 = flag;
            }
            else
            {
                Effect_ApplyCmd3(handle, flag);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

struct AnimFlagObj_W3A
{
    u8 pad00[0x754];
    u8 flag754; // +0x754
    u8 pad755[3];
    u32 count;  // +0x758
};

// Returns true when no active items remain and the pending flag is cleared.
// @decomp va=0x1407dace0 symbol=Anim_IsEmpty_1407DACE0 status=cleaned name=sub_1407dace0 subsys=animation
extern "C" DECOMP_NOINLINE bool Anim_IsEmpty_1407DACE0(const AnimFlagObj_W3A* self)
{
    u8 active = (self->count > 0) ? 0 : self->flag754;
    return !active;
}
} // namespace ag_u3

// --- Merged from anim_studio_ops_5.cpp ---
namespace ag_u4 {
// Animation entity cached attachment index update.

namespace
{
struct AISettingsEntry
{
    u8  pad_00[0x178c];
    s32 lockAttachValid; // +0x178c
    s32 lockAttach;      // +0x1790
    u8  pad_1794[0x1ac8 - 0x1794];
};
static_assert(sizeof(AISettingsEntry) == 0x1ac8, "AISettingsEntry size");

struct AnimBaseEnt
{
    void** vtbl;
    u8     pad_08[0x08];
    void** modelVtbl;    // +0x10
    u8     pad_18[0x90];
    s16    modelIdx;     // +0xa8
    u8     pad_aa[0x10f8 - 0xaa];
    s32    attLock;      // +0x10f8
    s32    attChest;     // +0x10fc
    s32    cachedModel;  // +0x1100
    u8     pad_1104[0x1a34 - 0x1104];
    s32    aiClassIdx;   // +0x1a34
};

extern "C" AISettingsEntry* g_aiSettingsTable_16570C5C0;

static FORCEINLINE bool IsNPC(AnimBaseEnt* e)
{
    return reinterpret_cast<bool (*)(AnimBaseEnt*)>(e->vtbl[0x598 / 8])(e);
}

static FORCEINLINE bool IsPlayer(AnimBaseEnt* e)
{
    return reinterpret_cast<bool (*)(AnimBaseEnt*)>(e->vtbl[0x4b8 / 8])(e);
}
} // namespace

// @decomp va=0x1407c89f0 size=278 symbol=AnimEnt_UpdateAttachments_1407C89F0 status=cleaned name=sub_1407c89f0 subsys=animation
extern "C" DECOMP_NOINLINE void AnimEnt_UpdateAttachments_1407C89F0(AnimBaseEnt* self)
{
    s32 modelIdx = self->modelIdx;
    if (modelIdx == self->cachedModel)
        return;
    typedef s32  (*LookupAttFn)(void*, const char*);
    typedef bool (*BoolFn)(AnimBaseEnt*);
    s32 chest = reinterpret_cast<LookupAttFn>(self->modelVtbl[0xd0 / 8])(&self->modelVtbl, "CHESTFOCUS");
    s32 lock = reinterpret_cast<LookupAttFn>(self->modelVtbl[0xd0 / 8])(&self->modelVtbl, "SMART_AMMO_LOCK");
    if (lock <= 0)
    {
        if (IsNPC(self))
        {
            AnimBaseEnt* npc = IsNPC(self) ? self : nullptr;
            s32 idx = npc->aiClassIdx;
            if (g_aiSettingsTable_16570C5C0[idx].lockAttachValid > 0)
                lock = g_aiSettingsTable_16570C5C0[idx].lockAttach;
        }
        else if (IsPlayer(self))
        {
            lock = chest;
        }
        else if (reinterpret_cast<BoolFn>(self->vtbl[0x620 / 8])(self))
        {
            lock = reinterpret_cast<LookupAttFn>(self->modelVtbl[0xd0 / 8])(&self->modelVtbl, "LIGHT");
        }
    }
    self->attLock = lock;
    self->attChest = chest;
    self->cachedModel = modelIdx;
}
} // namespace ag_u4

// --- Merged from anim_studio_ops_6.cpp ---
namespace ag_u5 {
// Animation entity slot equipment routine.

namespace
{
struct AnimEnt
{
    void** vtbl;
    u8     pad_08[0x133c];
    s32    d1344; // +0x1344
    u8     pad_1348[0x6ad];
    u8     b19f5; // +0x19f5
    u8     pad_19f6[0xdea];
    s32    d27e0; // +0x27e0
};

struct EntHandleEntry
{
    AnimEnt* ent;
    u32      serial;
    u8       pad_0c[0x14];
};
static_assert(sizeof(EntHandleEntry) == 0x20, "EntHandleEntry size");

extern "C"
{
    extern EntHandleEntry g_EntList_141F33F58[];

    bool Weapon_IsModelEnabled_A50FE0(AnimEnt* item);
    bool ClientStart_140A43B60(AnimEnt* item, u8 flag);
    bool ClientSelect_140A440A0(AnimEnt* item, u8 flag);
    void UpdateSecondary_1407CE760(AnimEnt* self, AnimEnt* item);
    void SetSlot_1407CE9F0(AnimEnt* self, u32 slot, AnimEnt* item);
}

static FORCEINLINE AnimEnt* GetEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry& e = g_EntList_141F33F58[h & 0xFFFFu];
    return (e.serial == (h >> 16)) ? e.ent : nullptr;
}
} // namespace

// @decomp va=0x1407ce650 size=267 symbol=AnimEntity_EquipSlot_1407CE650 status=cleaned name=shared_vfunc_7ce650 subsys=animation
extern "C" DECOMP_NOINLINE bool AnimEntity_EquipSlot_1407CE650(AnimEnt* self, u32 slot, AnimEnt* item)
{
    if (!item)
        return false;

    typedef u32* (__fastcall* GetSlotsFn)(AnimEnt*);
    typedef bool (__fastcall* CanEquipFn)(AnimEnt*, AnimEnt*, bool);

    u32* slots = reinterpret_cast<GetSlotsFn>(self->vtbl[0x848 / 8])(self);
    AnimEnt* cur = GetEnt(reinterpret_cast<u32*>(reinterpret_cast<u8*>(slots) + 0x44)[slot]);
    if (cur && cur->d1344 == 11)
        return false;

    if (cur == item)
    {
        if (Weapon_IsModelEnabled_A50FE0(item))
            return false;
        return ClientStart_140A43B60(item, 0);
    }

    if (!reinterpret_cast<CanEquipFn>(self->vtbl[0x820 / 8])(self, item, false))
        return false;
    if (cur && !ClientSelect_140A440A0(cur, 0))
        return false;
    SetSlot_1407CE9F0(self, slot, item);
    if (static_cast<u32>(item->d27e0 - 1) > 4u && slot == 0)
        UpdateSecondary_1407CE760(self, item);
    return ClientStart_140A43B60(item, cur ? cur->b19f5 : 0);
}
} // namespace ag_u5

// --- Merged from anim_studio_ops_7.cpp ---
namespace ag_u6 {
// Animation helper: CBaseAnimating bodygroup model name lookup.

namespace AnimTwinsW5J
{
struct StudioModel
{
    u8  pad_00[0x40];
    s32 m_nNameIndex;
};

struct BodyPart
{
    u8  pad_00[0x0c];
    s32 m_nModelIndex;
};

struct StudioHdrData
{
    u8  pad_00[0xec];
    s32 m_nNumBodyParts;
    s32 m_nBodyPartIndex;
};

struct CStudioHdrWrap
{
    u8             pad_00[0x08];
    StudioHdrData* m_pStudioHdr;
};

struct AnimEntity
{
    u8              pad_00[0x10];
    void*           m_pRenderableVtbl;
    u8              pad_18[0x10c8];
    CStudioHdrWrap* m_pStudioHdr;
};

extern "C"
{
    void LockStudioHdr_1407CA870(AnimEntity* self);
    bool IsValidBodygroupModel_1407CA9F0(CStudioHdrWrap* hdr, s32 group, s32 modelIdx);
    void Warning_1408DDB70(const char* fmt, ...);
}

// @decomp va=0x1407cb140 size=207 symbol=Anim_GetBodygroupModelName_1407CB140 status=cleaned name=sub_1407cb140 subsys=animation
extern "C" DECOMP_NOINLINE const char* Anim_GetBodygroupModelName_1407CB140(AnimEntity* self, s32 group, s32 modelIdx)
{
    if (!self->m_pStudioHdr)
    {
        void* mdl = reinterpret_cast<void* (*)(void*)>(
            (*reinterpret_cast<void***>(&self->m_pRenderableVtbl))[0x58 / 8])(&self->m_pRenderableVtbl);
        if (mdl)
            LockStudioHdr_1407CA870(self);
    }
    CStudioHdrWrap* hdr = self->m_pStudioHdr;
    if (group < 0 || group >= hdr->m_pStudioHdr->m_nNumBodyParts)
    {
        Warning_1408DDB70("Body group index must be in [0, %i)", hdr->m_pStudioHdr->m_nNumBodyParts);
        return "";
    }
    if (!IsValidBodygroupModel_1407CA9F0(hdr, group, modelIdx))
        return "";
    StudioHdrData* data = hdr->m_pStudioHdr;
    u8* raw = reinterpret_cast<u8*>(data);
    s64 modelOff = static_cast<s64>(modelIdx) * 0x88;
    BodyPart* part = reinterpret_cast<BodyPart*>(raw + data->m_nBodyPartIndex) + group;
    StudioModel* model = reinterpret_cast<StudioModel*>(reinterpret_cast<u8*>(part) + part->m_nModelIndex + modelOff);
    return reinterpret_cast<const char*>(model) + model->m_nNameIndex;
}
} // namespace AnimTwinsW5J
} // namespace ag_u6
