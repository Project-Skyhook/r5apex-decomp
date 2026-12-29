// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// Studio animation, sequence timing, collision, and entity keyvalue helpers
// ============================================================================

struct IBoneRenderable
{
    virtual void S00() = 0;
    virtual void VFunc08() = 0;                       // +0x08 (slot 1)
    virtual void S02() = 0; virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0;
    virtual void S06() = 0; virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
    virtual void S0A() = 0;
    virtual void* GetModel() = 0;                     // +0x58 (slot 11)
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0;
    virtual void VFuncD0() = 0;                       // +0xD0 (slot 26)
};

struct IBonePhysObject
{
    virtual void S00() = 0; virtual void S01() = 0;
    virtual bool IsTriggerEnabled10() = 0;            // +0x10
};

struct CBoneStudioSeqDesc
{
    u8 m_Pad0[0x6C];
    f32 m_flFadeOutTime;                 // +0x6C
    u8 m_Pad70[0x60];
}; // 0xD0

static_assert(sizeof(CBoneStudioSeqDesc) == 0xD0, "size");

struct CBoneVirtualSeqEntry24
{
    u64 m_nPad0;                         // +0x00
    CBoneStudioSeqDesc* m_pSeqDesc;      // +0x08
    u64 m_nPad10;                        // +0x10
}; // 0x18

struct CBoneVirtualModel
{
    u64 m_nPad0;
    CBoneVirtualSeqEntry24* m_pSeqTable; // +0x08
    u8 m_Pad10[0x10];
    s32 m_nNumSeq;                       // +0x20
};

struct CBoneStudioHdrData
{
    u8 m_Pad0[0xC0];
    s32 m_nNumLocalSeq;                  // +0xC0
    s32 m_nLocalSeqIndex;                // +0xC4
};

struct CBoneStudioHdrWrap
{
    u64 m_nPad0;
    CBoneStudioHdrData* m_pStudioHdr;    // +0x08
    CBoneVirtualModel* m_pVirtualModel;  // +0x10
};

struct CBoneCollisionProp
{
    void** m_pVTable;                    // +0x00
    struct CBoneEntity* m_pOuter;        // +0x08
    Vector m_vecMins;                    // +0x10
    Vector m_vecMaxs;                    // +0x1C
    u32 m_nSolidFlags;                   // +0x28
    u8 m_nSolidType;                     // +0x2C
    u8 m_Pad2D[0x17];
    f32 m_flRadius;                      // +0x44
};

struct CBoneGlobals
{
    u8 m_Pad0[0x10];
    s32 m_nTickCount10;                  // +0x10
};

typedef void (*BoneThinkFn)(void*);

struct CBoneEntity
{
    virtual void S000() = 0; virtual void S001() = 0; virtual void S002() = 0; virtual void S003() = 0;
    virtual void S004() = 0; virtual void S005() = 0; virtual void S006() = 0; virtual void S007() = 0;
    virtual const Vector* GetAbsOriginVFunc() = 0;    // +0x40 (slot 8)
    virtual const Vector* GetAbsAnglesVFunc() = 0;    // +0x48 (slot 9)
    virtual void S00A() = 0; virtual void S00B() = 0; virtual void S00C() = 0; virtual void S00D() = 0;
    virtual void S00E() = 0; virtual void S00F() = 0; virtual void S010() = 0; virtual void S011() = 0;
    virtual void S012() = 0; virtual void S013() = 0; virtual void S014() = 0; virtual void S015() = 0;
    virtual void S016() = 0; virtual void S017() = 0; virtual void S018() = 0; virtual void S019() = 0;
    virtual void S01A() = 0; virtual void S01B() = 0; virtual void S01C() = 0;
    virtual bool SetKeyValueE8(const char* pszKey, const char* pszVal) = 0;      // +0xE8 (slot 29 = 0x1D)
    virtual bool GetKeyValueF0(const char* pszKey, char* pBuf, s32 nMaxLen) = 0; // +0xF0 (slot 30 = 0x1E)

