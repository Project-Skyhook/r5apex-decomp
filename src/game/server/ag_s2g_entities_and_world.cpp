// @decomp-flags /fp:precise
// Wave 7 server_and_world (< 400 B) exact matches: entity, world, physics, and save/restore helpers.

#include "tier0/platform.h"
#include <intrin.h>
#include <malloc.h>
#include <string.h>

extern "C"
{
    __declspec(dllimport) void EnterCriticalSection(void* cs);
    __declspec(dllimport) void LeaveCriticalSection(void* cs);
    __declspec(dllimport) u32 GetCurrentThreadId();
}

namespace AgS2GEntitiesAndWorld
{
struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;          // +0x10
    u8 pad14[0x30];
    float tickInterval;     // +0x44
    u8 pad48[0x30];
    u8* pEdicts;            // +0x78
};

struct CConVar
{
    u8 pad00[0x6c];
    s32 m_nValue;           // +0x6c
};

struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
    u8 pad5a[0x1d6];
    u32 m_fFlags;           // +0x230
    u8 pad234[0xd4];
    u8 m_MoveType;          // +0x308
    u8 pad309[0xaf];
    void* m_pPhysics;       // +0x3b8
    u8 pad3c0[0x1c];
    Vector m_vecAbsVel;     // +0x3dc
    Vector m_vecAngVel;     // +0x3e8
};

struct UtlVecFlush
{
    void** m_pMemory;
    s32 m_nAllocationCount;
    s32 m_nGrowSize;
    s32 m_Size;
};

struct VecEntry
{
    void* pData;
    u8 pad08[0x18];
};

struct FlushList
{
    u8 pad00[0x08];
    void* pArg;             // +0x08
    VecEntry* pEntries;     // +0x10
    void* pCtx;             // +0x18
    u8 pad20[0x10];
    s32 nArg1;              // +0x30
    u8 pad34[0x04];
    s32 nCount;             // +0x38
};

struct MD5Ctx
{
    u32 state[4];
    u32 bits[2];
    u8 buf[64];
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8* g_pHook_14172C018;
    extern u8 g_FlushCS_165789460;
    extern UtlVecFlush g_FlushVec_165C55750;
    extern CConVar* g_pFastHash_142323FB8;
    extern u8 g_SaveType_141727D90[];
    extern s32 g_InvCount_165C4D1C4;
    extern const char** g_ppInvNames_165C4D1B8;
    extern u8* g_pEngineClient_14D4EC3A0;
    extern u8* g_pEngineServer_14D4EC388;
    extern u8 g_ClientReady_14D4E6F1B;
    extern CConVar* g_pPrecacheWarn_14231B898;
    extern u32 g_ServerThreadId_1641E443C;
    extern float g_flNeverThink_1415BC4B8;
    extern float g_flHalf_1415BB59C;

    float CalcValue_140CA3140(u8* self);
    void SetValue_140CA1B10(u8* self, s32 val);
    void Rebuild_140CA1290(u8* self);
    void FlushPre_140D7A070();
    void HookCall_140F62C00();
    void UpdateAbsVel_140D00F10(CBaseEntity* ent);
    void FlushPre_140D67BC0(FlushList* self);
    void FlushRun_140D675C0(void* ctx, s32 nArg1, void** items, void* pArg, s32 nCount);
    u32 FastHash_14046EA40(u32 v);
    void MD5_Update_14046E940(MD5Ctx* ctx, const void* data, u32 len);
    void MD5_Transform_14046E150(MD5Ctx* ctx, const void* block);
    void Warning_1408DDB70(const char* fmt, ...);
    void RegisterPrecache_140CFD4C0(s32 idx);
    void EmitSound_14103EAB0(void* ent, const char* name);
    void* GetFixup_140DF0110(void* ent);
    void FixupPre_140D655E0(void* fixup);
    void UTIL_Remove_140E37010(void* entPlus40);
    void* SpawnEnt_140CF9780(const char* cls, void* a2, void* a3, void* parent);
    void PostSpawn_140E39180(void* ent);
    s32 FindThinkCtx_140B5CCB0(void* ent, const char* name);
    s32 AllocThinkCtx_140B5CD50(void* ent, const char* name);
    void SetThinkActive_140B5D0B0(void* ent, bool active);
    void TeslaThink_140E337D0();
}

