// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast

// Client animation entity helpers: bodygroups, cast names, mask bits, highlights, and offhand queries.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <cstddef>

namespace BodyGroupAccess
{

struct BodyModelEntry
{
    u8  pad00[0x40];
    s32 m_nNameOff;          // +0x40
    u8  pad44[0x04];
    s32 m_nNumMeshes;        // +0x48
    u8  pad4C[0x3C];
};
static_assert(sizeof(BodyModelEntry) == 0x88, "BodyModelEntry");

struct BodyGroupInfo
{
    s32 m_nNameOff;          // +0x00
    s32 m_nNumModels;        // +0x04
    s32 m_nBase;             // +0x08
    s32 m_nModelIdxOff;      // +0x0C
};

struct StudioHdrBG
{
    u8  pad00[0xEC];
    s32 m_nNumBodyParts;     // +0xEC
    s32 m_nBodyPartIndex;    // +0xF0
};

struct ModelWrapBG
{
    u8           pad00[0x08];
    StudioHdrBG* m_pStudio;  // +0x08
};

struct BodyGroupEnt
{
    u8           pad000[0x10];
    u8           m_iface10[0x510];
    u8           m_bReady520; // +0x520
    u8           pad521[0x92F];
    s32          m_nBody;     // +0xE50
    u8           padE54[0x28C];
    ModelWrapBG* m_pWrap;     // +0x10E0
};

extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern void InitModel_1407CA870(void* self);
    extern bool CheckBodyGroupIdx_1407CA9F0(ModelWrapBG* wrap, s32 group, s32 idx);
    extern void SetBodyGroup_1407CAC60(BodyGroupEnt* self, s32 group, s32 val);
    extern s32 FindBodyPart_140B41B90(ModelWrapBG* wrap, s32 group, const char* name);
    extern const char* GetEntClassname_1407DC230(void* self);
}

// @decomp va=0x1407ca9f0 symbol=CheckBodyGroupIdx_1407CA9F0 status=cleaned name=CheckBodyGroupIdx subsys=animation
extern "C" DECOMP_NOINLINE bool CheckBodyGroupIdx_1407CA9F0(ModelWrapBG* wrap, int group, int index)
{
    StudioHdrBG* header = wrap->m_pStudio;
    const s64 groupIndex = group;
    if (index >= 0)
    {
        const auto* groups = reinterpret_cast<const BodyGroupInfo*>(reinterpret_cast<const byte*>(header) + header->m_nBodyPartIndex);
        if (index < groups[group].m_nNumModels)
            return true;
    }
    u64 offset;
    _addcarry_u64(0, header->m_nBodyPartIndex, groupIndex * sizeof(BodyGroupInfo), &offset);
    const u64 base = reinterpret_cast<u64>(header);
    const s64 nameOffset = *reinterpret_cast<const s32*>(base + offset);
    u64 entry;
    _addcarry_u64(0, base, offset, &entry);
    const char* name = reinterpret_cast<const char*>(entry) + nameOffset;
    _ReadBarrier();
    const s32 count = *reinterpret_cast<const s32*>(base + offset + offsetof(BodyGroupInfo, m_nNumModels));
    Warning_1408DDB70("Model index for group %i (\"%s\") must be in [0, %i)", group, name, count);
    return false;
}

static FORCEINLINE ModelWrapBG* EnsureModel(BodyGroupEnt* self)
{
    if (!self->m_pWrap)
    {
        using GetMdlFn = void* (*)(void*);
        void* pIface = &self->m_iface10;
        if ((*reinterpret_cast<GetMdlFn**>(pIface))[0x58 / 8](pIface))
            InitModel_1407CA870(self);
    }
    return self->m_pWrap;
}

static FORCEINLINE bool CheckClientAnim(BodyGroupEnt* self)
{
    if (!self)
    {
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return self->m_bReady520 != 0;
}

} // namespace BodyGroupAccess