    u32 m_nEntIndex08;                   // +0x08
    u32 m_nPad0C;
    void* m_pRenderableVTable;           // +0x10
    u8 m_Pad18[0x48];
    void* m_pCachedPtr60;                // +0x60
    u8 m_Pad68[0x5C];
    u32 m_nFieldC4;                      // +0xC4
    u8 m_PadC8[0x9C];
    Vector m_vecLocalAngles;             // +0x164
    u8 m_Pad170[0x17C];
    s32 m_nField2EC;                     // +0x2EC
    u8 m_Pad2F0[0x24];
    s32 m_nField314;                     // +0x314
    u8 m_Pad318[0x13A];
    u8 m_nMoveType452;                   // +0x452
    u8 m_Pad453[0x05];
    CBoneCollisionProp m_Collision;      // +0x458..+0x49F
    u8 m_Pad4A0[0x38];
    s32 m_nSolidOverride4D8;             // +0x4D8
    u8 m_Pad4DC[0x224];
    BoneThinkFn m_pfnThink700;           // +0x700
    s32 m_nThinkDelta708;                // +0x708
    u8 m_Pad70C[0x6C];
    IBonePhysObject* m_pPhysObj778;      // +0x778
    u8 m_Pad780[0x798];
    s32 m_nFieldF18;                     // +0xF18
    u32 m_nFieldF1C;                     // +0xF1C
    f32 m_flPlaybackRateF20;             // +0xF20
    u8 m_PadF24[0x1BC];
    CBoneStudioHdrWrap* m_pStudioHdr;    // +0x10E0
    u8 m_Pad10E8[0x20];
    void* m_pChildSlots1108[8];          // +0x1108
    s32 m_nChildCount1148;               // +0x1148
    u32 m_nPad114C;
    void* m_pAttachSlots1150[16];        // +0x1150
    s32 m_nAttachCount11D0;              // +0x11D0
    u8 m_Pad11D4[0x8EC];
    u8 m_bViewModelFlag1AC0;             // +0x1AC0
};

static_assert(offsetof(CBoneEntity, m_pCachedPtr60) == 0x60, "off");
static_assert(offsetof(CBoneEntity, m_nFieldC4) == 0xC4, "off");
static_assert(offsetof(CBoneEntity, m_vecLocalAngles) == 0x164, "off");
static_assert(offsetof(CBoneEntity, m_nField2EC) == 0x2EC, "off");
static_assert(offsetof(CBoneEntity, m_nField314) == 0x314, "off");
static_assert(offsetof(CBoneEntity, m_nMoveType452) == 0x452, "off");
static_assert(offsetof(CBoneEntity, m_Collision) == 0x458, "off");
static_assert(offsetof(CBoneEntity, m_nSolidOverride4D8) == 0x4D8, "off");
static_assert(offsetof(CBoneEntity, m_pfnThink700) == 0x700, "off");
static_assert(offsetof(CBoneEntity, m_nThinkDelta708) == 0x708, "off");
static_assert(offsetof(CBoneEntity, m_pPhysObj778) == 0x778, "off");
static_assert(offsetof(CBoneEntity, m_nFieldF18) == 0xF18, "off");
static_assert(offsetof(CBoneEntity, m_nFieldF1C) == 0xF1C, "off");
static_assert(offsetof(CBoneEntity, m_flPlaybackRateF20) == 0xF20, "off");
static_assert(offsetof(CBoneEntity, m_pStudioHdr) == 0x10E0, "off");
static_assert(offsetof(CBoneEntity, m_pChildSlots1108) == 0x1108, "off");
static_assert(offsetof(CBoneEntity, m_nChildCount1148) == 0x1148, "off");
static_assert(offsetof(CBoneEntity, m_pAttachSlots1150) == 0x1150, "off");
static_assert(offsetof(CBoneEntity, m_nAttachCount11D0) == 0x11D0, "off");
static_assert(offsetof(CBoneEntity, m_bViewModelFlag1AC0) == 0x1AC0, "off");

