#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Script & RUI function registration descriptor builders and VM thunks
// ---------------------------------------------------------------------------

struct CUtlVectorScriptArg
{
    int* m_pMemory;           // +0x00
    s64  m_nAllocationCount;  // +0x08
    s64  m_nGrowSize;         // +0x10
    int  m_Size;              // +0x18
    int  m_pad1c;             // +0x1c
};

struct ScriptFuncDesc_t
{
    u8                  m_pad00[0x3c];
    int                 m_nReturnType; // +0x3c
    union
    {
        CUtlVectorScriptArg m_vecArgTypes; // +0x40
        struct
        {
            u8  m_pad40[0x10];
            s64 m_nArgGrowSize; // +0x50
        };
    };
};

extern void ScriptArgVec_EnsureCapacity(CUtlVectorScriptArg* pVec, int nCapacity);
extern void ScriptArgVec_Grow(CUtlVectorScriptArg* pVec, s64 nDelta);

static __forceinline void ScriptArgVec_AddToTail(CUtlVectorScriptArg* pVec, int nType)
{
    int nElem = pVec->m_Size;
    s64 nGrow = (s64)(nElem + 1) - pVec->m_nAllocationCount;
    int nCur = nElem;
    if (nGrow > 0)
    {
        ScriptArgVec_Grow(pVec, nGrow);
        nCur = pVec->m_Size;
    }
    ++nCur;
    pVec->m_Size = nCur;
    pVec->m_pMemory[nElem] = nType;
}

static __forceinline void InitScriptFuncSig1(ScriptFuncDesc_t* pDesc, int nRet, int nArg0)
{
    pDesc->m_nReturnType = nRet;
    pDesc->m_nArgGrowSize = 1;
    ScriptArgVec_EnsureCapacity(&pDesc->m_vecArgTypes, 1);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg0);
}

static __forceinline void InitScriptFuncSig2(ScriptFuncDesc_t* pDesc, int nRet, int nArg0, int nArg1)
{
    pDesc->m_nReturnType = nRet;
    pDesc->m_nArgGrowSize = 1;
    ScriptArgVec_EnsureCapacity(&pDesc->m_vecArgTypes, 2);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg0);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg1);
}

static __forceinline void InitScriptFuncSig3(ScriptFuncDesc_t* pDesc, int nRet, int nArg0, int nArg1, int nArg2)
{
    pDesc->m_nReturnType = nRet;
    pDesc->m_nArgGrowSize = 1;
    ScriptArgVec_EnsureCapacity(&pDesc->m_vecArgTypes, 3);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg0);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg1);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg2);
}

static __forceinline void InitScriptFuncSig4(ScriptFuncDesc_t* pDesc, int nRet, int nArg0, int nArg1, int nArg2, int nArg3)
{
    pDesc->m_nReturnType = nRet;
    pDesc->m_nArgGrowSize = 1;
    ScriptArgVec_EnsureCapacity(&pDesc->m_vecArgTypes, 4);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg0);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg1);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg2);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg3);
}

static __forceinline void InitScriptFuncSig5(ScriptFuncDesc_t* pDesc, int nRet, int nArg0, int nArg1, int nArg2, int nArg3, int nArg4)
{
    pDesc->m_nReturnType = nRet;
    pDesc->m_nArgGrowSize = 1;
    ScriptArgVec_EnsureCapacity(&pDesc->m_vecArgTypes, 5);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg0);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg1);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg2);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg3);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg4);
}

static __forceinline void InitScriptFuncSig6(ScriptFuncDesc_t* pDesc, int nRet, int nArg0, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5)
{
    pDesc->m_nReturnType = nRet;
    pDesc->m_nArgGrowSize = 1;
    ScriptArgVec_EnsureCapacity(&pDesc->m_vecArgTypes, 6);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg0);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg1);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg2);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg3);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg4);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg5);
}