// Validates client entity state and bodygroup index/value before updating the entity's bodygroup.
// @decomp va=0x1407cad00 symbol=C_BaseAnimating_SetBodyGroupChecked status=cleaned name=C_BaseAnimating::SetBodyGroupChecked subsys=animation
extern "C" void C_BaseAnimating_SetBodyGroupChecked(BodyGroupAccess::BodyGroupEnt* self, s32 group, s32 val)
{
    using namespace BodyGroupAccess;
    if (!CheckClientAnim(self))
    {
        Warning_1408DDB70("Client trying to change server entity - C_BaseAnimating::ScriptSetBodygroup( %d, %d ) on %s.\n", group, val, GetEntClassname_1407DC230(self));
        return;
    }
    ModelWrapBG* wrap = EnsureModel(self);
    if (group >= 0 && group < wrap->m_pStudio->m_nNumBodyParts)
    {
        if (CheckBodyGroupIdx_1407CA9F0(wrap, group, val))
            SetBodyGroup_1407CAC60(self, group, val);
        return;
    }
    Warning_1408DDB70("Body group index must be in [0, %i)", wrap->m_pStudio->m_nNumBodyParts);
}

// Looks up a body part model by name within the given bodygroup and applies it if valid.
// @decomp va=0x1407cadf0 symbol=C_BaseAnimating_SetBodyGroupByName status=cleaned name=C_BaseAnimating::SetBodyGroupByName subsys=animation
extern "C" void C_BaseAnimating_SetBodyGroupByName(BodyGroupAccess::BodyGroupEnt* self, s32 group, const char* name)
{
    using namespace BodyGroupAccess;
    if (!CheckClientAnim(self))
    {
        Warning_1408DDB70("Client trying to change server entity - C_BaseAnimating::ScriptSetBodygroup( %d, \"%s\" ) on %s.\n", group, name, GetEntClassname_1407DC230(self));
        return;
    }
    ModelWrapBG* wrap = EnsureModel(self);
    if (group >= 0 && group < wrap->m_pStudio->m_nNumBodyParts)
    {
        StudioHdrBG* hdr = wrap->m_pStudio;
        s32 idx = FindBodyPart_140B41B90(wrap, group, name);
        if (idx < 0)
        {
            BodyGroupInfo* part = reinterpret_cast<BodyGroupInfo*>(
                reinterpret_cast<u8*>(hdr) + hdr->m_nBodyPartIndex) + group;
            Warning_1408DDB70("Body part \"%s\" does not exist in bodygroup %i (\"%s\")",
                name, group, reinterpret_cast<const char*>(part) + part->m_nNameOff);
            return;
        }
        SetBodyGroup_1407CAC60(self, group, idx);
        return;
    }
    Warning_1408DDB70("Body group index must be in [0, %i)", wrap->m_pStudio->m_nNumBodyParts);
}

namespace EntityAnimHelpers
{

struct GlobalVars
{
    u8  pad00[0x10];
    s32 m_nTick;             // +0x10
};

struct ClassFlagTable
{
    u8  pad00[0x40];
    u32 m_flags[1024];       // +0x40
};

struct RenderFlagsEnt
{
    void* m_pVtbl;           // +0x00
    u8    pad08[0x3E4];
    u32   m_fEffects;        // +0x3EC
    u8    pad3F0[0xE8];
    s32   m_nClassIdx;       // +0x4D8
    u8    pad4DC[0x2D0];
    s32   m_nTick;           // +0x7AC
};

struct BodyModelEntry
{
    u8  pad00[0x40];
    s32 m_nNameOff;          // +0x40
    u8  pad44[0x44];
};
static_assert(sizeof(BodyModelEntry) == 0x88, "BodyModelEntry");

struct BodyGroupInfo
{
    s32 m_nNameOff;          // +0x00
    s32 m_nNumModels;        // +0x04
    s32 m_nBase;             // +0x08
    s32 m_nModelIdxOff;      // +0x0C
};

struct StudioHdrBG
{
    u8  pad00[0xEC];
    s32 m_nNumBodyParts;     // +0xEC
    s32 m_nBodyPartIndex;    // +0xF0
};

struct ModelWrapBG
{
    u8           pad00[0x08];
    StudioHdrBG* m_pStudio;  // +0x08
};

struct BodyGroupEnt
{
    u8           pad000[0x10];
    u8           m_iface10[0xE40];
    s32          m_nBody;    // +0xE50
    u8           padE54[0x28C];
    ModelWrapBG* m_pWrap;    // +0x10E0
};

struct BitMaskEntity
{
    u8  pad000[0x2EC];
    s32 m_nTick;             // +0x2EC
    u8  pad2F0[0x24];
    u32 m_nMask;             // +0x314
};

struct CastEntity
{
    u8    pad000[0xAA0];
    void* m_pAA0;            // +0xAA0
};

struct SlotEntry101
{
    u8   m_bUsed;            // +0x00
    char m_szA[0x80];        // +0x01
    char m_szB[0x80];        // +0x81
};
static_assert(sizeof(SlotEntry101) == 0x101, "SlotEntry101");

extern "C"
{
    extern GlobalVars* g_pGlobals_14171F448;
    extern ClassFlagTable* g_pClassFlags_141720698;
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern void ClearSlotA_1407C0BE0(void* self, s32 i);
    extern void ClearSlotB_1407C1360(void* self, s32 i);
    extern void InitModel_1407CA870(void* self);
    extern const char g_szEmpty_141324120[];

    extern void* g_RttiSrc_142888A58;
    extern void* g_RttiDst_142888D08;
    extern void* g_szDefault_141324120;
    extern void* DynamicCast_14119FA5C(void* p, s32 vfdelta, void* srcType, void* dstType, s32 isRef);

    extern SlotEntry101 g_SlotTable_16859B610[];
    extern void* g_pFS_14D413E20;
    extern void* g_pPrecache_14D414768;
    extern void SafeStrncpy_1401F9C10(char* dst, const char* src, s64 size);

    extern s32 Strcmp_1411C3A50(const char* a, const char* b);
    extern char g_KeyValBuf_16A2D5050[0x100];
    extern const char* GetEntClassname_1407DC230(void* self);
}

} // namespace EntityAnimHelpers

