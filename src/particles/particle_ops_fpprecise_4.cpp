// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cmath>
#include <cstring>
#include <intrin.h>

// --- Merged from particle_ops_fpprecise_12.cpp ---
namespace ag_u0 {
// Particle sequence event query helper.

namespace AgW4mSeqEvt
{
struct ModelInfo
{
    virtual void Unknown() = 0;
    virtual void* GetModel(s32) = 0;
};

struct AnimEvent
{
    s32 id;
    u8 reserved[12];
    f32 cycle;
    s32 reserved2;
    s32 flags;
    u8 reserved3[12];
};

extern "C" ModelInfo* g_models_14D4EC360;
extern "C" void LoadModel_140B4F170(u8*);
extern "C" s32 GetEvent_140B41750(u8*, s32, AnimEvent*, f32, f32, s32);

static FORCEINLINE u8* Header(u8* entity)
{
    if (!*reinterpret_cast<u64*>(entity + 0xfd8))
    {
        s32 model = *reinterpret_cast<short*>(entity + 0xde);
        if (g_models_14D4EC360->GetModel(model))
            LoadModel_140B4F170(entity);
    }
    u8* header = *reinterpret_cast<u8**>(entity + 0xfd8);
    return header && *reinterpret_cast<void**>(header + 8) ? header : nullptr;
}
} // namespace AgW4mSeqEvt

using namespace AgW4mSeqEvt;

// @decomp va=0x140b4c790 symbol=HasSequenceEvent_140B4C790 status=cleaned name=sub_140b4c790 subsys=particles
extern "C" DECOMP_NOINLINE bool HasSequenceEvent_140B4C790(u8* entity, s32 sequence, s32 event)
{
    u8* header = Header(entity);
    if (header)
    {
        AnimEvent current;
        s32 cursor = 0;
        s32 id;
        do
        {
            cursor = GetEvent_140B41750(header, sequence, &current, 0.0f, 1.0f, cursor);
            if (!cursor)
                return false;
            id = current.flags & 0x400 ? *reinterpret_cast<u16*>(reinterpret_cast<u8*>(&current) + 2) : current.id;
        } while (id != event);
        return true;
    }
    return false;
}
} // namespace ag_u0

// --- Merged from particle_ops_fpprecise_13.cpp ---
namespace ag_u1 {
// Source Engine particles: find best matching weapon in inventory.

namespace AgW4nPartB536C0
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct EntVtbl
{
    u8 pad00[0x2E8];
    bool (*IsPlayer)(void* self);
    u8 pad2F0[0xA58 - 0x2F0];
    u8* (*GetInventory)(void* self);
};

struct HandleList
{
    u8 pad00[0x08];
    u32 m_hA[9];
};

struct WepInfo
{
    u8 pad00[0x264];
    s32 category;
};

struct Weapon
{
    u8 pad00[0x1238];
    u8 flag1238;
    u8 pad1239[0x15A8 - 0x1239];
    WepInfo* info;
    u8 pad15B0[0x2750 - 0x15B0];
    u32 kind;
};

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    Weapon* sub_140bf2550(void* player, s32 arg);
    bool CheckEnt_140B52D20(HandleList* inv, Weapon* wep);
}

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4nPartB536C0

using namespace AgW4nPartB536C0;

// @decomp va=0x140b536c0 size=251 status=cleaned symbol=EntInv_FindBestWeapon_140B536C0 name=sub_140b536c0 subsys=particles
extern "C" DECOMP_NOINLINE Weapon* EntInv_FindBestWeapon_140B536C0(u8* self, s32 arg)
{
    if ((*reinterpret_cast<EntVtbl**>(self))->IsPlayer(self))
    {
        u8* p = (*reinterpret_cast<EntVtbl**>(self))->IsPlayer(self) ? self : nullptr;
        Weapon* found = sub_140bf2550(p, arg);
        if (found)
            return found;
    }
    Weapon* best = nullptr;
    HandleList* inv = reinterpret_cast<HandleList*>((*reinterpret_cast<EntVtbl**>(self))->GetInventory(self));
    for (s64 i = 0; i < 9; ++i)
    {
        if (static_cast<u32>(i) < 9u)
        {
            Weapon* wep = reinterpret_cast<Weapon*>(ResolveHandle(inv->m_hA[static_cast<s32>(i)]));
            if (wep
                && (wep->kind - 1u) > 4u
                && wep->info->category != 2
                && wep->flag1238
                && !CheckEnt_140B52D20(inv, wep))
            {
                best = wep;
            }
        }
    }
    return best;
}
} // namespace ag_u1