static __forceinline void InitScriptFuncSig7(ScriptFuncDesc_t* pDesc, int nRet, int nArg0, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6)
{
    pDesc->m_nReturnType = nRet;
    pDesc->m_nArgGrowSize = 1;
    ScriptArgVec_EnsureCapacity(&pDesc->m_vecArgTypes, 7);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg0);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg1);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg2);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg3);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg4);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg5);
    ScriptArgVec_AddToTail(&pDesc->m_vecArgTypes, nArg6);
}

extern "C" {

// @decomp va=0x1409b0e30 symbol=RuiScriptSig_0x1409b0e30 status=cleaned name=RuiScriptSig_0x1409b0e30 subsys=hud_and_rui
void RuiScriptSig_0x1409b0e30(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 34, 5, 1); }

// @decomp va=0x1409b0f00 symbol=RuiScriptSig_0x1409b0f00 status=cleaned name=RuiScriptSig_0x1409b0f00 subsys=hud_and_rui
void RuiScriptSig_0x1409b0f00(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig5(pDesc, 0, 34, 34, 34, 5, 1); }

// @decomp va=0x1409b1020 symbol=RuiScriptSig_0x1409b1020 status=cleaned name=RuiScriptSig_0x1409b1020 subsys=hud_and_rui
void RuiScriptSig_0x1409b1020(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 34, 5, 3); }

// @decomp va=0x1409b10f0 symbol=RuiScriptSig_0x1409b10f0 status=cleaned name=RuiScriptSig_0x1409b10f0 subsys=hud_and_rui
void RuiScriptSig_0x1409b10f0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 34, 5, 13); }

// @decomp va=0x1409b11c0 symbol=RuiScriptSig_0x1409b11c0 status=cleaned name=RuiScriptSig_0x1409b11c0 subsys=hud_and_rui
void RuiScriptSig_0x1409b11c0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 34, 1, 1, 1); }

// @decomp va=0x1409b12c0 symbol=RuiScriptSig_0x1409b12c0 status=cleaned name=RuiScriptSig_0x1409b12c0 subsys=hud_and_rui
void RuiScriptSig_0x1409b12c0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 1, 1, 1, 1); }

// @decomp va=0x1409b13c0 symbol=RuiScriptSig_0x1409b13c0 status=cleaned name=RuiScriptSig_0x1409b13c0 subsys=hud_and_rui
void RuiScriptSig_0x1409b13c0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 1, 1, 1); }

// @decomp va=0x1409b1490 symbol=RuiScriptSig_0x1409b1490 status=cleaned name=RuiScriptSig_0x1409b1490 subsys=hud_and_rui
void RuiScriptSig_0x1409b1490(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 5, 5, 5, 5); }

// @decomp va=0x1409b1630 symbol=RuiScriptSig_0x1409b1630 status=cleaned name=RuiScriptSig_0x1409b1630 subsys=hud_and_rui
void RuiScriptSig_0x1409b1630(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 13, 3, 1, 1); }

// @decomp va=0x1409b1730 symbol=RuiScriptSig_0x1409b1730 status=cleaned name=RuiScriptSig_0x1409b1730 subsys=hud_and_rui
void RuiScriptSig_0x1409b1730(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig1(pDesc, 35, 5); }

// @decomp va=0x1409b1930 symbol=RuiScriptSig_0x1409b1930 status=cleaned name=RuiScriptSig_0x1409b1930 subsys=hud_and_rui
void RuiScriptSig_0x1409b1930(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 0, 1, 5); }

// @decomp va=0x1409b1c50 symbol=RuiScriptSig_0x1409b1c50 status=cleaned name=RuiScriptSig_0x1409b1c50 subsys=hud_and_rui
void RuiScriptSig_0x1409b1c50(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig6(pDesc, 0, 34, 1, 1, 1, 5, 1); }

// @decomp va=0x1409b1da0 symbol=RuiScriptSig_0x1409b1da0 status=cleaned name=RuiScriptSig_0x1409b1da0 subsys=hud_and_rui
void RuiScriptSig_0x1409b1da0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig1(pDesc, 35, 34); }