// Dynamically casts pObj and returns its string pointer at +0xAA0, or the empty default string on failure.
// @decomp va=0x1407fa250 symbol=Entity_GetCastName status=cleaned name=Entity_GetCastName subsys=animation
extern "C" void* Entity_GetCastName(void* pObj)
{
    using namespace EntityAnimHelpers;
    CastEntity* ent = static_cast<CastEntity*>(
        DynamicCast_14119FA5C(pObj, 0, &g_RttiSrc_142888A58, &g_RttiDst_142888D08, 0));
    if (!ent)
    {
        Warning_1408DDB70("The given entity is not a particle system.\n");
        return &g_szDefault_141324120;
    }
    if (ent->m_pAA0)
        return ent->m_pAA0;
    return &g_szDefault_141324120;
}

// Clears a bit in the entity's mask field (+0x314) and stamps the current tick (+0x2EC).
// @decomp va=0x1407d5720 symbol=C_BaseEntity_ClearMaskBit status=cleaned name=C_BaseEntity::ClearMaskBit subsys=animation
extern "C" void C_BaseEntity_ClearMaskBit(EntityAnimHelpers::BitMaskEntity* self, s32 bit)
{
    using namespace EntityAnimHelpers;
    if (static_cast<u32>(bit) <= 0x80u)
    {
        self->m_nMask &= ~(1 << bit);
        self->m_nTick = g_pGlobals_14171F448->m_nTick;
        return;
    }
    Warning_1408DDB70("Team number must be between 0 and %i\n", 0x80);
}

// Sets a bit in the entity's mask field (+0x314) and stamps the current tick (+0x2EC).
// @decomp va=0x1407d56e0 symbol=C_BaseEntity_SetMaskBit status=cleaned name=C_BaseEntity::SetMaskBit subsys=animation
extern "C" void C_BaseEntity_SetMaskBit(EntityAnimHelpers::BitMaskEntity* self, s32 bit)
{
    using namespace EntityAnimHelpers;
    if (static_cast<u32>(bit) <= 0x80u)
    {
        self->m_nMask |= (1 << bit);
        self->m_nTick = g_pGlobals_14171F448->m_nTick;
        return;
    }
    Warning_1408DDB70("Team number must be between 0 and %i\n", 0x80);
}

// Ensures the studio model wrapper is initialized and returns the model count for the given bodygroup index.
// @decomp va=0x1407caa50 symbol=C_BaseAnimating_GetBodyGroupCount status=cleaned name=C_BaseAnimating::GetBodyGroupCount subsys=animation
extern "C" s32 C_BaseAnimating_GetBodyGroupCount(EntityAnimHelpers::BodyGroupEnt* self, s32 group)
{
    using namespace EntityAnimHelpers;
    if (!self->m_pWrap)
    {
        using GetMdlFn = void* (*)(void*);
        void* pIface = &self->m_iface10;
        if ((*reinterpret_cast<GetMdlFn**>(pIface))[0x58 / 8](pIface))
            InitModel_1407CA870(self);
    }
    ModelWrapBG* wrap = self->m_pWrap;
    if (group >= 0 && group < wrap->m_pStudio->m_nNumBodyParts)
    {
        BodyGroupInfo* part = reinterpret_cast<BodyGroupInfo*>(
            reinterpret_cast<u8*>(wrap->m_pStudio) + wrap->m_pStudio->m_nBodyPartIndex) + group;
        return part->m_nNumModels;
    }
    Warning_1408DDB70("Body group index must be in [0, %i)", wrap->m_pStudio->m_nNumBodyParts);
    return -1;
}

