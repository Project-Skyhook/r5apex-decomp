// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cfloat>
#include <intrin.h>
#include <string.h>

// --- Merged from particle_ops_ltcg_fpprecise.cpp ---
namespace ag_u0 {
// Source Engine ScriptDamageInfo and Squirrel entity binding helpers (default /fp:fast, LTCG).


struct Vec3
{
    float x;
    float y;
    float z;
};

struct SQObject
{
    u32 type;
    u32 pad_04;
    union
    {
        u64   u64Val;
        s32   intVal;
        float floatVal;
        char* strVal;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQVM
{
    u8        pad_00[0x54];
    u32       stackBaseIdx; // +0x54
    SQObject* stackBase;    // +0x58
    void*     sharedState;  // +0x60
    u8        pad_68[0x10];
    u32       top;          // +0x78
    u8        pad_7c[0x0c];
    SQObject* stack;        // +0x88
};

struct ScriptDamageInfo
{
    u8* writePtr; // +0x00
    u8* readPtr;  // +0x08
};

struct EntityObj
{
    u8 pad_00[0x78];
    const char* className; // +0x78
    u8 pad_80[0xae8 - 0x80];
    u64 realmMask; // +0xae8
};

struct DamageGlobals
{
    u8  pad_00[0x6c];
    s32 allowNegative; // +0x6c
};

struct StringEntry
{
    u8          pad_00[0x10];
    const char* text; // +0x10
    u8          pad_18[0x00];
};
static_assert(sizeof(StringEntry) == 0x18, "StringEntry size");

struct EntityMethods
{
    void MethodA(s32 idx, float* val);
    void MethodB(s32 idx, float* val);
    void MethodC(s32 a, s32 b);
    void MethodD(s32 a, void* other);
    void MethodE(s32 a, void* other, s32 b, s32 c);
    void MethodF(s32 a, s32 b, s32 c);
    void MethodI(s32 a, s32 b, s32 c, float* v1, float* v2);
    void MethodJ(s32 a, s32 b, s32 c, s32 d, s32 e);
    void MethodK(s32 a, s32 b, s32 c, float* v1, float* v2, s32 d, s32 e);
    void MethodL(void* other);
    void MethodM(s32 a, s32 b, float c);
    void GrantPickup(s32 a, s32 b, float* v, s32 c, s32 d, s32 e);
};

extern "C" u8 g_DamageInfoTag_142348d70;
extern "C" u8 g_SQTypeTag_1423a29d0;
extern "C" Vec3 g_VecZero_167215060;
extern "C" DamageGlobals* g_pDamageGlobals_142348bd8;
extern "C" StringEntry* g_pStringTable_142391238;

extern "C" void Error_1408ddb70(const char* fmt, ...);
extern "C" void ScriptDamageInfo_SetDeathPackage_140b38ac0(u8* info, const char* name);
extern "C" void Entity_MethodA_140b82b40(void* obj, s32 idx, float* val);
extern "C" void Entity_MethodB_140b828a0(void* obj, s32 idx, float* val);
extern "C" void Entity_MethodC_140b82a30(void* obj, s32 a, s32 b);
extern "C" void Entity_MethodD_140b82bf0(void* obj, s32 a, void* other);
extern "C" void Entity_MethodE_140b82dd0(void* obj, s32 a, void* other, s32 b, s32 c);
extern "C" void Entity_MethodF_140b81790(void* obj, s32 a, s32 b, s32 c);
extern "C" void* Entity_MethodG_140b82560(void* obj, s32 a, s32 b, s32 c);
extern "C" void* Entity_MethodH_140b826f0(void* obj, s32 a, s32 b, s32 c, float* v1, float* v2);
extern "C" void Entity_MethodI_140b81de0(void* obj, s32 a, s32 b, s32 c, float* v1, float* v2);
extern "C" void Entity_MethodJ_140b81ac0(void* obj, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Entity_MethodK_140b821a0(void* obj, s32 a, s32 b, s32 c, float* v1, float* v2, s32 d, s32 e);
extern "C" void Entity_MethodL_140bb52e0(void* obj, void* other);
extern "C" void Entity_MethodM_140bb61d0(void* obj, s32 a, s32 b, float c);
extern "C" void Entity_GrantPickup_140b711f0(void* obj, s32 a, s32 b, float* v, s32 c, s32 d, s32 e);
extern "C" void Entity_SetRealms_140b62290(void* obj, u64 mask);
extern "C" const char* Entity_GetDebugName_140b61e30(void* obj);
extern "C" void Entity_ParticleStart_140d743f0(void* obj);
extern "C" void Entity_ParticleStop_140d74490(void* obj, s32 flag);
extern "C" void UTIL_Remove_140e37010(void* handle);
extern "C" void Entity_Action_140b68420(void* obj, s32 flag);
extern "C" void FindTeammates_140bb6350(SQVM* vm, void* unused, void* buf);
extern "C" void SQ_PushResult_140b38440(SQVM* vm, void* res);
extern "C" void SQ_PushBool_141061cd0(SQVM* vm, s32 val);
extern "C" void SQ_PushString_141061a50(SQVM* vm, const char* s, s32 len);
extern "C" bool SQ_GetEntity_1410586e0(SQVM* vm, void** outEnt);
extern "C" void SQ_ThrowError_141055b50(void* errCtx, SQVM* vm);
extern "C" void Entity_SetFlagPair_140b5f4b0(void* self, void* other, u8 flag, float f, u8 isInt, const char* s, s32 n);
extern "C" s32  V_snprintf_14047cbe0(char* dst, s32 cap, const char* fmt, ...);
extern "C" char* V_strncat_1411c1a80(char* dst, const char* src, size_t n);
extern "C" u16  StringTable_GetInvalid_140c73030();

extern "C" void* SQ_GetEntity_1410586e0_unused;
static DECOMP_NOINLINE s32 V_stricmp_140466d30(const char* a, const char* b)
{
    for (;;)
    {
        unsigned char c1 = static_cast<unsigned char>(*a++);
        unsigned char c2 = static_cast<unsigned char>(*b++);
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
            continue;
        }
        if (c2 == 0)
            return static_cast<s32>(c1) - static_cast<s32>(c2);
        unsigned int l1 = (c1 - 'A' <= 25u) ? (c1 + 32u) : c1;
        unsigned int l2 = (c2 - 'A' <= 25u) ? (c2 + 32u) : c2;
        if (l1 != l2)
            return static_cast<s32>(l1 - l2);
    }
}
extern "C" __declspec(dllexport) s32 _ltcg_keep_stricmp_w4a(const char* a, const char* b)
{
    return V_stricmp_140466d30(a, b);
}

// Local stub mirroring sq_getinstanceup (0x141056980) for LTCG register preservation.
static DECOMP_NOINLINE void* SQ_GetInstanceUP_141056980(void* /*unused*/, SQObject* obj, void* typeTag)
{
    if (!obj)
        return nullptr;
    if (!(obj->type & 0x408000))
        return nullptr;
    u64 inst = obj->u64Val;
    u64 userPtr = *reinterpret_cast<u64*>(inst + 0x50);
    if (!userPtr)
        return nullptr;
    if (!typeTag)
        return reinterpret_cast<void*>(userPtr);
    u64 cls = *reinterpret_cast<u64*>(inst + 0x48);
    u64 tag = *reinterpret_cast<u64*>(cls + 0xa8);
    u64 t = reinterpret_cast<u64>(typeTag);
    if (tag == t)
        return reinterpret_cast<void*>(userPtr);
    if ((tag & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u64 cur = *reinterpret_cast<u64*>(tag + 0x18); cur; cur = *reinterpret_cast<u64*>(cur + 0x18))
    {
        if (cur == t)
            return reinterpret_cast<void*>(userPtr);
    }
    return nullptr;
}

extern "C" __declspec(dllexport) void* _ltcg_keep_sq_getinstanceup_w4a(void* a, SQObject* b, void* c)
{
    return SQ_GetInstanceUP_141056980(a, b, c);
}

static FORCEINLINE ScriptDamageInfo* GetDamageInfo(SQObject* obj)
{
    if (!obj)
        return nullptr;
    return static_cast<ScriptDamageInfo*>(SQ_GetInstanceUP_141056980(nullptr, obj, &g_DamageInfoTag_142348d70));
}

static FORCEINLINE s32 GetSQInt(const SQObject& o)
{
    return (o.type == 0x5000002) ? o.intVal : static_cast<s32>(o.floatVal);
}

static FORCEINLINE float GetSQFloat(const SQObject& o)
{
    return (o.type == 0x5000004) ? o.floatVal : static_cast<float>(o.intVal);
}

static FORCEINLINE s32 CheckVMError(SQVM* vm, s32 okRet)
{
    u8* ctx = static_cast<u8*>(vm->sharedState);
    if (*reinterpret_cast<s32*>(ctx + 0x4438) == 0)
        return okRet;
    SQ_ThrowError_141055b50(*reinterpret_cast<void**>(ctx + 0x4428), vm);
    return -1;
}

static FORCEINLINE const char* ResolveDeathPackageName(u8* readPtr)
{
    if (!readPtr)
        return nullptr;
    u16 idx = *reinterpret_cast<u16*>(readPtr + 0x34);
    if (idx == StringTable_GetInvalid_140c73030())
        return nullptr;
    const char* str = g_pStringTable_142391238[idx].text;
    if (!str)
        return nullptr;
    return str + 6;
}

static FORCEINLINE double FastAbsD(double x)
{
    union { double d; u64 u; } v;
    v.d = x;
    v.u &= 0x7fffffffffffffffULL;
    return v.d;
}

static FORCEINLINE float FabsF(float x)
{
    return static_cast<float>(FastAbsD(static_cast<double>(x)));
}

static const char* const kDeathTypes[6] = {
    "instant",
    "long",
    "knockback",
    "grapple",
    "bleedout",
    "downedKill",
};

// Set damage flags field (+0x5c) on a writable ScriptDamageInfo.
// @decomp va=0x140bb34b0 symbol=ScriptDamageInfo_SetFlags_140BB34B0 status=cleaned name=sub_140bb34b0 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetFlags_140BB34B0(SQObject* obj, s32 flags)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (di->writePtr)
        *reinterpret_cast<s32*>(di->writePtr + 0x5c) = flags;
}

// Bitwise-OR damage flags field (+0x5c) on a writable ScriptDamageInfo.
// @decomp va=0x140bb3500 symbol=ScriptDamageInfo_AddFlags_140BB3500 status=cleaned name=sub_140bb3500 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_AddFlags_140BB3500(SQObject* obj, s32 flags)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (di->writePtr)
        *reinterpret_cast<s32*>(di->writePtr + 0x5c) |= flags;
}

// Clear bits in damage flags field (+0x5c) on a writable ScriptDamageInfo.
// @decomp va=0x140bb3550 symbol=ScriptDamageInfo_RemoveFlags_140BB3550 status=cleaned name=sub_140bb3550 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_RemoveFlags_140BB3550(SQObject* obj, s32 flags)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (di->writePtr)
        *reinterpret_cast<s32*>(di->writePtr + 0x5c) &= ~flags;
}

// Set damage type field (+0x60) on a writable ScriptDamageInfo.
// @decomp va=0x140bb35a0 symbol=ScriptDamageInfo_SetType_140BB35A0 status=cleaned name=sub_140bb35a0 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetType_140BB35A0(SQObject* obj, s32 val)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (di->writePtr)
        *reinterpret_cast<s32*>(di->writePtr + 0x60) = val;
}

