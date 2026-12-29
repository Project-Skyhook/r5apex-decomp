// Animation subsystem (studiorender) - small function exact-match units (< 400 B).
#include "tier0/platform.h"
#include <intrin.h>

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
// Releases the thread-local collision recursion count and critical section.
// =============================================================================
extern "C" void Coll_Fn_1407EE4E0(s32 a, s32 b);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);
extern "C" u8 g_collTlsCount_142302A28[];
extern "C" u8 g_collLock_142302A20;

static FORCEINLINE u32 GetAnimTlsSlot_7ee150()
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 off = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x08));
    return *reinterpret_cast<u32*>(slots[0] + off);
}

// @decomp va=0x1407ee150 symbol=Anim_UnlockCollision_1407EE150 status=cleaned name=Anim_UnlockCollision_1407EE150 subsys=animation
extern "C" DECOMP_NOINLINE void Anim_UnlockCollision_1407EE150()
{
    Coll_Fn_1407EE4E0(0, 0x1ff);
    u32 slot = GetAnimTlsSlot_7ee150();
    g_collTlsCount_142302A28[slot] -= 2;
    if (g_collTlsCount_142302A28[slot] == 0)
    {
        LeaveCriticalSection(&g_collLock_142302A20);
    }
}