// --- Merged from particle_ops_fpprecise_14.cpp ---
namespace ag_u2 {
// Source Engine particles: weapon handle array lookup.

namespace AgW4nPartHandles
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct EntInv_b5
{
    u8 pad00[0x1690];
    u32 m_hA[9]; // +0x1690..+0x16b3
    u32 m_hB[6]; // +0x16b4..+0x16cb
    u32 m_hActive; // +0x16cc
};

extern "C" EntInfo_48 g_EntList_14241F1A8[];

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4nPartHandles

using namespace AgW4nPartHandles;

// @decomp va=0x140b54740 size=198 status=cleaned symbol=EntInv_FindWeaponIndex_140B54740 name=sub_140b54740 subsys=particles
extern "C" DECOMP_NOINLINE s32 EntInv_FindWeaponIndex_140B54740(EntInv_b5* self, u8* target)
{
    if (!target)
        return -1;
    u32 kind = *reinterpret_cast<u32*>(target + 0x2750) - 1;
    if (kind <= 4)
    {
        for (s32 i = 0; i < 6; ++i)
        {
            u8* ent = (static_cast<u32>(i) < 6) ? ResolveHandle(self->m_hB[i]) : nullptr;
            if (ent == target)
                return i;
        }
        return -1;
    }
    for (s32 i = 0; i < 9; ++i)
    {
        u8* ent = (static_cast<u32>(i) < 9) ? ResolveHandle(self->m_hA[i]) : nullptr;
        if (ent == target)
            return i;
    }
    return -1;
}
} // namespace ag_u2

// --- Merged from particle_ops_fpprecise_2.cpp ---
namespace ag_u3 {
// Wave 3 (< 400 B) particles subsystem helpers compiled with /fp:precise.


struct Vec3
{
    float x;
    float y;
    float z;
};

struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime;      // +0x10
    u8    pad_14[0x14];
    float frametime;    // +0x28
    u8    pad_2c[0x14];
    s32   tickcount;    // +0x40
    float ticktime;     // +0x44
};

struct VtblObj
{
    void** vtbl;
};

struct DbgBuf
{
    char* ptr; // +0x00
};

extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" void*       g_pWorldEntity_14d4ecef8;
extern "C" void*       g_pModelInfo_14d4ec360;
extern "C" Vec3        g_VecZero_167215060;
extern "C" VtblObj     g_Prof_14241d000;
extern "C" const char  g_FmtEndTag_1414d5ce8[];
extern "C" const char  g_EmptyTag_1414d5ce4[];

extern "C" s32   Timer_FindSlot_140b5ccb0(void* self, const char* name);
extern "C" s32   Timer_AllocSlot_140b5cd50(void* self, const char* name);
extern "C" void  Timer_Sync_140b5d0b0(void* self, bool active);
extern "C" void  Player_ResetState_140bf3f80(void* self);
extern "C" void  Entity_CalcAbsOrigin_140d00f10(void* ent);
extern "C" bool  Entity_CheckVisible_140b61dd0(void* ent);
extern "C" float Entity_CalcAngle_140b7a630(void* ent, float t, s32 a, s32 b);
extern "C" void  Entity_CalcAbsTransform_140d00790(void* ent);
extern "C" float fmodf_141201d94(float x, float y);
extern "C" s32   Model_Precache_140cfdcc0(const char* name);
extern "C" void  DevMsg_1408ddc70(const char* fmt, ...);
extern "C" void  Warning_1408ddb70(const char* fmt, ...);
extern "C" void  Entity_SetModelIndex_140b61940(void* self, s32 idx);
extern "C" void  Player_DispatchA_14103f000(void* self, void* arg1, const char* cmd);
extern "C" void  Player_DispatchB_14103eab0(void* self, const char* cmd);
extern "C" void  DbgBuf_Ensure_140b2a4b0(DbgBuf* buf, size_t len);
extern "C" s32   Sprintf_1401dbd00(char* dst, const char* fmt, const char* arg);
extern "C" void  SQDbgServer_SendString_140b25130(void* self, const char* str);
extern "C" bool  SQDbgServer_BlockingSend_140b25200(void* self, const void* buf, s32 len);