// Set byte flag (+0x36) on a writable ScriptDamageInfo.
// @decomp va=0x140bb33a0 symbol=ScriptDamageInfo_SetByte36_140BB33A0 status=cleaned name=sub_140bb33a0 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetByte36_140BB33A0(SQObject* obj, u8 val)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (di->writePtr)
        di->writePtr[0x36] = val;
}

// Test whether all bits in mask are set in ScriptDamageInfo field +0x74.
// @decomp va=0x140bb31e0 symbol=ScriptDamageInfo_HasMask_140BB31E0 status=cleaned name=sub_140bb31e0 subsys=particles
extern "C" DECOMP_NOINLINE bool ScriptDamageInfo_HasMask_140BB31E0(SQObject* obj, s32 mask)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return false;
    }
    return (*reinterpret_cast<s32*>(di->readPtr + 0x74) & mask) == mask;
}

// Forward death package name setter to underlying CTakeDamageInfo if writable.
// @decomp va=0x140bb3770 symbol=ScriptDamageInfo_SetString770_140BB3770 status=cleaned name=sub_140bb3770 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetString770_140BB3770(SQObject* obj, const char* name)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (di->writePtr)
        ScriptDamageInfo_SetDeathPackage_140b38ac0(di->writePtr, name);
}

// Set field (+0x7c) directly on a writable ScriptDamageInfo.
// @decomp va=0x140bb38e0 symbol=ScriptDamageInfo_SetField7C_140BB38E0 status=cleaned name=sub_140bb38e0 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetField7C_140BB38E0(SQObject* obj, s32 val)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    *reinterpret_cast<s32*>(di->writePtr + 0x7c) = val;
}

