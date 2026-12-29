// Server world, physics, sound, string-table, and script helpers: mod type name
// lookup, client function registration, script-managed entity arrays, ambient
// generic sound hashing, pushed-entity checks, SquirrelRandomInt registration,
// pushable dispatch, bone cache reset, and configstring activation.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2BWorldScript
{
struct CGlobalVarsBase
{
    u8 pad00[0x78];
    u8* m_pEdicts; // +0x78
};

struct CSoundHashEntry
{
    u64 m_hash;
    u32 m_next;
    u32 pad0C;
    u64 pad10;
};

struct CPushedEntry
{
    u8* m_pEntity;
    u8 pad08[0x1a8];
};

static_assert(sizeof(CPushedEntry) == 0x1b0, "CPushedEntry stride");

struct CSqVMHolder
{
    u8 pad00[0x08];
    u8* m_pVM;   // +0x08
    u8 pad10[0x28];
    s32 m_nFlag; // +0x38
};

struct CManagedEntArray;

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" s32 g_regState_1427B6928;
extern "C" u64 g_regCount_1427B6930;
extern "C" CManagedEntArray** g_managedArrays_165C56A00;
extern "C" s32 g_managedArrayCount_165C56A18;
extern "C" u8 g_soundTable_165E58260[];
extern "C" u8* g_pSoundStringTable_14D4ECC20;
extern "C" CSqVMHolder* g_pSqHolder_14D4EA680;
extern "C" u8* g_pStringMgr_14D4EC388;

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 RegisterClientFuncImpl_140E41B30(const char* nameA, const char* nameB, s32 a3, u8 a4, u64 a5);
extern "C" void DestroyArray_140BD59E0(CManagedEntArray* arr);
extern "C" bool PushApply_140D7E370(u8* self, CPushedEntry* entry, void* move, bool flag, void* a5);
extern "C" void RegisterSqFunc_1410987F0(u64 hash, void* fn);
extern "C" void SquirrelRandomInt_140C459D0();
extern "C" void PushableBase_140CF8B70(u8* self, s32 a2, u8* info);
extern "C" void BreakableBase_140D4BE50(u8* self, s32 a2, u8* info);
extern "C" void BaseVfuncCFD140_140CFD140(u8* self, u8* a2, u8* a3, u8* a4, u8 a5, u8 a6, u8 a7, u8 a8);
extern "C" void PostUpdate_140B4A6F0(u8* self);

static FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}
} // namespace AgS2BWorldScript

// @decomp va=0x140c739d0 symbol=GetModTypeName_140C739D0 status=cleaned name=sub_140c739d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* GetModTypeName_140C739D0(u8 type)
{
    switch (type)
    {
    case 1: return "float";
    case 2: return "int";
    case 3: return "enum";
    case 4: return "bool";
    case 5: return "string";
    case 6: return "asset";
    case 7: return "vector";
    case 8: return "weapon_string";
    case 9: return "<special>";
    default: return "";
    }
}

// @decomp va=0x140e43b20 symbol=RegisterClientFunction_140E43B20 status=cleaned name=sub_140e43b20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterClientFunction_140E43B20(const char* name)
{
    using namespace AgS2BWorldScript;
    if (g_regState_1427B6928 < 1)
    {
        Warning_1408DDB70("Can't register '%s' - Haven't called BeginRegisteringFunctions().", name);
        return;
    }
    if (g_regState_1427B6928 > 2)
    {
        Warning_1408DDB70("Can't register '%s' - Already called BeginRegisteringFunctions(). Untyped functions are not supported for level scripts.", name);
        return;
    }
    s32 res = RegisterClientFuncImpl_140E41B30(name, name, 0, 0xff, 0);
    if (res == 2)
    {
        Warning_1408DDB70("Couldn't register '%s' - not enough room left in buffer", name);
        return;
    }
    if (res == 3)
    {
        Warning_1408DDB70("Client function '%s' already registered.", name);
        return;
    }
    if (res == 1)
    {
        Warning_1408DDB70("Client function '%s' name is too long.", name);
        return;
    }
    ++g_regCount_1427B6930;
}

// @decomp va=0x140e475b0 symbol=DestroyScriptManagedEntArray_140E475B0 status=cleaned name=sub_140e475b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyScriptManagedEntArray_140E475B0(s32 index)
{
    using namespace AgS2BWorldScript;
    if (index <= 0 || index >= g_managedArrayCount_165C56A18)
    {
        Warning_1408DDB70("DestroyScriptManagedEntArray: array %d is out of range", index);
        return;
    }
    CManagedEntArray* arr = g_managedArrays_165C56A00[index];
    if (!arr)
    {
        Warning_1408DDB70("DestroyScriptManagedEntArray: array %d does not exist", index);
        return;
    }
    DestroyArray_140BD59E0(arr);
    g_managedArrays_165C56A00[index] = nullptr;
}