static FORCEINLINE bool IsFlagSet(u32 flags, u32 mask)
{
    return (flags & mask) != 0;
}

static FORCEINLINE void NotifyColl(u8* self, void* field)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (*)(void*, void*)>(vtbl[0x110 / 8])(self, field);
}

// @decomp va=0x140be7ef0 symbol=Player_AddScaledVecNotify_140BE7EF0 status=cleaned name=sub_140be7ef0 subsys=particles
extern "C" DECOMP_NOINLINE void Player_AddScaledVecNotify_140BE7EF0(u8* self, const Vec3* delta)
{
    Vec3* dst = reinterpret_cast<Vec3*>(self + 0x6b80);
    float nx = dst->x + delta->x * 20.0f;
    float ny = dst->y + delta->y * 20.0f;
    float nz = dst->z + delta->z * 20.0f;
    if (nx != dst->x || ny != dst->y || nz != dst->z)
    {
        u8* notify = reinterpret_cast<u8*>(dst) - 0x38;
        void** vtbl = *reinterpret_cast<void***>(notify);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(notify, dst);
        dst->x = nx;
        dst->y = ny;
        dst->z = nz;
    }
}

// @decomp va=0x140b5ce00 symbol=Timer_RegisterSlot_140B5CE00 status=cleaned name=sub_140b5ce00 subsys=particles
extern "C" DECOMP_NOINLINE void* Timer_RegisterSlot_140B5CE00(u8* self, void* fn, float delay, const char* name)
{
    if (!name)
    {
        *reinterpret_cast<void**>(self + 0x38) = fn;
        return fn;
    }
    s32 slot = Timer_FindSlot_140b5ccb0(self, name);
    if (slot == -1)
        slot = Timer_AllocSlot_140b5cd50(self, name);
    u8* entry = *reinterpret_cast<u8**>(self + 0x98) + static_cast<s64>(slot) * 0x20;
    *reinterpret_cast<void**>(entry) = fn;
    if (delay != 0.0f)
    {
        s32 tick;
        if (delay == -1.0f)
            tick = -1;
        else
            tick = static_cast<s32>(delay / g_pGlobals_14d4ec368->ticktime + 0.5f);
        *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x98) + static_cast<s64>(slot) * 0x20 + 0x18) = tick;
        Timer_Sync_140b5d0b0(self, tick != -1);
    }
    return fn;
}

// @decomp va=0x140bf2cd0 symbol=Player_ResetNetVarsA_140BF2CD0 status=cleaned name=sub_140bf2cd0 subsys=particles
extern "C" DECOMP_NOINLINE void Player_ResetNetVarsA_140BF2CD0(u8* self)
{
    if (self[0x6ecc] != 0)
    {
        void** vtbl = *reinterpret_cast<void***>(self + 0x6ec0);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(self + 0x6ec0, self + 0x6ecc);
        self[0x6ecc] = 0;
    }
    if (*reinterpret_cast<float*>(self + 0x6ed0) != 0.0f)
    {
        void** vtbl = *reinterpret_cast<void***>(self + 0x6ec0);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(self + 0x6ec0, self + 0x6ed0);
        *reinterpret_cast<float*>(self + 0x6ed0) = 0.0f;
    }
    if (self[0x6ee4] != 0)
    {
        void** vtbl = *reinterpret_cast<void***>(self + 0x6ec0);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(self + 0x6ec0, self + 0x6ee4);
        self[0x6ee4] = 0;
    }
    Player_ResetState_140bf3f80(self);
    if (*reinterpret_cast<s32*>(self + 0x6ee0) != 0)
    {
        void** vtbl = *reinterpret_cast<void***>(self + 0x6ec0);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(self + 0x6ec0, self + 0x6ee0);
        *reinterpret_cast<s32*>(self + 0x6ee0) = 0;
    }
    if (self[0x5c75] != 0)
    {
        void** vtbl = *reinterpret_cast<void***>(self + 0x5a90);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(self + 0x5a90, self + 0x5c75);
        self[0x5c75] = 0;
    }
}