// Bitwise-OR mask into field (+0x74) on a writable ScriptDamageInfo, reporting error if read-only.
// @decomp va=0x140bb3ae0 symbol=ScriptDamageInfo_AddMask74_140BB3AE0 status=cleaned name=sub_140bb3ae0 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_AddMask74_140BB3AE0(SQObject* obj, s32 mask)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (!di->writePtr)
    {
        Error_1408ddb70("Cannot set data on read-only damageinfo.");
        return;
    }
    *reinterpret_cast<s32*>(di->writePtr + 0x74) |= mask;
}

// Read Vec3 at offset +0x10 from ScriptDamageInfo readPtr.
// @decomp va=0x140bb2df0 symbol=ScriptDamageInfo_GetVec10_140BB2DF0 status=cleaned name=sub_140bb2df0 subsys=particles
extern "C" DECOMP_NOINLINE Vec3 ScriptDamageInfo_GetVec10_140BB2DF0(SQObject* obj)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return g_VecZero_167215060;
    }
    return *reinterpret_cast<Vec3*>(di->readPtr + 0x10);
}

// Read Vec3 at offset +0x04 from ScriptDamageInfo readPtr.
// @decomp va=0x140bb30b0 symbol=ScriptDamageInfo_GetVec04_140BB30B0 status=cleaned name=sub_140bb30b0 subsys=particles
extern "C" DECOMP_NOINLINE Vec3 ScriptDamageInfo_GetVec04_140BB30B0(SQObject* obj)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return g_VecZero_167215060;
    }
    return *reinterpret_cast<Vec3*>(di->readPtr + 0x04);
}