// @decomp va=0x1409b1e10 symbol=RuiScriptSig_0x1409b1e10 status=cleaned name=RuiScriptSig_0x1409b1e10 subsys=hud_and_rui
void RuiScriptSig_0x1409b1e10(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 0, 5, 35); }

// @decomp va=0x1409b1fb0 symbol=RuiScriptSig_0x1409b1fb0 status=cleaned name=RuiScriptSig_0x1409b1fb0 subsys=hud_and_rui
void RuiScriptSig_0x1409b1fb0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 35, 34, 5, 1); }

// @decomp va=0x1409b20b0 symbol=RuiScriptSig_0x1409b20b0 status=cleaned name=RuiScriptSig_0x1409b20b0 subsys=hud_and_rui
void RuiScriptSig_0x1409b20b0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig6(pDesc, 0, 35, 34, 34, 34, 5, 1); }

// @decomp va=0x1409b2200 symbol=RuiScriptSig_0x1409b2200 status=cleaned name=RuiScriptSig_0x1409b2200 subsys=hud_and_rui
void RuiScriptSig_0x1409b2200(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 35, 34, 5, 3); }

// @decomp va=0x1409b2300 symbol=RuiScriptSig_0x1409b2300 status=cleaned name=RuiScriptSig_0x1409b2300 subsys=hud_and_rui
void RuiScriptSig_0x1409b2300(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 35, 34, 5, 13); }

// @decomp va=0x1409b2400 symbol=RuiScriptSig_0x1409b2400 status=cleaned name=RuiScriptSig_0x1409b2400 subsys=hud_and_rui
void RuiScriptSig_0x1409b2400(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig5(pDesc, 0, 35, 34, 1, 1, 1); }

// @decomp va=0x1409b2520 symbol=RuiScriptSig_0x1409b2520 status=cleaned name=RuiScriptSig_0x1409b2520 subsys=hud_and_rui
void RuiScriptSig_0x1409b2520(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 0, 35, 1); }

// @decomp va=0x1409b25c0 symbol=RuiScriptSig_0x1409b25c0 status=cleaned name=RuiScriptSig_0x1409b25c0 subsys=hud_and_rui
void RuiScriptSig_0x1409b25c0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig1(pDesc, 36, 35); }

// @decomp va=0x1409b2630 symbol=RuiScriptSig_0x1409b2630 status=cleaned name=RuiScriptSig_0x1409b2630 subsys=hud_and_rui
void RuiScriptSig_0x1409b2630(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 35, 1, 1); }

// @decomp va=0x1409b2700 symbol=RuiScriptSig_0x1409b2700 status=cleaned name=RuiScriptSig_0x1409b2700 subsys=hud_and_rui
void RuiScriptSig_0x1409b2700(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig5(pDesc, 0, 35, 1, 1, 1, 1); }

// @decomp va=0x1409b2820 symbol=RuiScriptSig_0x1409b2820 status=cleaned name=RuiScriptSig_0x1409b2820 subsys=hud_and_rui
void RuiScriptSig_0x1409b2820(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 35, 1, 1, 1); }

// @decomp va=0x1409b2920 symbol=RuiScriptSig_0x1409b2920 status=cleaned name=RuiScriptSig_0x1409b2920 subsys=hud_and_rui
void RuiScriptSig_0x1409b2920(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 0, 35, 35); }

// @decomp va=0x1409b29c0 symbol=RuiScriptSig_0x1409b29c0 status=cleaned name=RuiScriptSig_0x1409b29c0 subsys=hud_and_rui
void RuiScriptSig_0x1409b29c0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 35, 5, 5); }

// @decomp va=0x1409b2a90 symbol=RuiScriptSig_0x1409b2a90 status=cleaned name=RuiScriptSig_0x1409b2a90 subsys=hud_and_rui
void RuiScriptSig_0x1409b2a90(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 35, 34, 1); }

// @decomp va=0x1409b2b60 symbol=RuiScriptSig_0x1409b2b60 status=cleaned name=RuiScriptSig_0x1409b2b60 subsys=hud_and_rui
void RuiScriptSig_0x1409b2b60(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig5(pDesc, 0, 35, 5, 5, 5, 5); }