static inline void MarkEdictChanged(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        u8* flags = gpGlobals_14D4EC368->pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(flags + static_cast<s64>(edict) * 2 + 0x40), 0x200);
    }
}

static __forceinline s32 PrecacheModelHelper(const char* model)
{
    if (!(*reinterpret_cast<bool (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineServer_14D4EC388) + 0x40))(
        g_pEngineServer_14D4EC388, model))
    {
        if (!g_ClientReady_14D4E6F1B && g_pPrecacheWarn_14231B898->m_nValue != 0)
            Warning_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                model, "PrecacheModel", model);
        if (GetCurrentThreadId() != g_ServerThreadId_1641E443C)
            return -1;
    }
    s32 idx = (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineServer_14D4EC388) + 0x38))(
        g_pEngineServer_14D4EC388, model);
    if (idx != -1)
        RegisterPrecache_140CFD4C0(idx);
    return idx;
}

// @decomp va=0x140ca31c0 symbol=LockedObject_EnsureReady_140CA31C0 status=cleaned name=sub_140ca31c0 subsys=server_and_world
// Ensures a thread-safe object's cached value and internal state are initialized under its critical section.
extern "C" DECOMP_NOINLINE void LockedObject_EnsureReady_140CA31C0(u8* self)
{
    EnterCriticalSection(self + 0x538);
    if (!(*reinterpret_cast<const u8*>(self + 0x530) & 1))
    {
        s32 v = static_cast<s32>(CalcValue_140CA3140(self));
        SetValue_140CA1B10(self, v);
    }
    if (!(u8(*reinterpret_cast<u32*>(self + 0x530) >> 1) & 1))
    {
        Rebuild_140CA1290(self);
    }
    LeaveCriticalSection(self + 0x538);
}

// @decomp va=0x140d36d50 symbol=Server_FlushCallbacks_140D36D50 status=cleaned name=sub_140d36d50 subsys=server_and_world
// Runs pre-flush hooks and drains queued deferred server callbacks under the flush critical section.
extern "C" DECOMP_NOINLINE void Server_FlushCallbacks_140D36D50()
{
    FlushPre_140D7A070();
    u8* h = g_pHook_14172C018;
    if (h && *reinterpret_cast<void**>(h) && *reinterpret_cast<void**>(h + 8))
        HookCall_140F62C00();
    EnterCriticalSection(&g_FlushCS_165789460);
    for (s32 i = 0; i < g_FlushVec_165C55750.m_Size; ++i)
    {
        void* obj = g_FlushVec_165C55750.m_pMemory[i];
        (*reinterpret_cast<void (**)(void*)>(*reinterpret_cast<void**>(obj)))(obj);
    }
    g_FlushVec_165C55750.m_Size = 0;
    LeaveCriticalSection(&g_FlushCS_165789460);
}

// @decomp va=0x140cfc570 symbol=Entity_GetVelocity_140CFC570 status=cleaned name=shared_vfunc_cfc570 subsys=server_and_world
// Retrieves linear and angular velocity from either the physics object or cached entity velocity fields.
extern "C" DECOMP_NOINLINE void Entity_GetVelocity_140CFC570(CBaseEntity* self, Vector* outVel, Vector* outAngVel)
{
    if (self->m_MoveType == 7 && self->m_pPhysics)
    {
        u8* phys = static_cast<u8*>(self->m_pPhysics);
        (*reinterpret_cast<void (**)(void*, Vector*, Vector*)>(*reinterpret_cast<u8**>(phys) + 0x148))(
            phys, outVel, outAngVel);
        return;
    }
    if (outVel)
    {
        if (u8(self->m_fFlags >> 12) & 1)
            UpdateAbsVel_140D00F10(self);
        outVel->x = self->m_vecAbsVel.x;
        outVel->y = self->m_vecAbsVel.y;
        outVel->z = self->m_vecAbsVel.z;
    }
    if (outAngVel)
    {
        Vector tmp = self->m_vecAngVel;
        outAngVel->x = tmp.z;
        outAngVel->y = tmp.x;
        outAngVel->z = tmp.y;
    }
}