// Set damage magnitude field (+0x00) after validating non-negativity.
// @decomp va=0x140bb35f0 symbol=ScriptDamageInfo_SetForceMag_140BB35F0 status=cleaned name=sub_140bb35f0 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetForceMag_140BB35F0(SQObject* obj, float mag)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (0.0f > mag)
    {
        Error_1408ddb70("damageMagnitude is not >= 0, received %f", static_cast<double>(mag));
        return;
    }
    if (di->writePtr)
        *reinterpret_cast<float*>(di->writePtr) = mag;
}

// Set damage value (+0x38) with non-negative and max-value clamping/validation.
// @decomp va=0x140bb33f0 symbol=ScriptDamageInfo_SetDamage_140BB33F0 status=cleaned name=sub_140bb33f0 subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetDamage_140BB33F0(SQObject* obj, float damage)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (!di)
    {
        Error_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return;
    }
    if (damage < 0.0f)
    {
        if (!g_pDamageGlobals_142348bd8->allowNegative)
        {
            Error_1408ddb70("damage is not >= 0, received %f", static_cast<double>(damage));
            return;
        }
        damage = 0.0f;
    }
    if (di->writePtr)
    {
        if (damage > 524287.0f)
        {
            Error_1408ddb70("Damage %f over max damage value of %i", static_cast<double>(damage), 0x7ffff);
            damage = 524287.0f;
        }
        *reinterpret_cast<float*>(di->writePtr + 0x38) = damage;
    }
}

