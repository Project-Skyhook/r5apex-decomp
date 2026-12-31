// @decomp-flags /GA
// @decomp-remove-flags /GT
// Squirrel script class binding registration for CProjectile.
#include <intrin.h>
#include "tier0/platform.h"

namespace ProjServerScript
{
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};
extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void Reserve_140317430(void* vec, s64 cap);
extern "C" void Grow_1401E9C50(void* vec, s64 num);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct Arguments
{
    int* memory;
    s64  capacity;
    s64  growth;
    s32  count;
    s32  pad;
    FORCEINLINE void SetCount(s64 n) { growth = 1; Reserve(n); }
    void Reserve(s64 n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = count;
        s64 num = (s64)(elem + 1) - capacity;
        if (num > 0) Grow(num);
        count++;
        memory[elem] = v;
    }
};
inline void Arguments::Reserve(s64 n) { Reserve_140317430(this, n); }
inline void Arguments::Grow(s64 num) { Grow_1401E9C50(this, num); }

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    u8          flags;
    u8          optional;
    u8          pad_2a[2];
    s32         paramCount;
    u64         signature;
    s32         code;
    s32         type;
    Arguments   args;
    void (*callback)();

    FORCEINLINE Entry()
    {
        args.memory = nullptr;
        args.capacity = 0;
        args.growth = 0;
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = 0;
        code = 0;
    }
};
static_assert(sizeof(Entry) == 0x68, "Entry size");
}

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ProjServerScript
{
template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
            }
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }

    template<bool growFirst, bool useOffset = false>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        if (useOffset)
            new ((void*)((s64)m_pMemory + (u64)idx * sizeof(T))) T();
        else
            new (&m_pMemory[idx]) T();
        return idx;
    }

    template<bool growFirst>
    FORCEINLINE void EnsureCapacitySwapMid(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                {
                    s64 t = (s64)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)nNew));
                    nNew = (t + nAllocationRequested) / 2;
                }
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst, bool useOffset = false>
    FORCEINLINE s32 AddToTailSwapMid()
    {
        s32 idx = m_nSize;
        s64 nAllocationRequested = (s64)(m_nSize + 1);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacitySwapMid<growFirst>(nAllocationRequested);
        m_nSize += 1;
        if (useOffset)
            new ((void*)((s64)m_pMemory + (u64)idx * sizeof(T))) T();
        else
            new (&m_pMemory[idx]) T();
        return idx;
    }
};

struct Descriptor
{
    const char* name;
    const char* native;
    const char* description;
    void* parent;
    CUtlVector<Entry> methods;
    CUtlVector<Entry> manualMethods;
    u8 pad[0x10];
    void* next;
};

extern "C" bool g_bProjServerRegistered_16A356084;
extern "C" Descriptor g_Desc_1427D11C0;
extern "C" Descriptor g_Desc_1423A2C40;
extern "C" Descriptor g_Desc_1423A31D8;
extern "C" void RegisterDescriptor_1410987F0(u64 hash, Descriptor* desc);
extern "C" int Append_140697E40(CUtlVector<Entry>* vec);
extern "C" void Fn_140FDFC40();
extern "C" void Fn_140FDFC90();
extern "C" void Fn_140FDFCE0();
extern "C" void Fn_140FDFD30();
extern "C" void Fn_140FDFD80();
extern "C" void Fn_140FDFDD0();
extern "C" void Fn_140FDFE20();
extern "C" void Fn_140FE2160();
extern "C" void Fn_140FE21D0();
extern "C" void Fn_140FE2240();
extern "C" void Fn_140FE22F0();
extern "C" void Fn_140FE2360();
extern "C" void Fn_140FE23D0();
extern "C" void Fn_140FE2460();
extern "C" void Fn_140FE2510();
extern "C" void Fn_140FE2580();
extern "C" void Fn_140FE2640();
extern "C" void Fn_140FE2690();
extern "C" void Fn_140FE26F0();
extern "C" void Fn_140FE27B0();
extern "C" void Fn_140FE2860();
extern "C" void Fn_140FE29E0();
extern "C" void Fn_140FE2AA0();
extern "C" void Fn_140FE2B50();
extern "C" void Fn_140FE2C00();
extern "C" void Fn_140FE2C90();
extern "C" void Fn_140FE2D50();
extern "C" void Fn_140FE2E00();
extern "C" void Fn_140FE2EA0();
extern "C" void Fn_140FE3010();
extern "C" void Fn_140FE3070();
extern "C" void Fn_140FE30D0();
}