// @decomp va=0x140b93330 symbol=Entity_ShouldSkipTrace_140B93330 status=cleaned name=sub_140b93330 subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_ShouldSkipTrace_140B93330(u8* self, u8* other)
{
    if (!self || self == g_pWorldEntity_14d4ecef8)
        return true;
    if (IsFlagSet(*reinterpret_cast<u32*>(other + 0x230), 1u << 12))
        Entity_CalcAbsOrigin_140d00f10(other);
    void** vtbl = *reinterpret_cast<void***>(self);
    if (!reinterpret_cast<bool (*)(u8*, void*)>(vtbl[0x88 / 8])(self, other + 0x3dc))
        return false;
    if (self[0x230] & 1)
        return false;
    if (!Entity_CheckVisible_140b61dd0(self))
        return false;
    vtbl = *reinterpret_cast<void***>(self);
    if (!reinterpret_cast<bool (*)(u8*)>(vtbl[0x398 / 8])(self))
        return true;
    s32 tick = *reinterpret_cast<s32*>(self + 0xc4);
    if (tick == -1)
        return true;
    if (static_cast<float>(tick) * g_pGlobals_14d4ec368->ticktime == -1.0f)
        return true;
    float ang = Entity_CalcAngle_140b7a630(self, g_pGlobals_14d4ec368->curtime + 100000.0f, 0, 0);
    return ang * 57.295776f == *reinterpret_cast<float*>(self + 0x1364);
}

// @decomp va=0x140b5edc0 symbol=Entity_GetNormalizedAbsAngles_140B5EDC0 status=cleaned name=sub_140b5edc0 subsys=particles
extern "C" DECOMP_NOINLINE Vec3* Entity_GetNormalizedAbsAngles_140B5EDC0(u8* self, Vec3* out)
{
    if (IsFlagSet(*reinterpret_cast<u32*>(self + 0x230), 1u << 11))
        Entity_CalcAbsTransform_140d00790(self);
    float x = fmodf_141201d94(*reinterpret_cast<float*>(self + 0x45c), 360.0f);
    if (x > 180.0f)
        x -= 360.0f;
    else if (x < -180.0f)
        x += 360.0f;
    out->x = x;
    float y = fmodf_141201d94(*reinterpret_cast<float*>(self + 0x460), 360.0f);
    if (y > 180.0f)
        y -= 360.0f;
    else if (y < -180.0f)
        y += 360.0f;
    out->y = y;
    float z = fmodf_141201d94(*reinterpret_cast<float*>(self + 0x464), 360.0f);
    if (z > 180.0f)
        z -= 360.0f;
    else if (z < -180.0f)
        z += 360.0f;
    out->z = z;
    return out;
}

// @decomp va=0x140b61ab0 symbol=CBaseAnimating_SetModel_140B61AB0 status=cleaned name=sub_140b61ab0 subsys=particles
extern "C" DECOMP_NOINLINE void CBaseAnimating_SetModel_140B61AB0(u8* self, const char* name)
{
    s32 idx = 0;
    if (name && name[0])
    {
        void** vtbl = *reinterpret_cast<void***>(g_pModelInfo_14d4ec360);
        idx = reinterpret_cast<s32 (*)(void*, const char*)>(vtbl[0x10 / 8])(g_pModelInfo_14d4ec360, name);
        if (idx <= 0)
        {
            idx = Model_Precache_140cfdcc0(name);
            if (idx <= 0)
            {
                DevMsg_1408ddc70("Failed to load (or didn't precache) %s.\n", name);
                name = "mdl/error.rmdl";
                void** vtbl2 = *reinterpret_cast<void***>(g_pModelInfo_14d4ec360);
                idx = reinterpret_cast<s32 (*)(void*, const char*)>(vtbl2[0x10 / 8])(g_pModelInfo_14d4ec360, name);
            }
        }
    }
    void** vtbl = *reinterpret_cast<void***>(g_pModelInfo_14d4ec360);
    void* mdl = reinterpret_cast<void* (*)(void*, s32)>(vtbl[8 / 8])(g_pModelInfo_14d4ec360, idx);
    if (mdl)
    {
        void** mv = *reinterpret_cast<void***>(g_pModelInfo_14d4ec360);
        s32 type = reinterpret_cast<s32 (*)(void*, void*)>(mv[0x60 / 8])(g_pModelInfo_14d4ec360, mdl);
        void** sv = *reinterpret_cast<void***>(self);
        if (reinterpret_cast<void* (*)(u8*)>(sv[0x188 / 8])(self))
        {
            if (type != 3)
            {
                void** mv2 = *reinterpret_cast<void***>(g_pModelInfo_14d4ec360);
                s32 type2 = reinterpret_cast<s32 (*)(void*, void*)>(mv2[0x60 / 8])(g_pModelInfo_14d4ec360, mdl);
                DevMsg_1408ddc70("Setting CBaseAnimating to non-studio model %s  (type:%i)\n",
                    name ? name : "(null)", type2);
            }
        }
        else
        {
            sv = *reinterpret_cast<void***>(self);
            if (!reinterpret_cast<void* (*)(u8*)>(sv[0x280 / 8])(self))
            {
                sv = *reinterpret_cast<void***>(self);
                reinterpret_cast<void (*)(u8*)>(sv[0x288 / 8])(self);
            }
        }
    }
    else if (name && name[0])
    {
        Warning_1408ddb70("Model %s not found!", name);
    }
    Entity_SetModelIndex_140b61940(self, idx);
}