// Push whether entity realm mask shares any bit with another script entity.
// @decomp va=0x140b623c0 symbol=SQ_HasSharedRealm_140B623C0 status=cleaned name=sub_140b623c0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_HasSharedRealm_140B623C0(EntityObj* self, SQVM* vm)
{
    SQObject val = vm->stackBase[1];
    EntityObj* other = (val.type == 0x1000001u)
        ? nullptr
        : static_cast<EntityObj*>(SQ_GetInstanceUP_141056980(vm, &val, &g_SQTypeTag_1423a29d0));
    SQ_PushBool_141061cd0(vm, (self->realmMask & other->realmMask) != 0);
    return 1;
}

// Merge another script entity's realm mask into this entity.
// @decomp va=0x140b62650 symbol=SQ_AddEntityRealms_140B62650 status=cleaned name=sub_140b62650 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_AddEntityRealms_140B62650(EntityObj* self, SQVM* vm)
{
    SQObject val = vm->stackBase[1];
    EntityObj* other;
    if (val.type == 0x1000001u ||
        !(other = static_cast<EntityObj*>(SQ_GetInstanceUP_141056980(vm, &val, &g_SQTypeTag_1423a29d0))))
    {
        Error_1408ddb70("otherEntity is NULL. Trying to add entity %s to otherEntity's realms.", Entity_GetDebugName_140b61e30(self));
        return 0;
    }
    Entity_SetRealms_140b62290(self, other->realmMask | self->realmMask);
    return 0;
}

// Squirrel binding validating entity arg and calling Entity_Action_140b68420.
// @decomp va=0x140bc9ca0 symbol=SQ_EntityAction_140BC9CA0 status=cleaned name=sub_140bc9ca0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_EntityAction_140BC9CA0(SQVM* vm)
{
    void* ent;
    if (!SQ_GetEntity_1410586e0(vm, &ent))
        return -1;
    SQObject arg1 = vm->stackBase[1];
    if (SQ_GetInstanceUP_141056980(vm, &arg1, &g_SQTypeTag_1423a29d0))
        Error_1408ddb70("Invalid entity.");
    else
        Entity_Action_140b68420(ent, 0);
    return CheckVMError(vm, 0);
}

// Squirrel binding starting an info_particle_system entity.
// @decomp va=0x140bc8d10 symbol=SQ_ParticleStart_140BC8D10 status=cleaned name=sub_140bc8d10 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_ParticleStart_140BC8D10(SQVM* vm)
{
    SQObject arg1 = vm->stackBase[1];
    EntityObj* ent = static_cast<EntityObj*>(SQ_GetInstanceUP_141056980(vm, &arg1, &g_SQTypeTag_1423a29d0));
    if (ent && V_stricmp_140466d30(ent->className ? ent->className : "", "info_particle_system") == 0)
        Entity_ParticleStart_140d743f0(ent);
    else
        Error_1408ddb70("Entity is not a particle system");
    return CheckVMError(vm, 0);
}