// @decomp va=0x140d67ad0 symbol=FlushList_Execute_140D67AD0 status=cleaned name=sub_140d67ad0 subsys=server_and_world
// Snapshots list entry pointers on the stack, dispatches the flush pass, and writes updated pointers back.
extern "C" DECOMP_NOINLINE void FlushList_Execute_140D67AD0(FlushList* self)
{
    if (self->nArg1 == 0)
        return;
    s64 count = self->nCount;
    void** items = static_cast<void**>(_alloca((count * sizeof(void*) + 0xf) & ~0xf));
    for (s32 i = 0; i != self->nCount; ++i)
        items[i] = self->pEntries[i].pData;
    FlushPre_140D67BC0(self);
    FlushRun_140D675C0(self->pCtx, self->nArg1, items, self->pArg, self->nCount);
    for (s32 i = 0; i != self->nCount; ++i)
        self->pEntries[i].pData = items[i];
}

// @decomp va=0x140c40b30 symbol=MD5_ComputeEntityHash_140C40B30 status=cleaned name=sub_140c40b30 subsys=server_and_world
// Computes a 31-bit entity identifier hash using either the fast hash helper or an inline MD5 digest.
extern "C" DECOMP_NOINLINE void MD5_ComputeEntityHash_140C40B30(u8* self)
{
    u32 hash;
    if (g_pFastHash_142323FB8->m_nValue != 0)
    {
        hash = FastHash_14046EA40(*reinterpret_cast<u32*>(self));
    }
    else
    {
        MD5Ctx ctx;
        ctx.state[0] = 0x67452301;
        ctx.state[1] = 0xefcdab89;
        ctx.state[2] = 0x98badcfe;
        ctx.state[3] = 0x10325476;
        ctx.bits[0] = 0;
        ctx.bits[1] = 0;
        MD5_Update_14046E940(&ctx, self + 0x1c8, 4);
        MD5_Update_14046E940(&ctx, self + 8, 4);
        MD5_Update_14046E940(&ctx, self + 0xc, 0xc);
        MD5_Update_14046E940(&ctx, self + 0x1cc, 4);
        u32 t = (ctx.bits[0] >> 3) & 0x3f;
        u8* p = ctx.buf + t;
        *p++ = 0x80;
        t = 64 - 1 - t;
        if (t < 8)
        {
            memset(p, 0, t);
            MD5_Transform_14046E150(&ctx, ctx.buf);
            memset(ctx.buf, 0, 56);
        }
        else
        {
            memset(p, 0, t - 8);
        }
        *reinterpret_cast<u32*>(ctx.buf + 56) = ctx.bits[0];
        *reinterpret_cast<u32*>(ctx.buf + 60) = ctx.bits[1];
        MD5_Transform_14046E150(&ctx, ctx.buf);
        hash = ctx.state[0];
    }
    *reinterpret_cast<u32*>(self + 0x184) = hash & 0x7fffffffu;
}