// @decomp va=0x140b724a0 symbol=CollProp_Init_140B724A0 status=cleaned name=sub_140b724a0 subsys=particles
extern "C" DECOMP_NOINLINE void CollProp_Init_140B724A0(u8* self, void* outer)
{
    void** pOuter = reinterpret_cast<void**>(self + 0x08);
    *pOuter = outer;
    NotifyColl(self, self + 0x10);
    *reinterpret_cast<u64*>(self + 0x10) = 0;
    *reinterpret_cast<u32*>(self + 0x18) = 0;
    NotifyColl(self, self + 0x1c);
    *reinterpret_cast<u64*>(self + 0x1c) = 0;
    *reinterpret_cast<u32*>(self + 0x24) = 0;
    *reinterpret_cast<u32*>(self + 0x3c) = 0;
    if (self[0x2d] != 0)
    {
        NotifyColl(self, self + 0x2d);
        self[0x2d] = 0;
    }
    if (self[0x2e] != 0)
    {
        NotifyColl(self, self + 0x2e);
        self[0x2e] = 0;
    }
    if (*reinterpret_cast<u32*>(self + 0x28) != 0)
    {
        NotifyColl(self, self + 0x28);
        *reinterpret_cast<u32*>(self + 0x28) = 0;
    }
    if (self[0x2c] != 0)
    {
        NotifyColl(self, self + 0x2c);
        self[0x2c] = 0;
    }
    if (self[0x34] != 0)
    {
        NotifyColl(self, self + 0x34);
        self[0x34] = 0;
    }
    *reinterpret_cast<float*>(self + 0x58) = g_VecZero_167215060.x;
    *reinterpret_cast<float*>(self + 0x5c) = g_VecZero_167215060.y;
    *reinterpret_cast<float*>(self + 0x60) = g_VecZero_167215060.z;
    *reinterpret_cast<float*>(self + 0x64) = g_VecZero_167215060.x;
    *reinterpret_cast<float*>(self + 0x68) = g_VecZero_167215060.y;
    *reinterpret_cast<float*>(self + 0x6c) = g_VecZero_167215060.z;
    NotifyColl(self, self + 0x40);
    *reinterpret_cast<u64*>(self + 0x40) = 0;
    *reinterpret_cast<u32*>(self + 0x48) = 0;
    NotifyColl(self, self + 0x4c);
    *reinterpret_cast<u64*>(self + 0x4c) = 0;
    *reinterpret_cast<u32*>(self + 0x54) = 0;
    *reinterpret_cast<u32*>(self + 0x70) = 0;
    *reinterpret_cast<u16*>(self + 0x30) = 0;
}