// Squirrel binding removing an info_particle_system entity.
// @decomp va=0x140bc8e50 symbol=SQ_ParticleDestroy_140BC8E50 status=cleaned name=sub_140bc8e50 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_ParticleDestroy_140BC8E50(SQVM* vm)
{
    SQObject arg1 = vm->stackBase[1];
    EntityObj* ent = static_cast<EntityObj*>(SQ_GetInstanceUP_141056980(vm, &arg1, &g_SQTypeTag_1423a29d0));
    if (ent && V_stricmp_140466d30(ent->className ? ent->className : "", "info_particle_system") == 0)
        UTIL_Remove_140e37010(reinterpret_cast<u8*>(ent) + 0x40);
    else
        Error_1408ddb70("Entity is not a particle system");
    return CheckVMError(vm, 0);
}

// Squirrel binding stopping an info_particle_system entity.
// @decomp va=0x140bc8db0 symbol=SQ_ParticleStop_140BC8DB0 status=cleaned name=sub_140bc8db0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_ParticleStop_140BC8DB0(SQVM* vm)
{
    SQObject arg1 = vm->stackBase[1];
    EntityObj* ent = static_cast<EntityObj*>(SQ_GetInstanceUP_141056980(vm, &arg1, &g_SQTypeTag_1423a29d0));
    if (ent && V_stricmp_140466d30(ent->className ? ent->className : "", "info_particle_system") == 0)
        Entity_ParticleStop_140d74490(ent, 0);
    else
        Error_1408ddb70("Entity is not a particle system");
    return CheckVMError(vm, 0);
}

// Squirrel binding invoking Entity_MethodG_140b82560 and pushing result.
// @decomp va=0x140bc8fe0 symbol=SQ_EntityMethodG_140BC8FE0 status=cleaned name=sub_140bc8fe0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_EntityMethodG_140BC8FE0(SQVM* vm)
{
    SQObject* base = vm->stackBase;
    s32 c = GetSQInt(base[4]);
    s32 b = GetSQInt(base[3]);
    s32 a = GetSQInt(base[2]);
    SQObject arg1 = base[1];
    void* obj = SQ_GetInstanceUP_141056980(vm, &arg1, &g_SQTypeTag_1423a29d0);
    SQ_PushResult_140b38440(vm, Entity_MethodG_140b82560(obj, a, b, c));
    return CheckVMError(vm, 1);
}

// Squirrel binding invoking Entity_MethodH_140b826f0 and pushing result.
// @decomp va=0x140bc8ef0 symbol=SQ_EntityMethodH_140BC8EF0 status=cleaned name=sub_140bc8ef0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_EntityMethodH_140BC8EF0(SQVM* vm)
{
    SQObject* base = vm->stackBase;
    s32 c = GetSQInt(base[4]);
    s32 b = GetSQInt(base[3]);
    s32 a = GetSQInt(base[2]);
    SQObject arg1 = base[1];
    void* obj = SQ_GetInstanceUP_141056980(vm, &arg1, &g_SQTypeTag_1423a29d0);
    SQ_PushResult_140b38440(vm, Entity_MethodH_140b826f0(obj, a, b, c,
        reinterpret_cast<float*>(reinterpret_cast<u8*>(base) + 0x54),
        reinterpret_cast<float*>(reinterpret_cast<u8*>(base) + 0x64)));
    return CheckVMError(vm, 1);
}
} // namespace ag_u0

// --- Merged from particle_ops_ltcg_fpprecise_2.cpp ---
namespace ag_u1 {
// Source Engine highlight fade-in/fade-out helpers (LTCG, /fp:precise).


static FORCEINLINE float ClampMinSS(float minVal, float val)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(minVal), _mm_set_ss(val)));
}

struct GlobalVars
{
    u8    pad_00[0x10];
    float curTime;
};

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;

void __cdecl Warning_1408ddb70(const char* fmt, ...);
}

