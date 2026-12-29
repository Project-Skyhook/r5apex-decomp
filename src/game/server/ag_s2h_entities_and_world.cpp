// @decomp-flags /fp:precise
// Wave 8 server_and_world (< 400 B) exact matches: entity state, precache dispatch,
// script mover train node validation, and helicopter think loop.

#include "tier0/platform.h"

namespace AgS2HEntitiesAndWorld
{
struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;          // +0x10
};

struct CBaseEntity
{
    void** vftable;
    u8 pad08[0x228];
    u32 m_fFlags;           // +0x230
    u32 m_nEFlags;          // +0x234
    u8 pad238[0xd8];
    u32 m_hParent;          // +0x310
};

struct EntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad;
    u8 rest[0x20];
};

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8* g_pPlayerTable_165E4B850;
    extern u8* g_pStringTable_14D4EC4B8;
    extern u8* g_pPrecacheSys_14D4EC378;
    extern u8* g_pResourceSys_14D40B2F8;
    extern u8 g_DebugFlags_14D4ECF2C;
    extern Vector g_vecZero_167215060;
    extern Vector g_angZero_167215070;

    void Warning_1408DDB70(const char* fmt, ...);
    void ScriptMover_MoveToTrainNodeImpl_140C24510(void* self, void* node, float dist, float speed, float unused, float accel);

    void PrecacheModel_140D5AB80(const char* name);
    s32 PrecacheParticle_140CFDCC0(const char* name);
    s32 FindPrecacheSlot_140D5ABB0(const char* name);
    void PrecacheDecal_140E39050(const char* name);

    void SetAbsVel_140D01D90(CBaseEntity* ent, const Vector* vel);
    void SetAngVel_140D026B0(CBaseEntity* ent, const Vector* angVel);
    void SetNextThink_140B5CEC0(CBaseEntity* ent, float t, const char* ctx);
    void HeliAnim_140B44880(CBaseEntity* self, float flVal, bool flag);
    s32 HeliCheckTarget_140CDB7F0(CBaseEntity* self, CBaseEntity* target);
    void HeliSetEnemy_140EA3E40(CBaseEntity* self, CBaseEntity* enemy, bool flag);
}

static inline CBaseEntity* ResolveEHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
    if (info->m_SerialNumber != (h >> 16))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x140c0c3d0 symbol=CPrecacheHandler_Precache_140C0C3D0 status=cleaned name=CPrecacheHandler::vfunc_0 subsys=server_and_world
// Dispatches resource precaching by type and optionally writes the resolved table handle.
extern "C" DECOMP_NOINLINE void CPrecacheHandler_Precache_140C0C3D0(
    void* self, s32 type, const char* name, bool bPrecache, s64* outHandle)
{
    if (outHandle)
        *outHandle = 0;
    if (!bPrecache)
        return;
    switch (type)
    {
    case 0:
        PrecacheModel_140D5AB80(name);
        if (outHandle)
        {
            s32 idx = 0;
            if (name)
            {
                s32 r = (*reinterpret_cast<s32 (**)(u8*, const char*)>(
                    *reinterpret_cast<u8**>(g_pStringTable_14D4EC4B8) + 0x48))(
                    g_pStringTable_14D4EC4B8, name);
                if (r != 0xffff)
                    idx = r;
            }
            *outHandle = idx;
        }
        break;
    case 1:
        if (outHandle)
            *outHandle = 0;
        break;
    case 2:
    {
        s32 r = PrecacheParticle_140CFDCC0(name);
        if (outHandle)
            *outHandle = r;
        break;
    }
    case 3:
        (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, s64)>(
            *reinterpret_cast<u8**>(g_pPrecacheSys_14D4EC378) + 0x40))(
            g_pPrecacheSys_14D4EC378, true, name, -1, 0);
        if (outHandle)
            *outHandle = FindPrecacheSlot_140D5ABB0(name);
        break;
    case 4:
        PrecacheDecal_140E39050(name);
        break;
    case 5:
        (*reinterpret_cast<void (**)(u8*, void*, s32, const char*)>(
            *reinterpret_cast<u8**>(g_pResourceSys_14D40B2F8) + 0x40))(
            g_pResourceSys_14D40B2F8, self, 3, name);
        break;
    default:
        break;
    }
}

