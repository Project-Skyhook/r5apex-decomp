// Miles Audio & Script VM Support Routines (Unit 2)
// Source Engine codecs/miles & vscript runtime helpers
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <emmintrin.h>

// ---------------------------------------------------------------------------
// Structures
// ---------------------------------------------------------------------------

struct SQString_2
{
    u8 m_Pad00[0x30];
    s32 m_nLen30;                            // +0x30
    u8 m_Pad34[0x0C];
    char m_szVal[1];                         // +0x40
};

struct SQObject_2
{
    u32 m_nType;                             // +0x00
    u32 m_nPad04;                            // +0x04
    union
    {
        SQString_2* m_pString;
        void* m_pPtr;
        s32 m_nInt;
        f32 m_flFloat;
        u64 m_nRaw;
    };                                       // +0x08
};
static_assert(sizeof(SQObject_2) == 0x10, "SQObject_2 size");

struct SQSharedState_2
{
    u8 m_Pad0000[0x4050];
    u8 m_RefTable4050[0x1E8];                // +0x4050
    u8 m_Pad4238[0x1F0];
    void* m_pErrHandler;                     // +0x4428
    s32 m_nContextIdx;                       // +0x4430
    u32 m_nPad4434;
    s32 m_bHasError;                         // +0x4438
};

struct SQVM_2
{
    u8 m_Pad00[0x58];
    SQObject_2* m_pStackBase;                // +0x58
    SQSharedState_2* m_pShared;              // +0x60
};

struct ScriptMethodDesc_2
{
    u8 m_Data[0x68];
};
static_assert(sizeof(ScriptMethodDesc_2) == 0x68, "ScriptMethodDesc_2 size");

struct ScriptClassDesc_2
{
    const char* m_pszName;                   // +0x00
    u8 m_Pad08[0x10];
    ScriptClassDesc_2* m_pBase;              // +0x18
    ScriptMethodDesc_2* m_pMethods;          // +0x20
    u8 m_Pad28[0x10];
    s32 m_nMethodCount;                      // +0x38
    u32 m_nPad3C;
    ScriptMethodDesc_2* m_pStatics;          // +0x40
    u8 m_Pad48[0x10];
    s32 m_nStaticCount;                      // +0x58
    u32 m_nPad5C;
    u8 m_bInitialized;                       // +0x60
    u8 m_Pad61[0x07];
    void (*m_pfnInit)();                     // +0x68
};

struct CSquirrelVM_2
{
    u8 m_Pad00[0x08];
    SQVM_2* m_pVM;                           // +0x08
    u8 m_Pad10[0x60];
    ScriptClassDesc_2* m_pRootClassDesc;     // +0x70
};

struct MilesEventNode_2
{
    u64 m_nHash;                             // +0x00
    u32 m_nNext;                             // +0x08
    u32 m_nPad0C;
    u64 m_nPad10;
};
static_assert(sizeof(MilesEventNode_2) == 0x18, "MilesEventNode_2 size");

struct MilesEventHashTable_2
{
    u8 m_Pad00[0x410];
    MilesEventNode_2 m_Nodes[0x186A0];       // +0x410
    u32 m_Buckets[0x2000];                   // +0x24A310
};

struct ScriptVariant_2
{
    union
    {
        void* m_pPtr;
        SQObject_2* m_pObj;
    };                                       // +0x00
    u32 m_nPad08;
    s16 m_wFlags0C;                          // +0x0C
    s16 m_wType0E;                           // +0x0E
};

struct SoundFilter_2
{
    void* m_pVtable;                         // +0x00
    u16 m_wFlags08;                          // +0x08
    u8 m_Pad0A[0x06];
    __m128i m_Vec10;                         // +0x10
    u64 m_nField20;                          // +0x20
    s32 m_nCount28;                          // +0x28
    u32 m_nPad2C;
    u16 m_wFlags30;                          // +0x30
    u8 m_Pad32[0x06];
    u8 m_bSuppress38;                        // +0x38
    u8 m_Pad39[0x07];
};
static_assert(sizeof(SoundFilter_2) == 0x40, "SoundFilter_2 size");