extern "C"
{
    extern Vector g_vecBoneDefaultParticlePos;
    extern const char g_szBoneEmptyStr[];
    extern char g_szBoneModelKVBuf[0x100];
    extern char g_szBoneTextureKVBuf[0x100];
    extern char g_szBoneEffectKVBuf[0x100];
    extern CBoneGlobals* g_pBoneGlobals;
    extern char g_chBoneKVScratch;

    extern void Bone_RaiseError(const char* pFmt, ...);
    extern void Bone_LockStudioHdr(CBoneEntity* pEnt);
    extern u8 Bone_IsSequenceLooping(CBoneStudioHdrWrap* pHdr, s32 nSeq);
    extern f32 Bone_GetSequenceCycleRate(CBoneEntity* pEnt, s32 nSeq);
    extern void Bone_CollisionUpdateBounds(CBoneCollisionProp* pProp);
    extern const char* Bone_GetEntityDebugName(CBoneEntity* pEnt);
    extern const char* Bone_GetScriptOrStudioName(CBoneEntity* pEnt);
    extern s32 Bone_LookupSequence(CBoneEntity* pEnt, const char* pName);
    extern f32 Bone_GetSequenceDurationCore(CBoneEntity* pEnt, CBoneStudioHdrWrap* pHdr, s32 nSeq);
    extern f32 Bone_FModF(f32 x, f32 y);
    extern bool Bone_ValidateParticleAttach(CBoneEntity* pEnt, s32 nIdx, s32 nType, s32 nAttach);
    extern u32 Bone_StartParticleCore(CBoneEntity* pEnt, s32 nIdx, s32 nType, s32 nAttach, const Vector* pPos, void* pMat, s32 nParam1, s32 nParam2, bool bFlag);
    extern void Bone_ClearBase7CD800(CBoneEntity* pEnt);
    extern void Bone_FreePoolItem(void* pItem, s32 nSize);
    extern void Bone_DetachChild7CBF90(CBoneEntity* pEnt, void* pChild, s32 nFlag);
    extern void Bone_CalcVPhysicsBounds(CBoneCollisionProp* pProp, Vector* pMins, Vector* pMaxs);
    extern void Bone_CalcTriggerBounds(CBoneCollisionProp* pProp, Vector* pMins, Vector* pMaxs);
    extern void Bone_UpdateHandle7D93E0(CBoneEntity* pEnt);
}

// ============================================================================
// Confirmed Exact Matches (18 functions) + 3 fixes + 3 new 15B leaf helpers
// ============================================================================

// @decomp va=0x1407c3d70 symbol=BaseAnimating_GetSequenceFadeOutCycle status=cleaned name=sub_1407c3d70 subsys=animation
extern "C" DECOMP_NOINLINE f32 BaseAnimating_GetSequenceFadeOutCycle(CBoneEntity* pThis, CBoneStudioHdrWrap* pHdr, s32 nSeq)
{
    if (pHdr && (Bone_IsSequenceLooping(pHdr, nSeq) & 1u) == 0)
    {
        CBoneStudioSeqDesc* pDesc;
        CBoneVirtualModel* pVirt = pHdr->m_pVirtualModel;
        if (!pVirt)
        {
            CBoneStudioHdrData* pData = pHdr->m_pStudioHdr;
            s32 nClamped = (static_cast<u32>(nSeq) < static_cast<u32>(pData->m_nNumLocalSeq)) ? nSeq : 0;
            pDesc = reinterpret_cast<CBoneStudioSeqDesc*>(reinterpret_cast<u8*>(pData) + pData->m_nLocalSeqIndex) + nClamped;
        }
        else
        {
            pDesc = pVirt->m_pSeqTable[nSeq].m_pSeqDesc;
        }
        f32 flPlayback = pThis->m_flPlaybackRateF20;
        f32 flRate = Bone_GetSequenceCycleRate(pThis, nSeq);
        return 1.0f - flRate * pDesc->m_flFadeOutTime * flPlayback;
    }
    return 1.0f;
}

// @decomp va=0x1407e2c40 symbol=C_BaseViewModel_vfunc_24 status=cleaned name=C_BaseViewModel::vfunc_24 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseViewModel_vfunc_24(CBoneEntity* pThis)
{
    CBoneCollisionProp* pCol = &pThis->m_Collision;
    if (-8.0f != pCol->m_vecMins.x || -4.0f != pCol->m_vecMins.y || -2.0f != pCol->m_vecMins.z ||
        8.0f != pCol->m_vecMaxs.x || 4.0f != pCol->m_vecMaxs.y || 2.0f != pCol->m_vecMaxs.z)
    {
        pCol->m_vecMins.x = -8.0f;
        pCol->m_vecMins.y = -4.0f;
        pCol->m_vecMins.z = -2.0f;
        pCol->m_vecMaxs.x = 8.0f;
        pCol->m_vecMaxs.y = 4.0f;
        pCol->m_vecMaxs.z = 2.0f;
        pCol->m_flRadius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(336.0f))) * 0.5f;
        Bone_CollisionUpdateBounds(pCol);
    }
    if (pCol->m_nSolidType != 0)
    {
        Bone_CollisionUpdateBounds(pCol);
        pCol->m_nSolidType = 0;
    }
}