// @decomp va=0x140fa6c50 symbol=Script_RegisterServerProjectileClassFuncs status=cleaned name=Script_RegisterServerProjectileClassFuncs subsys=server_and_world
extern "C" void Script_RegisterServerProjectileClassFuncs()
{
    using namespace ProjServerScript;
    if (g_bProjServerRegistered_16A356084)
        return;
    g_bProjServerRegistered_16A356084 = true;
    Descriptor& desc = g_Desc_1427D11C0;
    desc.description = "Projectile";
    desc.name = "CProjectile";
    desc.native = "CProjectile";
    desc.parent = &g_Desc_1423A2C40;
    desc.next = &g_Desc_1423A31D8;

    u64 hash = 0;
    for (const char* p = "CProjectile"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    {
        s32 i = desc.manualMethods.AddToTail<true, false>();
        Entry& e = desc.manualMethods.m_pMemory[i];
        e.help = "Get an array of mods active on the weapon that shot this projectile.";
        e.returnType = "array< string >";
        e.params = "";
        e.name = "ProjectileGetMods";
        e.native = "ProjectileGetMods_Script";
        e.flags = 0;
        e.paramCount = 0;
        e.callback = Fn_140FDFC40;
    }
    {
        s32 i = desc.methods.AddToTail<false, false>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets the weapon classname that fired this projectile.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "ProjectileGetWeaponClassName";
        e.native = "ProjectileGetWeaponClassName_Script";
        e.paramCount = 0;
        e.type = 34;
        e.callback = Fn_140FE30D0;
    }
    {
        s32 i = desc.methods.AddToTail<false, false>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets whether the projectile has been refired from the vortex; affects which script is run.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetVortexRefired";
        e.native = "SetVortexRefired";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(6);
        e.callback = Fn_140FE3070;
    }
    {
        s32 i = desc.methods.AddToTail<true, false>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set whether projectile should do damage to alive entities only";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "DamageAliveOnly";
        e.native = "DamageAliveOnly";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(6);
        e.callback = Fn_140FE3010;
    }
    {
        s32 i = desc.methods.AddToTail<true, true>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Resolves a string key to its value in this weapons info file.";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "ProjectileGetWeaponInfoFileKeyField";
        e.native = "Script_ProjectileGetWeaponInfoFileKeyField";
        e.paramCount = 0;
        e.type = 36;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_140FE2EA0;
    }
    {
        s32 i = desc.methods.AddToTailSwapMid<false, true>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Resolves a string key to its asset in this weapons info file.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = "asset";
        e.params = "string";
        e.name = "ProjectileGetWeaponInfoFileKeyFieldAsset";
        e.native = "ProjectileGetWeaponInfoFileKeyFieldAsset";
        e.paramCount = 0;
        e.type = 41;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_140FE2E00;
    }
    {
        s32 i = desc.methods.AddToTail<false, true>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets a weapons charge level returns 0 if not a charge weapon or has 0 charge";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "ProjectileGetWeaponChargeLevel";
        e.native = "ProjectileGetWeaponChargeLevel";
        e.paramCount = 0;
        e.type = 5;
        e.callback = Fn_140FE2D50;
    }
    {
        s32 i = desc.methods.AddToTail<true, true>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Get the damage amount this projectile's weapon should do to a titan that the player is rodeoing.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "ProjectileGetRodeoDamage";
        e.native = "ProjectileGetRodeoDamage_Script";
        e.paramCount = 0;
        e.type = 5;
        e.callback = Fn_140FE2C90;
    }
    {
        s32 i = desc.methods.AddToTail<true, false>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Force projectile to act as if the 'adjust_to_gun_barrel' weapon setting had been set to false.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "ForceAdjustToGunBarrelDisabled";
        e.native = "ForceAdjustToGunBarrelDisabled_Script";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(6);
        e.callback = Fn_140FE2C00;
    }
    {
        s32 i = desc.methods.AddToTail<true, false>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Returns the time the projectile was created by the player";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetProjectileCreationTime";
        e.native = "GetProjectileCreationTime";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_140FE2B50;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Return the time the projectile was created on the server";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetProjectileCreationTimeServer";
        e.native = "GetProjectileCreationTimeServer";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_140FE2AA0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Specify which of the weapon's \"projectile_trail_effect_#\" settings this projectile should use.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetProjectilTrailEffectIndex";
        e.native = "SetProjectilTrailEffectIndex_Script";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(5);
        e.callback = Fn_140FE29E0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets how long the projectile is alive for 0 is infinite or until it collides";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetProjectileLifetime";
        e.native = "SetProjectileLifetime_Script";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_140FE2860;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets how far the projectile can travel for 0 is infinite or until it collides";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetProjectileDestructionDistance";
        e.native = "SetProjectileDestructionDistance_Script";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_140FE27B0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets how long before the lifetime of the projectile is up.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetTimeToProjectileDeath";
        e.native = "GetTimeToProjectileDeath_Script";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_140FE26F0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets whether or not this projectile allows headshots";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetProjectileAllowHeadShots";
        e.native = "Script_GetAllowHeadShots";
        e.paramCount = 0;
        e.type = 6;
        e.callback = Fn_140FE2690;
    }
    {
        s32 i = Append_140697E40(&desc.manualMethods);
        Entry& e = desc.manualMethods.m_pMemory[i];
        e.help = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.returnType = "int";
        e.params = "int eWeaponVar";
        e.name = "GetProjectileWeaponSettingInt";
        e.native = "Script_GetProjectileWeaponSettingInt";
        e.flags = 0;
        e.paramCount = 0;
        e.callback = Fn_140FDFC90;
    }
    {
        s32 i = Append_140697E40(&desc.manualMethods);
        Entry& e = desc.manualMethods.m_pMemory[i];
        e.help = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.returnType = "float";
        e.params = "int eWeaponVar";
        e.name = "GetProjectileWeaponSettingFloat";
        e.native = "Script_GetProjectileWeaponSettingFloat";
        e.flags = 0;
        e.paramCount = 0;
        e.callback = Fn_140FDFCE0;
    }
    {
        s32 i = Append_140697E40(&desc.manualMethods);
        Entry& e = desc.manualMethods.m_pMemory[i];
        e.help = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.returnType = "bool";
        e.params = "int eWeaponVar";
        e.name = "GetProjectileWeaponSettingBool";
        e.native = "Script_GetProjectileWeaponSettingBool";
        e.flags = 0;
        e.paramCount = 0;
        e.callback = Fn_140FDFD30;
    }
    {
        s32 i = Append_140697E40(&desc.manualMethods);
        Entry& e = desc.manualMethods.m_pMemory[i];
        e.help = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.returnType = "vector";
        e.params = "int eWeaponVar";
        e.name = "GetProjectileWeaponSettingVector";
        e.native = "Script_GetProjectileWeaponSettingVector";
        e.flags = 0;
        e.paramCount = 0;
        e.callback = Fn_140FDFD80;
    }
    {
        s32 i = Append_140697E40(&desc.manualMethods);
        Entry& e = desc.manualMethods.m_pMemory[i];
        e.help = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.returnType = "string";
        e.params = "int eWeaponVar";
        e.name = "GetProjectileWeaponSettingString";
        e.native = "Script_GetProjectileWeaponSettingString";
        e.flags = 0;
        e.paramCount = 0;
        e.callback = Fn_140FDFDD0;
    }
    {
        s32 i = Append_140697E40(&desc.manualMethods);
        Entry& e = desc.manualMethods.m_pMemory[i];
        e.help = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.returnType = "asset";
        e.params = "int eWeaponVar";
        e.name = "GetProjectileWeaponSettingAsset";
        e.native = "Script_GetProjectileWeaponSettingAsset";
        e.flags = 0;
        e.paramCount = 0;
        e.callback = Fn_140FDFE20;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = "void";
        e.params = "";
        e.name = "SetReducedEffects";
        e.native = "Script_SetReducedEffects";
        e.paramCount = 0;
        e.type = 0;
        e.callback = Fn_140FE2640;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set the impact FX table to use for collisions.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetImpactEffectTable";
        e.native = "SetImpactEffectTable_Script";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(5);
        e.callback = Fn_140FE2580;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set projectile's speed";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetProjectileSpeed";
        e.native = "SetProjectileSpeed";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_140FE2510;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Get projectile's speed";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetProjectileSpeed";
        e.native = "GetProjectileSpeed";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_140FE2460;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Returns reference to the weapon that fired this projectile";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetWeaponSource";
        e.native = "GetWeaponSource";
        e.paramCount = 0;
        e.type = 13;
        e.callback = Fn_140FE23D0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = "void";
        e.params = "float damage";
        e.name = "SetProjectileImpactDamageOverride";
        e.native = "Script_SetProjectileImpactDamageOverride";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_140FE2360;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set the weapon classname that this projectile will report.";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetWeaponClassName";
        e.native = "SetWeaponClassName_Script";
        e.paramCount = 0;
        e.type = 6;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_140FE22F0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Get the damagesourceID set on this projectile.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "ProjectileGetDamageSourceID";
        e.native = "ProjectileGetDamageSourceID_Script";
        e.paramCount = 0;
        e.type = 5;
        e.callback = Fn_140FE2240;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set the damagesourceID set on this projectile.";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "ProjectileSetDamageSourceID";
        e.native = "ProjectileSetDamageSourceID_Script";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(5);
        e.callback = Fn_140FE21D0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Given (string), returns true if mod is active on this weapon.";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "HasWeaponMod";
        e.native = "HasMod_Script";
        e.paramCount = 0;
        e.type = 6;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_140FE2160;
    }
}