static volatile float g_hlBlendSink;

// Leaf float helper: clobbers only rax and xmm0..xmm5 (preserves rdx, r8, r9).
static DECOMP_NOINLINE float sub_140b5a160(float alpha, float startTime, float endTime)
{
    float d = endTime - startTime;
    float t = (alpha - startTime) / d;
    if (t < 0.0f)
        t = 0.0f;
    if (t > 1.0f)
        t = 1.0f;
    if (alpha < 0.0f)
        return alpha * t - alpha;
    return (1.0f - alpha) * t + alpha;
}

extern "C" __declspec(dllexport) float __keep_hl_blend(float a, float s, float e)
{
    float r = sub_140b5a160(a, s, e);
    g_hlBlendSink = r;
    return r;
}

// @decomp va=0x140bc28b0 symbol=Highlight_StartFadeIn_140BC28B0 status=cleaned name=sub_140bc28b0 subsys=particles
extern "C" DECOMP_NOINLINE void Highlight_StartFadeIn_140BC28B0(float duration, float* pAlpha, float* pStart, float* pEnd)
{
    if (duration < 0.0f)
    {
        Warning_1408ddb70("Highlight: fade duration should be positive. Actual value is %g.\n", static_cast<double>(duration));
        return;
    }
    float cur;
    if (*pStart == *pEnd)
        cur = 0.0f;
    else
        cur = sub_140b5a160(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = cur;
    float d = ClampMinSS(0.01f, duration);
    *pStart = g_pGlobals_14d4ec368->curTime;
    *pEnd = d + g_pGlobals_14d4ec368->curTime;
}

// @decomp va=0x140bc2800 symbol=Highlight_StartFadeOut_140BC2800 status=cleaned name=sub_140bc2800 subsys=particles
extern "C" DECOMP_NOINLINE void Highlight_StartFadeOut_140BC2800(float duration, float* pAlpha, float* pStart, float* pEnd)
{
    if (duration < 0.0f)
    {
        Warning_1408ddb70("Highlight: fade duration should be positive. Actual value is %g.\n", static_cast<double>(duration));
        return;
    }
    float cur;
    if (*pStart == *pEnd)
        cur = 1.0f;
    else
        cur = sub_140b5a160(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = -cur;
    float d = ClampMinSS(0.01f, duration);
    *pStart = g_pGlobals_14d4ec368->curTime;
    *pEnd = d + g_pGlobals_14d4ec368->curTime;
}
} // namespace ag_u1

// --- Merged from particle_ops_ltcg_fpprecise_3.cpp ---
namespace ag_u2 {
// Source Engine particles: C_ScriptDamageInfo::SetDeathPackage validator.

namespace AgW4nPartDeathPkg
{
struct SQObject
{
    u32 type;
    u32 pad_04;
    union
    {
        u64 u64Val;
        s32 intVal;
        f32 floatVal;
        char* strVal;
    };
};

struct ScriptDamageInfo
{
    u8* writePtr;       // +0x00
    u8* readPtr;        // +0x08
};

extern "C"
{
    extern u8 g_DamageInfoTag_142348D70;
    void Error_1408DDB70(const char* fmt, ...);
    s32 V_snprintf_14047CBE0(char* dst, s32 cap, const char* fmt, ...);
    char* V_strncat_1411C1A80(char* dst, const char* src, size_t n);
}

static DECOMP_NOINLINE s32 V_stricmp_140466D30(const char* a, const char* b)
{
    for (;;)
    {
        unsigned char c1 = static_cast<unsigned char>(*a++);
        unsigned char c2 = static_cast<unsigned char>(*b++);
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
            continue;
        }
        if (c2 == 0)
            return static_cast<s32>(c1) - static_cast<s32>(c2);
        unsigned int l1 = (c1 - 'A' <= 25u) ? (c1 + 32u) : c1;
        unsigned int l2 = (c2 - 'A' <= 25u) ? (c2 + 32u) : c2;
        if (l1 != l2)
            return static_cast<s32>(l1 - l2);
    }
}

extern "C" __declspec(dllexport) s32 _ltcg_keep_stricmp_w4n(const char* a, const char* b)
{
    return V_stricmp_140466D30(a, b);
}

static DECOMP_NOINLINE void* SQ_GetInstanceUP_141056980(void* /*unused*/, SQObject* obj, void* typeTag)
{
    if (!obj)
        return nullptr;
    if (!(obj->type & 0x408000))
        return nullptr;
    u64 inst = obj->u64Val;
    u64 userPtr = *reinterpret_cast<u64*>(inst + 0x50);
    if (!userPtr)
        return nullptr;
    if (!typeTag)
        return reinterpret_cast<void*>(userPtr);
    u64 cls = *reinterpret_cast<u64*>(inst + 0x48);
    u64 tag = *reinterpret_cast<u64*>(cls + 0xa8);
    u64 t = reinterpret_cast<u64>(typeTag);
    if (tag == t)
        return reinterpret_cast<void*>(userPtr);
    if ((tag & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u64 cur = *reinterpret_cast<u64*>(tag + 0x18); cur; cur = *reinterpret_cast<u64*>(cur + 0x18))
    {
        if (cur == t)
            return reinterpret_cast<void*>(userPtr);
    }
    return nullptr;
}

extern "C" __declspec(dllexport) void* _ltcg_keep_sq_getinstanceup_w4n_dp(void* a, SQObject* b, void* c)
{
    return SQ_GetInstanceUP_141056980(a, b, c);
}

static FORCEINLINE ScriptDamageInfo* GetDamageInfo(SQObject* obj)
{
    if (!obj)
        return nullptr;
    return static_cast<ScriptDamageInfo*>(SQ_GetInstanceUP_141056980(nullptr, obj, &g_DamageInfoTag_142348D70));
}

static const char* const kDeathTypes[6] = {
    "instant",
    "long",
    "knockback",
    "grapple",
    "bleedout",
    "downedKill",
};

static FORCEINLINE void AppendCapped(char* dst, const char* src, size_t maxBuf)
{
    size_t dstLen = strlen(dst);
    size_t srcLen = strlen(src);
    if (dstLen + srcLen >= maxBuf)
        srcLen = maxBuf - 1 - dstLen;
    if (srcLen)
    {
        V_strncat_1411C1A80(dst, src, srcLen)[maxBuf - 1] = '\0';
    }
}
} // namespace AgW4nPartDeathPkg

using namespace AgW4nPartDeathPkg;

// @decomp va=0x140bb3920 size=367 status=cleaned symbol=ScriptDamageInfo_SetDeathType_140BB3920 name=C_ScriptDamageInfo::SetDeathPackage subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetDeathType_140BB3920(SQObject* obj, const char* value)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (di)
    {
        for (u64 i = 0; i < 6; ++i)
        {
            if (V_stricmp_140466D30(value, kDeathTypes[i]) == 0)
            {
                *reinterpret_cast<u32*>(di->readPtr + 0x64) = static_cast<u32>(i);
                return;
            }
        }
        char msg[1024];
        V_snprintf_14047CBE0(msg, sizeof(msg),
            "CodeCallback_SelectDeathType() returned an invalid value: %s. Valid values: ", value);
        for (u64 i = 0; i < 6; ++i)
        {
            char entry[32];
            const char* fmt = (i != 5) ? "\"%s\", " : "\"%s\".\n";
            V_snprintf_14047CBE0(entry, sizeof(entry), fmt, kDeathTypes[i]);
            AppendCapped(msg, entry, sizeof(msg));
        }
        Error_1408DDB70(msg);
        return;
    }
    Error_1408DDB70("first parameter is not a ScriptDamageInfo object");
}
} // namespace ag_u2