// @decomp va=0x1407c38a0 symbol=BaseAnimating_GetSequenceDurationByName status=cleaned name=sub_1407c38a0 subsys=animation
extern "C" DECOMP_NOINLINE f32 BaseAnimating_GetSequenceDurationByName(CBoneEntity* pThis, const char* pSeqName)
{
    if (!pThis->m_pStudioHdr)
    {
        if (reinterpret_cast<IBoneRenderable*>(&pThis->m_pRenderableVTable)->GetModel())
            Bone_LockStudioHdr(pThis);
    }
    CBoneStudioHdrWrap* pHdr = pThis->m_pStudioHdr;
    if (!pHdr)
    {
        const char* pszEnt = Bone_GetEntityDebugName(pThis);
        Bone_RaiseError("Entity %s has no model.\n", pszEnt);
        return 0.0f;
    }
    s32 nSeq = Bone_LookupSequence(pThis, pSeqName);
    if (nSeq <= 0)
    {
        const char* pszModel = Bone_GetScriptOrStudioName(pThis);
        Bone_RaiseError("GetSequenceDuration: %s not valid for %s (model: %s)\n", pSeqName, Bone_GetEntityDebugName(pThis), pszModel);
        return 0.0f;
    }
    return Bone_GetSequenceDurationCore(pThis, pHdr, nSeq);
}

// @decomp va=0x1407d9470 symbol=BaseEnt_GetNormalizedAbsAngles status=cleaned name=sub_1407d9470 subsys=animation
extern "C" DECOMP_NOINLINE Vector* BaseEnt_GetNormalizedAbsAngles(CBoneEntity* pThis, Vector* pOut)
{
    const Vector* pAng = pThis->GetAbsAnglesVFunc();
    f32 x = Bone_FModF(pAng->x, 360.0f);
    if (x > 180.0f)
        x += -360.0f;
    else if (x < -180.0f)
        x += 360.0f;
    pOut->x = x;

    f32 y = Bone_FModF(pAng->y, 360.0f);
    if (y > 180.0f)
        y += -360.0f;
    else if (y < -180.0f)
        y += 360.0f;
    pOut->y = y;

    f32 z = Bone_FModF(pAng->z, 360.0f);
    if (z > 180.0f)
        z += -360.0f;
    else if (z < -180.0f)
        z += 360.0f;
    pOut->z = z;
    return pOut;
}

// @decomp va=0x1407d9550 symbol=BaseEnt_GetNormalizedLocalAngles status=cleaned name=sub_1407d9550 subsys=animation
extern "C" DECOMP_NOINLINE Vector* BaseEnt_GetNormalizedLocalAngles(CBoneEntity* pThis, Vector* pOut)
{
    f32 x = Bone_FModF(pThis->m_vecLocalAngles.x, 360.0f);
    if (x > 180.0f)
        x += -360.0f;
    else if (x < -180.0f)
        x += 360.0f;
    pOut->x = x;

    f32 y = Bone_FModF(pThis->m_vecLocalAngles.y, 360.0f);
    if (y > 180.0f)
        y += -360.0f;
    else if (y < -180.0f)
        y += 360.0f;
    pOut->y = y;

    f32 z = Bone_FModF(pThis->m_vecLocalAngles.z, 360.0f);
    if (z > 180.0f)
        z += -360.0f;
    else if (z < -180.0f)
        z += 360.0f;
    pOut->z = z;
    return pOut;
}

// @decomp va=0x1407fa040 symbol=Particle_StartAttached status=cleaned name=sub_1407fa040 subsys=animation
extern "C" DECOMP_NOINLINE u32 Particle_StartAttached(CBoneEntity* pEnt, s32 nSystemIdx, s32 nAttachType, s32 nAttachIdx)
{
    if (!Bone_ValidateParticleAttach(pEnt, nSystemIdx, nAttachType, nAttachIdx))
        return 0u;
    Vector vecPos = g_vecBoneDefaultParticlePos;
    return Bone_StartParticleCore(pEnt, nSystemIdx, nAttachType, nAttachIdx, &vecPos, nullptr, 11, -1, true);
}