// @decomp va=0x1409b2c80 symbol=RuiScriptSig_0x1409b2c80 status=cleaned name=RuiScriptSig_0x1409b2c80 subsys=hud_and_rui
void RuiScriptSig_0x1409b2c80(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 0, 35, 13); }

// @decomp va=0x1409b2fa0 symbol=RuiScriptSig_0x1409b2fa0 status=cleaned name=RuiScriptSig_0x1409b2fa0 subsys=hud_and_rui
void RuiScriptSig_0x1409b2fa0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig5(pDesc, 0, 35, 13, 3, 1, 1); }

// @decomp va=0x1409b30c0 symbol=RuiScriptSig_0x1409b30c0 status=cleaned name=RuiScriptSig_0x1409b30c0 subsys=hud_and_rui
void RuiScriptSig_0x1409b30c0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 0, 35, 3); }

// @decomp va=0x1409b31a0 symbol=RuiScriptSig_0x1409b31a0 status=cleaned name=RuiScriptSig_0x1409b31a0 subsys=hud_and_rui
void RuiScriptSig_0x1409b31a0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 35, 35, 5); }

// @decomp va=0x1409b3880 symbol=RuiScriptSig_0x1409b3880 status=cleaned name=RuiScriptSig_0x1409b3880 subsys=hud_and_rui
void RuiScriptSig_0x1409b3880(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 35, 1, 5); }

// @decomp va=0x1409b4350 symbol=RuiScriptSig_0x1409b4350 status=cleaned name=RuiScriptSig_0x1409b4350 subsys=hud_and_rui
void RuiScriptSig_0x1409b4350(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 35, 34, 6); }

// @decomp va=0x1409b4420 symbol=RuiScriptSig_0x1409b4420 status=cleaned name=RuiScriptSig_0x1409b4420 subsys=hud_and_rui
void RuiScriptSig_0x1409b4420(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig7(pDesc, 0, 35, 34, 1, 1, 1, 5, 1); }

// @decomp va=0x1409b45a0 symbol=RuiScriptSig_0x1409b45a0 status=cleaned name=RuiScriptSig_0x1409b45a0 subsys=hud_and_rui
void RuiScriptSig_0x1409b45a0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 35, 35, 34); }

// @decomp va=0x1409b4640 symbol=RuiScriptSig_0x1409b4640 status=cleaned name=RuiScriptSig_0x1409b4640 subsys=hud_and_rui
void RuiScriptSig_0x1409b4640(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig2(pDesc, 6, 35, 34); }

// @decomp va=0x1409b46e0 symbol=RuiScriptSig_0x1409b46e0 status=cleaned name=RuiScriptSig_0x1409b46e0 subsys=hud_and_rui
void RuiScriptSig_0x1409b46e0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig3(pDesc, 0, 35, 5, 35); }

struct SQRefCounted
{
    virtual void vf00() = 0;
    virtual void Release() = 0; // +0x08
    u32 m_uiRef;                // +0x08
};

