// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <string.h>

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