// @decomp va=0x140c24190 symbol=ScriptMover_MoveToTrainNode_140C24190 status=cleaned name=sub_140c24190 subsys=server_and_world
// Validates parenting, mover mode, train node entity, distance, and acceleration before starting train-node travel.
extern "C" DECOMP_NOINLINE void ScriptMover_MoveToTrainNode_140C24190(
    u8* self, CBaseEntity* nodeEnt, float initDist, float speed, float unused, float accel)
{
    if (ResolveEHandle(*reinterpret_cast<u32*>(self + 0x310)))
    {
        Warning_1408DDB70("Moving to a train node while parented is not supported\n");
        return;
    }
    if (self[0x15cc])
    {
        Warning_1408DDB70("This function is not valid with physics-movement script movers.\n");
        return;
    }
    if (!nodeEnt)
    {
        Warning_1408DDB70("No train node entity given.\n");
        return;
    }
    void* node = (*reinterpret_cast<void* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(nodeEnt->vftable) + 0x270))(nodeEnt);
    if (!node)
    {
        Warning_1408DDB70("Given entity is not a script_mover_train_node entity.\n");
        return;
    }
    if (initDist < 0.0f)
    {
        Warning_1408DDB70("Initial distance (%f) must be greater than or equal to zero.\n", static_cast<double>(initDist));
        return;
    }
    if (accel < 0.0f)
    {
        Warning_1408DDB70("Acceleration (%f) must be greater than or equal to zero.\n", static_cast<double>(accel));
        return;
    }
    ScriptMover_MoveToTrainNodeImpl_140C24510(self, node, initDist, speed, unused, accel);
}

// @decomp va=0x140c44f20 symbol=Entity_CanUseState_140C44F20 status=cleaned name=sub_140c44f20 subsys=server_and_world
// Returns true if the entity passes the primary virtual check or its NPC state permits the action.
extern "C" DECOMP_NOINLINE bool Entity_CanUseState_140C44F20(u8* self)
{
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x300))(self))
        return true;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x230))(self))
        return false;
    s64 idx = *reinterpret_cast<s32*>(self + 0x5b40);
    s32 state = *reinterpret_cast<s32*>(g_pPlayerTable_165E4B850 + idx * 0x1e10 + 0x10e0);
    switch (state)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x140d2d350 symbol=CBaseHelicopter_Think_140D2D350 status=cleaned name=CBaseHelicopter::vfunc_488 subsys=server_and_world
// Main helicopter simulation think: updates animations, handles freeze debug mode, validates enemy, and steps AI.
extern "C" DECOMP_NOINLINE void CBaseHelicopter_Think_140D2D350(CBaseEntity* self)
{
    u8* raw = reinterpret_cast<u8*>(self);
    CGlobalVars* g = gpGlobals_14D4EC368;
    *reinterpret_cast<u32*>(raw + 0x5a34) |= 2;
    SetNextThink_140B5CEC0(self, g->curtime + 0.1f, nullptr);
    u32* f2 = reinterpret_cast<u32*>(raw + 0x5a38);
    *f2 &= ~4u;
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x8a8))(self);
    (*reinterpret_cast<void (**)(CBaseEntity*, CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x8f8))(self, self);
    if (raw[0xdc0])
        HeliAnim_140B44880(self, *reinterpret_cast<float*>(raw + 0xfe4), true);
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xc58))(self);
    if (self->m_fFlags & 1)
        return;
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xf68))(self);
    if (g_DebugFlags_14D4ECF2C & 1)
    {
        SetAbsVel_140D01D90(self, &g_vecZero_167215060);
        SetAngVel_140D026B0(self, &g_angZero_167215070);
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime + 0.1f, nullptr);
        return;
    }
    if (*reinterpret_cast<s32*>(raw + 0x5a6c) != 6)
        (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xf70))(self);
    CBaseEntity* enemy = (*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self);
    if (enemy)
    {
        CBaseEntity* e2 = (*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self);
        if (reinterpret_cast<u8*>(e2)[0x499] ||
            ((*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self)->m_nEFlags & 0x8000) ||
            HeliCheckTarget_140CDB7F0(self, (*reinterpret_cast<CBaseEntity* (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0x3f8))(self)) == 3)
        {
            HeliSetEnemy_140EA3E40(self, nullptr, true);
        }
    }
    (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self->vftable) + 0xf28))(self);
}

} // namespace AgS2HEntitiesAndWorld