// @decomp va=0x140cf9890 symbol=Entity_SaveFields_140CF9890 status=cleaned name=shared_vfunc_cf9890 subsys=server_and_world
// Saves an entity's datamap fields, array entries, and edict state flags into an ISave stream.
extern "C" DECOMP_NOINLINE s32 Entity_SaveFields_140CF9890(u8* self, u8* pSave)
{
    void* desc = (*reinterpret_cast<void* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x28))(self);
    s32 res = (*reinterpret_cast<s32 (**)(u8*, u8*, void*)>(*reinterpret_cast<u8**>(pSave) + 0x20))(pSave, self, desc);
    (*reinterpret_cast<void (**)(u8*, void*)>(*reinterpret_cast<u8**>(pSave) + 0x190))(pSave, self + 0x610);
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x30))(pSave);
    (*reinterpret_cast<void (**)(u8*, void*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x60))(pSave, self + 0x20, 1);
    for (u32 i = 0; i < *reinterpret_cast<u32*>(self + 0x20); ++i)
    {
        u8* elem = *reinterpret_cast<u8**>(self + 0x28) + static_cast<u64>(i) * 16;
        (*reinterpret_cast<void (**)(u8*, void*, void*)>(*reinterpret_cast<u8**>(pSave) + 0x20))(pSave, elem, g_SaveType_141727D90);
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x40))(pSave);
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x30))(pSave);
    u8 hasEdict = (*reinterpret_cast<s16*>(self + 0x58) != -1);
    (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x70))(pSave, &hasEdict, 1);
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u16 val = *reinterpret_cast<u16*>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        (*reinterpret_cast<void (**)(u8*, u16*, s32)>(*reinterpret_cast<u8**>(pSave) + 0x50))(pSave, &val, 1);
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(pSave) + 0x40))(pSave);
    return res;
}

// @decomp va=0x140d8f770 symbol=CModInventoryDataOps_Restore_140D8F770 status=cleaned name=CModInventoryDataOps::vfunc_1 subsys=server_and_world
// Restores 32 serialized inventory mod slots by resolving item and attachment names against engine tables.
extern "C" DECOMP_NOINLINE void CModInventoryDataOps_Restore_140D8F770(void* self, u8** pOut, u8* pRestore)
{
    u8* dst = *pOut;
    for (s32 slot = 0; slot < 32; ++slot, dst += 4)
    {
        s32 v = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(pRestore) + 0x70))(pRestore);
        dst[3] = static_cast<u8>(v);
        dst[2] = 0xff;
        *reinterpret_cast<u16*>(dst) = 0x7fff;
        if (v <= 0)
            continue;
        char name[0x50];
        (*reinterpret_cast<void (**)(u8*, char*, s32, s32)>(*reinterpret_cast<u8**>(pRestore) + 0xa0))(pRestore, name, 0x50, 0);
        s32 found = -1;
        u64 invCount = static_cast<u32>(g_InvCount_165C4D1C4);
        for (u64 i = 0; i < invCount; ++i)
        {
            const char* cand = g_ppInvNames_165C4D1B8[i];
            if (!cand)
                break;
            if (strcmp(cand, name) == 0)
            {
                found = static_cast<s32>(i);
                break;
            }
        }
        if (found < 0 || static_cast<u16>(found) == 0x7fff)
        {
            dst[3] = 0;
            continue;
        }
        *reinterpret_cast<u16*>(dst) = static_cast<u16>(found);
        (*reinterpret_cast<void (**)(u8*, char*, s32, s32)>(*reinterpret_cast<u8**>(pRestore) + 0xa0))(pRestore, name, 0x50, 0);
        if (name[0])
        {
            u32 idx = (*reinterpret_cast<u32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineClient_14D4EC3A0) + 0x48))(
                g_pEngineClient_14D4EC3A0, name);
            if (idx == 0xffff)
                dst[3] = 0;
            else
                dst[2] = static_cast<u8>(idx);
        }
    }
}