struct SQString
{
    u8 m_pad00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject
{
    u32 m_nType;                // +0x00
    u32 m_nPad;                 // +0x04
    union
    {
        s64 m_nInteger;
        int m_nInt;
        float m_flFloat;
        SQString* m_pString;
        SQRefCounted* m_pRefCounted;
    };                          // +0x08
};

struct IMemAllocRui
{
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

struct CUtlVectorRuiDtor
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10
    s64   m_nSize;            // +0x18
    u8    m_Child[0x10];      // +0x20
};

struct CCopyableUtlVectorRui
{
    void** m_pVftable;        // +0x00
    u8     m_Memory[0x18];    // +0x08
    int    m_Size;            // +0x20
};

struct ScriptVariantRui
{
    void* m_pValue;           // +0x00
    u32   m_nPad08;           // +0x08
    u8    m_nFlags;           // +0x0c
    u8    m_nPad0d;           // +0x0d
    u16   m_nType;            // +0x0e
};

struct SQSharedState
{
    u8    m_pad00[0x4050];
    u8    m_RefTable[0x3d8];  // +0x4050
    void* m_pErrorCtx;        // +0x4428
    u8    m_pad4430[0x08];
    int   m_nErrorFlag;       // +0x4438
};

struct HSQUIRRELVM_State
{
    u8             m_pad00[0x54];
    int            m_nStackBase; // +0x54
    SQObject*      m_pStackBase; // +0x58
    SQSharedState* m_pShared;    // +0x60
    u8             m_pad68[0x10];
    int            m_nTop;       // +0x78
    u8             m_pad7c[0x0c];
    SQObject*      m_pStack;     // +0x88
};

extern IMemAllocRui* g_pMemAllocRui;
extern void* g_CCopyableUtlVectorVftable[];
extern IMemAllocRui* CreateGlobalMemAllocRui();
extern void RuiSubObj_Destroy(void* pSub);
extern void RuiUtlMem_Purge(void* pMem);
extern void RuiOperatorDelete(void* pMem, u64 nSize);

extern void Script_ThrowVMError(void* pCtx, HSQUIRRELVM_State* vm);
extern bool sq_getentity_ui(HSQUIRRELVM_State* vm, void** ppEnt);
extern void sq_pushstring_ui(HSQUIRRELVM_State* vm, const char* psz, int nLen);
extern void Script_PushVariant(HSQUIRRELVM_State* vm, ScriptVariantRui* pVar);
extern void Script_ReleaseRefTableEntry(void* pRefTable, void* pObj);

extern void HudElem_VoidObj_79d0(SQObject* pObj);
extern void HudElem_VoidObj_7900(SQObject* pObj);
extern void HudElem_VoidObj_17e0(SQObject* pObj);
extern void HudElem_VoidObj_eda0(SQObject* pObj);
extern void HudElem_VoidObj_ecd0(SQObject* pObj);
extern void HudElem_VoidObj_dbe0(SQObject* pObj);
extern void HudElem_VoidObj_db10(SQObject* pObj);

extern void HudElem_InitGridButtonsDetailed(void* pEnt, int a, int b, int c);
extern const char* HudElem_GetStr_7670(void* pEnt);
extern const char* HudElem_GetStr_4ad0(void* pEnt);
extern void HudElem_VoidEntObj_6f40(void* pEnt, SQObject* pObj);
extern void HudElem_VoidEntObj_6bb0(void* pEnt, SQObject* pObj);
extern void HudElem_VoidEntIntObj_6e20(void* pEnt, int nEvent, SQObject* pObj);
extern void HudElem_VoidEntIntObj_6d10(void* pEnt, int nEvent, SQObject* pObj);
extern ScriptVariantRui* HudElem_GetVariant_f120(void* pEnt, ScriptVariantRui* pOut);
extern ScriptVariantRui* HudElem_GetVariant_f380(void* pEnt, ScriptVariantRui* pOut);
extern ScriptVariantRui* HudElem_GetVariant_2910(void* pEnt, ScriptVariantRui* pOut);

static __forceinline int SQObj_ToInt(const SQObject* pObj)
{
    return (pObj->m_nType == 0x05000002u) ? pObj->m_nInt : (int)pObj->m_flFloat;
}

static __forceinline int HudVM_VoidObjThunk(HSQUIRRELVM_State* vm, void (*pfn)(SQObject*))
{
    SQObject obj = vm->m_pStackBase[1];
    pfn(obj.m_nType == 0x01000001u ? nullptr : &obj);
    SQSharedState* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 0;
    Script_ThrowVMError(pShared->m_pErrorCtx, vm);
    return -1;
}

static __forceinline int HudVM_VoidEntObjThunk(HSQUIRRELVM_State* vm, void (*pfn)(void*, SQObject*))
{
    void* pEnt;
    if (!sq_getentity_ui(vm, &pEnt))
        return -1;
    SQObject obj = vm->m_pStackBase[1];
    pfn(pEnt, obj.m_nType == 0x01000001u ? nullptr : &obj);
    SQSharedState* pShared = vm->m_pShared;
    int nRet = 0;
    if (pShared->m_nErrorFlag != 0)
    {
        Script_ThrowVMError(pShared->m_pErrorCtx, vm);
        nRet = -1;
    }
    return nRet;
}

static __forceinline int HudVM_VoidEntIntObjThunk(HSQUIRRELVM_State* vm, void (*pfn)(void*, int, SQObject*))
{
    void* pEnt;
    if (!sq_getentity_ui(vm, &pEnt))
        return -1;
    SQObject* pBase = vm->m_pStackBase;
    SQObject obj = pBase[2];
    SQObject* pObj = (obj.m_nType == 0x01000001u) ? nullptr : &obj;
    int nVal = SQObj_ToInt(&pBase[1]);
    pfn(pEnt, nVal, pObj);
    SQSharedState* pShared = vm->m_pShared;
    int nRet = 0;
    if (pShared->m_nErrorFlag != 0)
    {
        Script_ThrowVMError(pShared->m_pErrorCtx, vm);
        nRet = -1;
    }
    return nRet;
}

static __forceinline int HudVM_StrEntThunk(HSQUIRRELVM_State* vm, const char* (*pfn)(void*))
{
    void* pEnt;
    if (!sq_getentity_ui(vm, &pEnt))
        return -1;
    const char* psz = pfn(pEnt);
    int nRet = -1;
    sq_pushstring_ui(vm, psz, nRet);
    SQSharedState* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 1;
    Script_ThrowVMError(pShared->m_pErrorCtx, vm);
    return nRet;
}

static __forceinline int HudVM_VariantEntThunk(HSQUIRRELVM_State* vm, ScriptVariantRui* (*pfn)(void*, ScriptVariantRui*))
{
    void* pEnt;
    if (!sq_getentity_ui(vm, &pEnt))
        return -1;
    ScriptVariantRui tmp;
    ScriptVariantRui var = *pfn(pEnt, &tmp);
    Script_PushVariant(vm, &var);
    if (var.m_nType == 0x23)
    {
        void* pVal = var.m_pValue;
        if (pVal && (var.m_nFlags & 2))
        {
            if (*(u32*)pVal & 0x08000000u)
                Script_ReleaseRefTableEntry(vm->m_pShared->m_RefTable, pVal);
            if (var.m_nFlags & 1)
                RuiOperatorDelete(pVal, 8);
        }
    }
    SQSharedState* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 1;
    Script_ThrowVMError(pShared->m_pErrorCtx, vm);
    return -1;
}

// @decomp va=0x1409b47f0 symbol=RuiScriptSig_0x1409b47f0 status=cleaned name=RuiScriptSig_0x1409b47f0 subsys=hud_and_rui
void RuiScriptSig_0x1409b47f0(ScriptFuncDesc_t* pDesc) { InitScriptFuncSig4(pDesc, 0, 35, 5, 5, 5); }

// @decomp va=0x1409b7200 symbol=HudScriptThunk_0x1409b7200 status=cleaned name=HudScriptThunk_0x1409b7200 subsys=hud_and_rui
int HudScriptThunk_0x1409b7200(HSQUIRRELVM_State* vm) { return HudVM_VoidObjThunk(vm, HudElem_VoidObj_79d0); }

// @decomp va=0x1409b7270 symbol=HudScriptThunk_0x1409b7270 status=cleaned name=HudScriptThunk_0x1409b7270 subsys=hud_and_rui
int HudScriptThunk_0x1409b7270(HSQUIRRELVM_State* vm) { return HudVM_VoidObjThunk(vm, HudElem_VoidObj_7900); }

// @decomp va=0x1409ba7c0 symbol=HudScriptThunk_0x1409ba7c0 status=cleaned name=HudScriptThunk_0x1409ba7c0 subsys=hud_and_rui
int HudScriptThunk_0x1409ba7c0(HSQUIRRELVM_State* vm) { return HudVM_VoidObjThunk(vm, HudElem_VoidObj_17e0); }

// @decomp va=0x1409bd780 symbol=HudScriptThunk_0x1409bd780 status=cleaned name=HudScriptThunk_0x1409bd780 subsys=hud_and_rui
int HudScriptThunk_0x1409bd780(HSQUIRRELVM_State* vm) { return HudVM_VoidObjThunk(vm, HudElem_VoidObj_eda0); }

// @decomp va=0x1409bd7f0 symbol=HudScriptThunk_0x1409bd7f0 status=cleaned name=HudScriptThunk_0x1409bd7f0 subsys=hud_and_rui
int HudScriptThunk_0x1409bd7f0(HSQUIRRELVM_State* vm) { return HudVM_VoidObjThunk(vm, HudElem_VoidObj_ecd0); }

// @decomp va=0x1409be340 symbol=HudScriptThunk_0x1409be340 status=cleaned name=HudScriptThunk_0x1409be340 subsys=hud_and_rui
int HudScriptThunk_0x1409be340(HSQUIRRELVM_State* vm) { return HudVM_VoidObjThunk(vm, HudElem_VoidObj_dbe0); }

// @decomp va=0x1409be3b0 symbol=HudScriptThunk_0x1409be3b0 status=cleaned name=HudScriptThunk_0x1409be3b0 subsys=hud_and_rui
int HudScriptThunk_0x1409be3b0(HSQUIRRELVM_State* vm) { return HudVM_VoidObjThunk(vm, HudElem_VoidObj_db10); }

// @decomp va=0x1409be970 symbol=HudScriptThunk_InitGridButtonsDetailed status=cleaned name=HudScriptThunk_InitGridButtonsDetailed subsys=hud_and_rui
int HudScriptThunk_InitGridButtonsDetailed(HSQUIRRELVM_State* vm)
{
    void* pEnt;
    if (!sq_getentity_ui(vm, &pEnt))
        return -1;
    SQObject* pBase = vm->m_pStackBase;
    int c = SQObj_ToInt(&pBase[3]);
    int b = SQObj_ToInt(&pBase[2]);
    int a = SQObj_ToInt(&pBase[1]);
    HudElem_InitGridButtonsDetailed(pEnt, a, b, c);
    SQSharedState* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 0;
    Script_ThrowVMError(pShared->m_pErrorCtx, vm);
    return -1;
}

// @decomp va=0x1409bede0 symbol=HudScriptThunk_0x1409bede0 status=cleaned name=HudScriptThunk_0x1409bede0 subsys=hud_and_rui
int HudScriptThunk_0x1409bede0(HSQUIRRELVM_State* vm) { return HudVM_VoidEntObjThunk(vm, HudElem_VoidEntObj_6f40); }

// @decomp va=0x1409beeb0 symbol=HudScriptThunk_0x1409beeb0 status=cleaned name=HudScriptThunk_0x1409beeb0 subsys=hud_and_rui
int HudScriptThunk_0x1409beeb0(HSQUIRRELVM_State* vm) { return HudVM_VoidEntObjThunk(vm, HudElem_VoidEntObj_6bb0); }

// @decomp va=0x1409bef30 symbol=HudScriptThunk_0x1409bef30 status=cleaned name=HudScriptThunk_0x1409bef30 subsys=hud_and_rui
int HudScriptThunk_0x1409bef30(HSQUIRRELVM_State* vm) { return HudVM_VoidEntIntObjThunk(vm, HudElem_VoidEntIntObj_6e20); }

// @decomp va=0x1409befd0 symbol=HudScriptThunk_0x1409befd0 status=cleaned name=HudScriptThunk_0x1409befd0 subsys=hud_and_rui
int HudScriptThunk_0x1409befd0(HSQUIRRELVM_State* vm) { return HudVM_VoidEntIntObjThunk(vm, HudElem_VoidEntIntObj_6d10); }

} // extern "C"