// Registers a file/precache pair in the 32-entry global slot table after verifying the first file exists.
// @decomp va=0x1407ecb90 symbol=Precache_RegisterSlotEntry status=cleaned name=Precache_RegisterSlotEntry subsys=animation
extern "C" void Precache_RegisterSlotEntry(s32 idx, const char* szA, const char* szB)
{
    using namespace EntityAnimHelpers;
    if (static_cast<u32>(idx) <= 0x1Fu)
    {
        SlotEntry101* entry = &g_SlotTable_16859B610[idx];
        if (entry->m_bUsed)
        {
            Warning_1408DDB70("Type #%d already initialized.\n", idx);
            return;
        }
        if (szA[0])
        {
            using CheckFn = s32 (*)(void*, const char*);
            if (!(*reinterpret_cast<CheckFn**>(g_pFS_14D413E20))[0x10 / 8](g_pFS_14D413E20, szA))
            {
                Warning_1408DDB70("Couldn't precache model '%s'.\n", szA);
                return;
            }
            SafeStrncpy_1401F9C10(entry->m_szA, szA, 0x80);
        }
        if (szB[0])
        {
            using LoadFn = void (*)(void*, s32, const char*, s32, void*);
            (*reinterpret_cast<LoadFn**>(g_pPrecache_14D414768))[0x40 / 8](g_pPrecache_14D414768, 0, szB, -1, nullptr);
            SafeStrncpy_1401F9C10(entry->m_szB, szB, 0x80);
        }
        entry->m_bUsed = 1;
        return;
    }
    Warning_1408DDB70("Invalid pickup type index.\n");
}

// Reads a keyvalue string into a shared static buffer, rejecting protected keys (model, texture, effect_name).
// @decomp va=0x1407d6410 symbol=C_BaseEntity_GetKeyValueString status=cleaned name=C_BaseEntity::GetKeyValueString subsys=animation
extern "C" const char* C_BaseEntity_GetKeyValueString(void* self, const char* key)
{
    using namespace EntityAnimHelpers;
    if (strcmp(key, "model") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForModelKey()\" instead of \"= kv.model\"\n");
        return g_szEmpty_141324120;
    }
    if (strcmp(key, "texture") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForTextureKey()\" instead of \"= kv.texture\"\n");
        return g_szEmpty_141324120;
    }
    if (Strcmp_1411C3A50(key, "effect_name") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForEffectNameKey()\" instead of \"= kv.effect_name\"\n");
        return g_szEmpty_141324120;
    }
    using GetKVFn = bool (*)(void*, const char*, char*, s32);
    if ((*reinterpret_cast<GetKVFn**>(self))[0xF0 / 8](self, key, g_KeyValBuf_16A2D5050, 0x100))
        return g_KeyValBuf_16A2D5050;
    Warning_1408DDB70("Entity %s does not contain kv.%s\n", GetEntClassname_1407DC230(self), key);
    return g_szEmpty_141324120;
}

namespace HighlightContext
{

struct GlobalVars
{
    u8  pad00[0x10];
    s32 m_nTick;             // +0x10
};

struct HighlightEnt
{
    u8  pad000[0x2D0];
    u64 m_vec2D0[3];         // +0x2D0
    u32 pad2E8;              // +0x2E8
    u32 m_nTick2EC;          // +0x2EC
    u8  pad2F0[0x20];
    s32 m_nContextID;        // +0x310
    u8  pad314[0x08];
    s32 m_nState31C;         // +0x31C
    u8  pad320[0x04];
    u8  m_data324[0x1C];     // +0x324
    u8  m_lock340[0x40];     // +0x340
    u8  m_bFlag380;          // +0x380
};

extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern void (*__imp_LockA_141296960)(void* lock);
    extern void (*__imp_UnlockA_141296968)(void* lock);
    extern void ResetHighlightData_1408AD630(void* data);
    extern GlobalVars* g_pGlobals_14171F448;
}

} // namespace HighlightContext