// @decomp va=0x1407cded0 symbol=BaseAnimating_ClearAttachments status=cleaned name=shared_vfunc_7cded0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_ClearAttachments(CBoneEntity* pThis)
{
    Bone_ClearBase7CD800(pThis);
    s64 i = pThis->m_nAttachCount11D0 - 1;
    if (i >= 0)
    {
        auto address = reinterpret_cast<uintptr_t>(&pThis->m_pAttachSlots1150[i]);
        do
        {
            auto* attachment = reinterpret_cast<void**>(address);
            Bone_FreePoolItem(*attachment, 0x31C);
            s32 nLast = --pThis->m_nAttachCount11D0;
            *attachment = pThis->m_pAttachSlots1150[nLast];
            pThis->m_pAttachSlots1150[pThis->m_nAttachCount11D0] = nullptr;
            address -= sizeof(void*);
        } while (--i >= 0);
    }
    for (s32 j = 0; j < pThis->m_nChildCount1148; ++j)
    {
        Bone_DetachChild7CBF90(pThis, pThis->m_pChildSlots1108[j], 0);
    }
}

// @decomp va=0x1407e8800 symbol=C_BaseViewModel_vfunc_258 status=cleaned name=C_BaseViewModel::vfunc_258 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseViewModel_vfunc_258(CBoneEntity* pThis)
{
    Bone_ClearBase7CD800(pThis);
    s64 i = pThis->m_nAttachCount11D0 - 1;
    if (i >= 0)
    {
        auto address = reinterpret_cast<uintptr_t>(&pThis->m_pAttachSlots1150[i]);
        do
        {
            auto* attachment = reinterpret_cast<void**>(address);
            Bone_FreePoolItem(*attachment, 0x31C);
            s32 nLast = --pThis->m_nAttachCount11D0;
            *attachment = pThis->m_pAttachSlots1150[nLast];
            pThis->m_pAttachSlots1150[pThis->m_nAttachCount11D0] = nullptr;
            address -= sizeof(void*);
        } while (--i >= 0);
    }
    for (s32 j = 0; j < pThis->m_nChildCount1148; ++j)
    {
        Bone_DetachChild7CBF90(pThis, pThis->m_pChildSlots1108[j], 0);
    }
    pThis->m_bViewModelFlag1AC0 = 0;
}

// @decomp va=0x1407f0800 symbol=CollisionProp_CalcSurroundingBounds status=cleaned name=sub_1407f0800 subsys=animation
extern "C" DECOMP_NOINLINE void CollisionProp_CalcSurroundingBounds(CBoneCollisionProp* pThis, Vector* pMins, Vector* pMaxs)
{
    if (pThis->m_nSolidType == 6)
    {
        CBoneEntity* pOuter = pThis->m_pOuter;
        if (pOuter->m_nMoveType452 == 7)
        {
            IBonePhysObject* pPhys = pOuter->m_pPhysObj778;
            if (pPhys && pPhys->IsTriggerEnabled10())
            {
                Bone_CalcVPhysicsBounds(pThis, pMins, pMaxs);
                return;
            }
        }
    }
    Bone_CalcTriggerBounds(pThis, pMins, pMaxs);
}

// @decomp va=0x1407d6040 symbol=BaseEnt_GetKeyValueModel status=cleaned name=sub_1407d6040 subsys=animation
extern "C" DECOMP_NOINLINE const char** BaseEnt_GetKeyValueModel(CBoneEntity* pThis, const char** pOut)
{
    if (pThis->GetKeyValueF0("model", g_szBoneModelKVBuf, 0x100))
    {
        *pOut = g_szBoneModelKVBuf;
        return pOut;
    }
    Bone_RaiseError("Entity %s does not contain kv.%s\n", Bone_GetEntityDebugName(pThis), "model");
    *pOut = g_szBoneEmptyStr;
    return pOut;
}

// @decomp va=0x1407d60f0 symbol=BaseEnt_GetKeyValueTexture status=cleaned name=sub_1407d60f0 subsys=animation
extern "C" DECOMP_NOINLINE const char** BaseEnt_GetKeyValueTexture(CBoneEntity* pThis, const char** pOut)
{
    if (pThis->GetKeyValueF0("texture", g_szBoneTextureKVBuf, 0x100))
    {
        *pOut = g_szBoneTextureKVBuf;
        return pOut;
    }
    Bone_RaiseError("Entity %s does not contain kv.%s\n", Bone_GetEntityDebugName(pThis), "texture");
    *pOut = g_szBoneEmptyStr;
    return pOut;
}