struct SoundEmitFrame_2
{
    SoundFilter_2 m_Filter;                  // +0x00
    void* m_pOutHandle;                      // +0x40
    f32 m_flOutDuration;                     // +0x48
};

struct ConVar_2
{
    u8 m_Pad00[0x6C];
    s32 m_nInt;                              // +0x6C
};

struct IEngineSoundServer_2
{
    virtual void EmitAmbientSound(
        s32 a2, s32 a3, void* pHandle, s32 a5, s32 a6,
        const void* pPos, f32 flZero, u8 bReliable, SoundFilter_2* pFilter) = 0;
};

extern "C"
{
    extern MilesEventHashTable_2 g_MilesEventTable_2;
    extern void* g_SoundFilterVtable_2;
    extern ConVar_2* g_pCvarMuteAmbient_2;
    extern IEngineSoundServer_2* g_pEngineSoundServer_2;

    void InitBaseClassDesc_2(ScriptClassDesc_2* pDesc);
    s32 sq_findclass_2(SQVM_2* vm, const char* pszName);
    s32 sq_hasclass_2(SQVM_2* vm, const char* pszName);
    void CSquirrelVM_RegisterFunctionGuts_2(CSquirrelVM_2* self, ScriptMethodDesc_2* pMethod, ScriptClassDesc_2* pDesc, u8 bStatic, u8 bFlag);
    void sq_pushbool_2(SQVM_2* vm, u32 bVal);
    void CSquirrelVM_PopPendingError_2(void* pErrHandler, SQVM_2* vm);

    void SQRefTable_Release_2(void* pRefTable, SQObject_2* pObj);
    void OperatorDeleteSized_2(void* pPtr, u64 nSize);

    void* Miles_ResolveSoundEvent_2(const char* pszName, void** ppOutHandle, f32* pOutDur);
    void SoundFilter_Populate_2(SoundFilter_2* pFilter, const void* pPos, void* pEvent);
    void SoundFilter_Dtor_2(SoundFilter_2* pFilter);
}

// ===========================================================================
// Matched Functions
// ===========================================================================

// @decomp va=0x141058ba0 symbol=CSquirrelVM_RegisterClass_2 status=matched name=CSquirrelVM_RegisterClass_2 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void CSquirrelVM_RegisterClass_2(CSquirrelVM_2* self, ScriptClassDesc_2* pDesc)
{
    if (!pDesc->m_bInitialized)
    {
        pDesc->m_pfnInit();
        pDesc->m_bInitialized = 1;
        if (pDesc->m_pBase)
        {
            InitBaseClassDesc_2(pDesc->m_pBase);
        }
    }
    if (sq_findclass_2(self->m_pVM, pDesc->m_pszName) == -1)
    {
        return;
    }
    if (pDesc->m_pBase && sq_hasclass_2(self->m_pVM, pDesc->m_pBase->m_pszName) == -1)
    {
        CSquirrelVM_RegisterClass_2(self, pDesc->m_pBase);
    }
    for (ScriptClassDesc_2* pCur = pDesc; pCur; pCur = pCur->m_pBase)
    {
        if (pCur == self->m_pRootClassDesc)
        {
            for (s32 i = 0; i < pDesc->m_nMethodCount; ++i)
            {
                CSquirrelVM_RegisterFunctionGuts_2(self, &pDesc->m_pMethods[i], pDesc, 0, 1);
            }
            for (s32 i = 0; i < pDesc->m_nStaticCount; ++i)
            {
                CSquirrelVM_RegisterFunctionGuts_2(self, &pDesc->m_pStatics[i], pDesc, 1, 1);
            }
            return;
        }
    }
}