// @decomp va=0x140be7f90 symbol=Player_AddTwoVecsNotify_140BE7F90 status=cleaned name=sub_140be7f90 subsys=particles
extern "C" DECOMP_NOINLINE void Player_AddTwoVecsNotify_140BE7F90(u8* self, const Vec3* deltaA, const Vec3* deltaB)
{
    Vec3* dstA = reinterpret_cast<Vec3*>(self + 0x6b98);
    float ax = dstA->x + deltaA->x * 20.0f;
    float ay = dstA->y + deltaA->y * 20.0f;
    float az = dstA->z + deltaA->z * 20.0f;
    if (ax != dstA->x || ay != dstA->y || az != dstA->z)
    {
        u8* notify = reinterpret_cast<u8*>(dstA) - 0x50;
        void** vtbl = *reinterpret_cast<void***>(notify);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(notify, dstA);
        dstA->x = ax;
        dstA->y = ay;
        dstA->z = az;
    }
    Vec3* dstB = reinterpret_cast<Vec3*>(self + 0x6b8c);
    Vec3 copyB = *deltaB;
    float bx = dstB->x + copyB.x;
    float by = dstB->y + copyB.y;
    float bz = dstB->z + copyB.z;
    if (bx != dstB->x || by != dstB->y || bz != dstB->z)
    {
        u8* notify = reinterpret_cast<u8*>(dstB) - 0x44;
        void** vtbl = *reinterpret_cast<void***>(notify);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0])(notify, dstB);
        dstB->x = bx;
        dstB->y = by;
        dstB->z = bz;
    }
}

// @decomp va=0x140b89150 symbol=Player_DispatchCmd_140B89150 status=cleaned name=sub_140b89150 subsys=particles
extern "C" DECOMP_NOINLINE void Player_DispatchCmd_140B89150(u8* self, const char* cmd)
{
    if (cmd[0] == '\0')
        return;
    s32 token = reinterpret_cast<s32 (*)(void*)>(g_Prof_14241d000.vtbl[1])(&g_Prof_14241d000);
    bool inWindow = false;
    if (!self[0x499])
    {
        float t = g_pGlobals_14d4ec368->frametime;
        if (t >= *reinterpret_cast<float*>(self + 0x15b4) && *reinterpret_cast<float*>(self + 0x15b8) >= t)
            inWindow = true;
    }
    if (!inWindow)
    {
        if (self[0x6106])
            Player_DispatchA_14103f000(self, self, cmd);
        else
            Player_DispatchB_14103eab0(self, cmd);
    }
    reinterpret_cast<void (*)(void*, s32)>(g_Prof_14241d000.vtbl[0])(&g_Prof_14241d000, token);
    reinterpret_cast<void (*)(void*, s32, s32)>(g_Prof_14241d000.vtbl[3])(&g_Prof_14241d000, 0, 1);
}

// @decomp va=0x140b296e0 symbol=SQDbgServer_EndElem_140B296E0 status=cleaned name=sub_140b296e0 subsys=particles
extern "C" DECOMP_NOINLINE void SQDbgServer_EndElem_140B296E0(u8* self, const char* tag)
{
    struct ElemEntry
    {
        u8   hasAttr;
        char name[0x100];
    };
    static_assert(sizeof(ElemEntry) == 0x101, "ElemEntry size");
    auto* stack = reinterpret_cast<ElemEntry*>(self + 0x100);
    if (stack[*reinterpret_cast<s32*>(self + 0xa0c)].hasAttr != 0)
    {
        auto* buf = reinterpret_cast<DbgBuf*>(self + 0xa90);
        DbgBuf_Ensure_140b2a4b0(buf, std::strlen(tag) + 10);
        Sprintf_1401dbd00(buf->ptr, g_FmtEndTag_1414d5ce8, tag);
        SQDbgServer_SendString_140b25130(self, buf->ptr);
        (*reinterpret_cast<s32*>(self + 0xa0c))--;
        return;
    }
    u32 pos = *reinterpret_cast<u32*>(self + 0x1314);
    if (pos + 2 > 0x400)
    {
        if (pos != 0)
        {
            if (!SQDbgServer_BlockingSend_140b25200(self, self + 0xf14, pos))
                goto done;
            pos = 0;
            *reinterpret_cast<u32*>(self + 0x1314) = 0;
        }
        if (pos + 2 > 0x400)
        {
            SQDbgServer_BlockingSend_140b25200(self, g_EmptyTag_1414d5ce4, 2);
            (*reinterpret_cast<s32*>(self + 0xa0c))--;
            return;
        }
    }
    std::memcpy(self + 0xf14 + pos, g_EmptyTag_1414d5ce4, 2);
    *reinterpret_cast<u32*>(self + 0x1314) += 2;
done:
    (*reinterpret_cast<s32*>(self + 0xa0c))--;
}
} // namespace ag_u3