// @decomp va=0x140cbdc60 symbol=AmbientGeneric_SetSoundName_140CBDC60 status=cleaned name=sub_140cbdc60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AmbientGeneric_SetSoundName_140CBDC60(u8* self, const char* soundName)
{
    using namespace AgS2BWorldScript;
    if (!soundName || !*soundName)
    {
        Warning_1408DDB70("Empty soundName specified for AmbientGeneric.");
        return;
    }

    u64 hash = 0xcbf29ce484222325ull;
    const char* p = soundName;
    while (*p)
    {
        u8 c = static_cast<u8>(*p);
        if (static_cast<u8>(c - 'A') <= 25)
            c = static_cast<u8>(c + 32);
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ull) ^ c;
        ++p;
    }

    const u32* buckets = reinterpret_cast<const u32*>(g_soundTable_165E58260 + 0x24a310);
    u32 idx = buckets[hash & 0x1fffu];
    for (;;)
    {
        CSoundHashEntry* entry = reinterpret_cast<CSoundHashEntry*>(g_soundTable_165E58260 + (static_cast<u64>(idx) * 3 + 0x82) * 8);
        if (entry->m_hash == hash)
            break;
        idx = entry->m_next;
        if (!idx)
            break;
    }

    void** vtbl = *reinterpret_cast<void***>(g_pSoundStringTable_14D4ECC20);
    u32 id = reinterpret_cast<u32 (*)(u8*, u64)>(vtbl[0x60 / 8])(g_pSoundStringTable_14D4ECC20, hash);
    if (id == 0xffffu)
    {
        vtbl = *reinterpret_cast<void***>(g_pSoundStringTable_14D4ECC20);
        id = reinterpret_cast<u32 (*)(u8*, bool, u64, u32)>(vtbl[0x58 / 8])(g_pSoundStringTable_14D4ECC20, true, hash, 0);
    }
    s32 soundIdx = (id == 0xffffu) ? -1 : static_cast<s32>(id);
    if (soundIdx < 0)
    {
        Warning_1408DDB70("Tried to set soundName %s for the AmbientGeneric, but the sound was not found in the network table.", soundName);
        return;
    }
    NetworkStateChanged_0200(self);
    *reinterpret_cast<s32*>(self + 0xb10) = soundIdx;
}

// @decomp va=0x140d7eb60 symbol=CPhysicsPushedEntities_TryApply_140D7EB60 status=cleaned name=CPhysicsPushedEntities::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPhysicsPushedEntities_TryApply_140D7EB60(u8* self, void* move)
{
    using namespace AgS2BWorldScript;
    s32 i = *reinterpret_cast<s32*>(self + 0x40) - 1;
    *reinterpret_cast<s32*>(self + 0x48) = -1;
    for (; i >= 0; --i)
    {
        CPushedEntry* entry = &(*reinterpret_cast<CPushedEntry**>(self + 0x28))[i];
        if (!PushApply_140D7E370(self, entry, move, false, nullptr))
        {
            *reinterpret_cast<s32*>(self + 0x48) = i;
            return false;
        }
    }
    return true;
}

// @decomp va=0x140c459f0 symbol=RegisterSquirrelRandomInt_140C459F0 status=cleaned name=sub_140c459f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterSquirrelRandomInt_140C459F0()
{
    using namespace AgS2BWorldScript;
    CSqVMHolder* holder = g_pSqHolder_14D4EA680;
    if (holder->m_nFlag == 0)
    {
        const char* name = "SquirrelRandomInt";
        u64 hash = 0;
        for (const char* p = name; *p; ++p)
        {
            hash += static_cast<s8>(*p);
            hash *= 0x401;
            hash ^= (hash >> 6);
        }
        RegisterSqFunc_1410987F0(hash, &SquirrelRandomInt_140C459D0);
    }
    u8* shared = *reinterpret_cast<u8**>(holder->m_pVM + 0x60);
    *reinterpret_cast<void (**)(void)>(shared + 0x4390) = &SquirrelRandomInt_140C459D0;
}

// @decomp va=0x140d4d5b0 symbol=CPushable_Dispatch_140D4D5B0 status=cleaned name=CPushable::vfunc_180 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPushable_Dispatch_140D4D5B0(u8* self, s32 mode, u8* info)
{
    using namespace AgS2BWorldScript;
    u8* ent = *reinterpret_cast<u8**>(info + (mode == 0 ? 0xc0 : 0xb8));
    if (reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
        PushableBase_140CF8B70(self, mode, info);
    else
        BreakableBase_140D4BE50(self, mode, info);
}

// @decomp va=0x140cc7490 symbol=ResetBoneCacheAndUpdate_140CC7490 status=cleaned name=shared_vfunc_cc7490 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetBoneCacheAndUpdate_140CC7490(
    u8* self,
    u8* a2,
    u8* a3,
    u8* a4,
    u8 a5,
    u8 a6,
    u8 a7,
    u8 a8)
{
    using namespace AgS2BWorldScript;
    BaseVfuncCFD140_140CFD140(self, a2, a3, a4, a5, a6, a7, a8);
    u8* obj = *reinterpret_cast<u8**>(self + 0xce8);
    if (obj)
    {
        for (s32 i = 0; static_cast<s64>(i) < *reinterpret_cast<s64*>(obj + 0x1500); ++i)
            *reinterpret_cast<s32*>(obj + 0x12c + static_cast<s64>(i) * 0x1c0) = -9999;
    }
    PostUpdate_140B4A6F0(self);
}

// @decomp va=0x140c94e00 symbol=CommitStringAAndSetFlag_140C94E00 status=cleaned name=sub_140c94e00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CommitStringAAndSetFlag_140C94E00(u8* self)
{
    using namespace AgS2BWorldScript;
    void** vtbl = *reinterpret_cast<void***>(g_pStringMgr_14D4EC388);
    reinterpret_cast<void (*)(u8*, u32, const char*)>(vtbl[0xd8 / 8])(
        g_pStringMgr_14D4EC388,
        *reinterpret_cast<u32*>(self + 0xb10),
        "a");
    u32 flags = *reinterpret_cast<u32*>(self + 0x5b4);
    u32 next = flags | 1u;
    if (flags != next)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<u32*>(self + 0x5b4) = next;
    }
}