// @decomp va=0x1410447d0 symbol=SQ_Native_HasAudioEvent_2 status=matched name=SQ_Native_HasAudioEvent_2 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_Native_HasAudioEvent_2(SQVM_2* vm)
{
    const char* pszStr = vm->m_pStackBase[1].m_pString->m_szVal;
    u64 nHash = 0xCBF29CE484222325ULL;
    for (u8 c = (u8)*pszStr; c != 0; c = (u8)*++pszStr)
    {
        if ((u8)(c - 'A') <= 0x19U)
        {
            c += 0x20U;
        }
        else if (c == '.')
        {
            c = '_';
        }
        nHash = (nHash * 0x100000001B3ULL) ^ (u64)c;
    }
    u32 nIdx = g_MilesEventTable_2.m_Buckets[nHash & 0x1FFFU];
    MilesEventNode_2* pFound = &g_MilesEventTable_2.m_Nodes[nIdx];
    while (pFound->m_nHash != nHash)
    {
        u32 nNext = pFound->m_nNext;
        if (nNext == 0)
        {
            pFound = nullptr;
            break;
        }
        pFound = &g_MilesEventTable_2.m_Nodes[nNext];
    }
    sq_pushbool_2(vm, pFound != nullptr);
    SQSharedState_2* ss = vm->m_pShared;
    if (ss->m_bHasError == 0)
    {
        return 1;
    }
    CSquirrelVM_PopPendingError_2(ss->m_pErrHandler, vm);
    return -1;
}

// @decomp va=0x141057590 symbol=CSquirrelVM_ReleaseVariant_2 status=matched name=CSquirrelVM_ReleaseVariant_2 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void CSquirrelVM_ReleaseVariant_2(CSquirrelVM_2* self, ScriptVariant_2* pVar)
{
    if (pVar->m_wType0E == 0x23)
    {
        SQObject_2* pObj = pVar->m_pObj;
        if (pObj->m_nType & 0x08000000U)
            SQRefTable_Release_2(self->m_pVM->m_pShared->m_RefTable4050, pObj);
    }
    if (pVar->m_wFlags0C & 1)
    {
        switch (pVar->m_wType0E)
        {
        case 0x22:
        case 0x29:
            OperatorDeleteSized_2(pVar->m_pPtr, 1);
            break;
        case 0x23:
            OperatorDeleteSized_2(pVar->m_pPtr, 8);
            break;
        default:
            break;
        }
        pVar->m_pPtr = nullptr;
        pVar->m_wFlags0C &= (s16)-2;
        pVar->m_wType0E = 0;
    }
    else
    {
        pVar->m_wType0E = 0;
    }
}

// @decomp va=0x141042240 symbol=Miles_EmitSoundAtPos_2 status=matched name=Miles_EmitSoundAtPos_2 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_EmitSoundAtPos_2(const void* pPos, const char* pszSoundName)
{
    SoundEmitFrame_2 frame;
    frame.m_Filter.m_Vec10 = _mm_setzero_si128();
    frame.m_Filter.m_nField20 = 0;
    frame.m_Filter.m_wFlags08 = 0;
    frame.m_Filter.m_nCount28 = 0;
    frame.m_Filter.m_pVtable = &g_SoundFilterVtable_2;
    frame.m_Filter.m_wFlags30 = 0;
    frame.m_flOutDuration = 0.0f;

    void* pEvent = Miles_ResolveSoundEvent_2(pszSoundName, &frame.m_pOutHandle, &frame.m_flOutDuration);
    SoundFilter_Populate_2(&frame.m_Filter, pPos, pEvent);
    if (!frame.m_Filter.m_bSuppress38 && g_pCvarMuteAmbient_2->m_nInt == 0)
    {
        f32 flDur = frame.m_flOutDuration;
        u8 bReliable = (flDur <= 0.0f || flDur >= 5.0f) ? 1 : 0;
        g_pEngineSoundServer_2->EmitAmbientSound(
            0, 0, frame.m_pOutHandle, 0, 0, pPos, 0.0f, bReliable, &frame.m_Filter);
    }
    SoundFilter_Dtor_2(&frame.m_Filter);
}