// Validates and updates an entity's highlight context ID ([-1, 7]), resetting highlight state under lock.
// @decomp va=0x1407d5150 symbol=C_BaseEntity_SetHighlightContextID status=cleaned name=C_BaseEntity::SetHighlightContextID subsys=animation
extern "C" void C_BaseEntity_SetHighlightContextID(HighlightContext::HighlightEnt* self, s32 ctxId)
{
    using namespace HighlightContext;
    if (static_cast<u32>(ctxId + 1) <= 8u)
    {
        if (self->m_nContextID != ctxId)
        {
            self->m_nContextID = ctxId;
            self->m_nState31C = 0;
            self->m_bFlag380 = 0;
            __imp_LockA_141296960(self->m_lock340);
            ResetHighlightData_1408AD630(self->m_data324);
            __imp_UnlockA_141296968(self->m_lock340);
            self->m_nTick2EC = g_pGlobals_14171F448->m_nTick;
            self->m_vec2D0[0] = 0;
            self->m_vec2D0[1] = 0;
            self->m_vec2D0[2] = 0;
        }
        return;
    }
    Warning_1408DDB70("Highlight: context ID should be >= -1 and < %d. Actual value is %d.\n", 8, ctxId);
}

namespace OffhandWeaponAccess
{

struct HandleEntry
{
    void* m_pEnt;            // +0x00
    u32   m_nSerial;         // +0x08
    u8    pad0C[0x14];
};

struct GadgetEnt
{
    u8  pad000[0x16DC];
    u32 m_hOffhand[6];       // +0x16DC
};

extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern HandleEntry g_EntityList_141F33F58[];
}

static FORCEINLINE void* ResolveEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    HandleEntry* e = &g_EntityList_141F33F58[static_cast<u16>(h)];
    if (e->m_nSerial != (h >> 16))
        return nullptr;
    return e->m_pEnt;
}

} // namespace OffhandWeaponAccess

// Resolves and returns the entity pointer for an offhand weapon slot in [0, 5], or nullptr if invalid.
// @decomp va=0x1407d0510 symbol=C_BaseEntity_GetOffhandWeapon status=cleaned name=C_BaseEntity::GetOffhandWeapon subsys=animation
extern "C" void* C_BaseEntity_GetOffhandWeapon(OffhandWeaponAccess::GadgetEnt* self, s32 idx)
{
    using namespace OffhandWeaponAccess;
    if (idx >= 0 && idx <= 5)
    {
        if (static_cast<u32>(idx) < 6u)
            return ResolveEnt(self->m_hOffhand[idx]);
        return nullptr;
    }
    Warning_1408DDB70("GetOffhandWeapon(): Invalid offhand index [%d].  Range is [0, %d]", idx, 5);
    return nullptr;
}

namespace EntityNameAccess
{

struct ModelSub
{
    u8  pad00[0x0C];
    s32 m_nNameOff;          // +0x0C
};

struct ModelWrap
{
    u8        pad00[0x08];
    ModelSub* m_pSub;        // +0x08
};

struct NameEnt
{
    void**      m_pVtbl;     // +0x00
    u8          pad08[0x28];
    const char* m_szName30;  // +0x30
};

extern "C" ModelWrap* GetModelWrap_1405A7500(void* anim);

} // namespace EntityNameAccess

// Returns the entity's explicit name (+0x30) if non-empty, otherwise its studio model name string.
// @decomp va=0x1407dbd40 symbol=C_BaseEntity_GetEntityOrModelName status=cleaned name=C_BaseEntity::GetEntityOrModelName subsys=animation
extern "C" const char* C_BaseEntity_GetEntityOrModelName(EntityNameAccess::NameEnt* self)
{
    using namespace EntityNameAccess;
    if (self->m_szName30 && self->m_szName30[0])
        return self->m_szName30;
    using GetAnimFn = void* (*)(NameEnt*);
    void* anim = reinterpret_cast<GetAnimFn>(self->m_pVtbl[0x110 / 8])(self);
    if (!anim || !GetModelWrap_1405A7500(anim))
        return nullptr;
    ModelSub* sub = GetModelWrap_1405A7500(anim)->m_pSub;
    if (sub->m_nNameOff == 0)
        return nullptr;
    return reinterpret_cast<const char*>(sub) + sub->m_nNameOff;
}