// @decomp va=0x1407d61a0 symbol=BaseEnt_GetKeyValueEffectName status=cleaned name=sub_1407d61a0 subsys=animation
extern "C" DECOMP_NOINLINE const char** BaseEnt_GetKeyValueEffectName(CBoneEntity* pThis, const char** pOut)
{
    if (pThis->GetKeyValueF0("effect_name", g_szBoneEffectKVBuf, 0x100))
    {
        *pOut = g_szBoneEffectKVBuf;
        return pOut;
    }
    Bone_RaiseError("Entity %s does not contain kv.%s\n", Bone_GetEntityDebugName(pThis), "effect_name");
    *pOut = g_szBoneEmptyStr;
    return pOut;
}

// @decomp va=0x1407d6020 symbol=BaseEnt_SetKeyValueModel status=cleaned name=sub_1407d6020 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_SetKeyValueModel(CBoneEntity* pThis, const char* pszVal)
{
    return pThis->SetKeyValueE8("model", pszVal);
}

// @decomp va=0x1407d60d0 symbol=BaseEnt_SetKeyValueTexture status=cleaned name=sub_1407d60d0 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_SetKeyValueTexture(CBoneEntity* pThis, const char* pszVal)
{
    return pThis->SetKeyValueE8("texture", pszVal);
}

// @decomp va=0x1407d6180 symbol=BaseEnt_SetKeyValueEffectName status=cleaned name=sub_1407d6180 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_SetKeyValueEffectName(CBoneEntity* pThis, const char* pszVal)
{
    return pThis->SetKeyValueE8("effect_name", pszVal);
}

// @decomp va=0x1407d65a0 symbol=BaseEnt_HasKeyValue status=cleaned name=sub_1407d65a0 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_HasKeyValue(CBoneEntity* pThis, const char* pszKey)
{
    return pThis->GetKeyValueF0(pszKey, &g_chBoneKVScratch, 1);
}

// @decomp va=0x1407d6ee0 symbol=BaseEnt_InvokeThink status=cleaned name=shared_vfunc_7d6ee0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_InvokeThink(CBoneEntity* pThis)
{
    BoneThinkFn pfn = pThis->m_pfnThink700;
    if (pfn)
    {
        pfn(reinterpret_cast<u8*>(pThis) + pThis->m_nThinkDelta708);
    }
}

// @decomp va=0x1407d9450 symbol=BaseEnt_ResolveCachedPtr status=cleaned name=sub_1407d9450 subsys=animation
extern "C" DECOMP_NOINLINE void* BaseEnt_ResolveCachedPtr(CBoneEntity* pThis)
{
    Bone_UpdateHandle7D93E0(pThis);
    void* pPtr = pThis->m_pCachedPtr60;
    return (pPtr != reinterpret_cast<void*>(-1)) ? pPtr : nullptr;
}

// @decomp va=0x1407c9190 symbol=BaseAnimating_SetPlaybackRateStamped status=cleaned name=sub_1407c9190 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetPlaybackRateStamped(CBoneEntity* pThis, f32 flRate)
{
    CBoneGlobals* pGlobals = g_pBoneGlobals;
    pThis->m_flPlaybackRateF20 = flRate;
    s32 nTick = pGlobals->m_nTickCount10;
    pThis->m_nFieldF1C = pThis->m_nFieldC4;
    pThis->m_nFieldF18 = nTick;
}

// @decomp va=0x1407dc100 symbol=BaseEnt_DispatchRenderableD0 status=cleaned name=sub_1407dc100 subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_DispatchRenderableD0(CBoneEntity* pThis)
{
    reinterpret_cast<IBoneRenderable*>(&pThis->m_pRenderableVTable)->VFuncD0();
}

// @decomp va=0x1407ef8e0 symbol=C_CollisionProperty_vfunc_20 status=cleaned name=C_CollisionProperty::vfunc_20 subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_vfunc_20(const CBoneCollisionProp* pThis)
{
    reinterpret_cast<IBoneRenderable*>(&pThis->m_pOuter->m_pRenderableVTable)->VFunc08();
}

// @decomp va=0x1407f0250 symbol=C_CollisionProperty_vfunc_14 status=cleaned name=C_CollisionProperty::vfunc_14 subsys=animation
extern "C" DECOMP_NOINLINE void* C_CollisionProperty_vfunc_14(const CBoneCollisionProp* pThis)
{
    return reinterpret_cast<IBoneRenderable*>(&pThis->m_pOuter->m_pRenderableVTable)->GetModel();
}