// @decomp va=0x140deb2f0 symbol=CPointSpotlight_Precache_140DEB2F0 status=cleaned name=CPointSpotlight::vfunc_24 subsys=server_and_world
// Precaches the glow and beam materials used by point_spotlight entities.
extern "C" DECOMP_NOINLINE void CPointSpotlight_Precache_140DEB2F0(u8* self)
{
    s32 idx = PrecacheModelHelper("sprites/light_glow03.vmt");
    const char* beam = "engine/point_spotlight_beam.vmt";
    u8* eng = g_pEngineServer_14D4EC388;
    *reinterpret_cast<s32*>(self + 0xb38) = idx;
    if (!(*reinterpret_cast<bool (**)(u8*, const char*)>(*reinterpret_cast<u8**>(eng) + 0x40))(eng, beam))
    {
        if (!g_ClientReady_14D4E6F1B && g_pPrecacheWarn_14231B898->m_nValue != 0)
            Warning_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                beam, "PrecacheModel", beam);
        if (GetCurrentThreadId() != g_ServerThreadId_1641E443C)
            return;
    }
    s32 bidx = (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pEngineServer_14D4EC388) + 0x38))(
        g_pEngineServer_14D4EC388, beam);
    if (bidx != -1)
        RegisterPrecache_140CFD4C0(bidx);
}

// @decomp va=0x140df0280 symbol=Sawblade_Stick_140DF0280 status=cleaned name=sub_140df0280 subsys=server_and_world
// Sticks a physics sawblade prop into the struck surface and attaches a motion fixup helper entity.
extern "C" DECOMP_NOINLINE void Sawblade_Stick_140DF0280(u8* self, void* a2, void* a3, void* a4)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0x30))(phys))
        return;
    EmitSound_14103EAB0(self, "Metal.SawbladeStick");
    (*reinterpret_cast<void (**)(u8*, void*, void*, s32, bool, bool, bool, bool)>(*reinterpret_cast<u8**>(self) + 0x438))(
        self, a2, nullptr, 0, true, true, false, true);
    u8* fixup = static_cast<u8*>(GetFixup_140DF0110(self));
    if (fixup)
    {
        FixupPre_140D655E0(fixup);
        UTIL_Remove_140E37010(fixup + 0x40);
    }
    u8* spawned = static_cast<u8*>(SpawnEnt_140CF9780("point_enable_motion_fixup", a3, a4, self));
    PostSpawn_140E39180(spawned);
    if (spawned)
        (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(spawned) + 0xf8))(spawned, self, -1);
    u8* phys2 = *reinterpret_cast<u8**>(self + 0x3b8);
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(phys2) + 0x60))(phys2, 0);
    u32 bits = *reinterpret_cast<u32*>(self + 0x5b4);
    u32 nextBits = bits | 0x40;
    if (bits != nextBits)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<u32*>(self + 0x5b4) = nextBits;
    }
    if (*reinterpret_cast<s32*>(self + 0x3a4) != 1)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<s32*>(self + 0x3a4) = 1;
    }
}

// @decomp va=0x140e336b0 symbol=TeslaTrap_SetThinkTime_140E336B0 status=cleaned name=sub_140e336b0 subsys=server_and_world
// Updates the tesla trap think interval and reschedules its named think context.
extern "C" DECOMP_NOINLINE void TeslaTrap_SetThinkTime_140E336B0(u8* self, float time)
{
    if (*reinterpret_cast<float*>(self + 0xd40) != time)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<float*>(self + 0xd40) = time;
    }
    if (self[0xd3c])
    {
        MarkEdictChanged(self);
        self[0xd3c] = 0;
    }
    float t = *reinterpret_cast<float*>(self + 0xd40);
    s32 idx = FindThinkCtx_140B5CCB0(self, "tesla_trap_think_context");
    if (idx == -1)
        idx = AllocThinkCtx_140B5CD50(self, "tesla_trap_think_context");
    u8* base = *reinterpret_cast<u8**>(self + 0x98);
    s64 off = static_cast<s64>(idx) << 5;
    *reinterpret_cast<void (**)(void)>(base + off) = TeslaThink_140E337D0;
    if (t != 0.0f)
    {
        s32 tick;
        if (t == g_flNeverThink_1415BC4B8)
            tick = -1;
        else
            tick = static_cast<s32>(t / gpGlobals_14D4EC368->tickInterval + g_flHalf_1415BB59C);
        *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x98) + off + 0x18) = tick;
        SetThinkActive_140B5D0B0(self, tick != -1);
    }
}

} // namespace AgS2GEntitiesAndWorld
