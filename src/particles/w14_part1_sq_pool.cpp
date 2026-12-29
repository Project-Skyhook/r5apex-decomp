// Squirrel object assignment, string-to-number conversion, and root table helper.

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

struct SQRefObjW14
{
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    u32 m_nRefCount;            // +0x08
};

struct SQValW14
{
    union { u64 m_Tag; u32 m_Type; };
    union
    {
        s64 m_Raw;
        s32 m_Integer;
        f32 m_Float;
        SQRefObjW14* m_pRef;
    };
};

static FORCEINLINE void SQDecRefW14(SQRefObjW14* pObj)
{
    _addcarry_u32(0, pObj->m_nRefCount, 0xffffffffu, &pObj->m_nRefCount);
    if (!pObj->m_nRefCount)
        pObj->Release();
}

static FORCEINLINE void SQAssignSlotW14(SQValW14* pDst, const SQValW14& src)
{
    if (pDst->m_Type & 0x08000000)
    {
        SQRefObjW14* pOld = pDst->m_pRef;
        *pDst = src;
        SQDecRefW14(pOld);
    }
    else
    {
        *pDst = src;
    }
}

struct SQVMBaseW14
{
    u8 _pad00[0x54];
    s32 m_nStackBase;        // +0x54
    SQValW14* m_pArgs;       // +0x58
    u8* m_pSS;               // +0x60
    u8 _pad68[0x10];
    u32 m_nTop;              // +0x78
    u8 _pad7c[0x0c];
    SQValW14* m_pStack;      // +0x88
};

extern "C" {
extern s32 sub_1410651e0(SQVMBaseW14* pVM, const char* pMsg);
extern const char* sub_14119e548(const char* pStr, const char* pSet);
extern double sub_1411b2848(const char* pStr, char** pEnd);
extern s32 sub_1411ade3c(const char* pStr, char** pEnd, s32 nBase);
}

// @decomp va=0x140b1d230 symbol=SQObjectPtr_AssignInt_140b1d230 status=matched name=sub_140b1d230 subsys=particles
extern "C" DECOMP_NOINLINE SQValW14* SQObjectPtr_AssignInt_140b1d230(SQValW14* pObj, s32 nVal)
{
    SQRefObjW14* pEmpty;
    memset(&pEmpty, 0, sizeof(pEmpty));
    u32 nPrev;
    _addcarry_u32(0, pObj->m_Type & 0x08000000, 0, &nPrev);
    pObj->m_Tag = 0x05000002;
    if (nPrev)
    {
        SQRefObjW14* pOld = pObj->m_pRef;
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
        SQDecRefW14(pOld);
    }
    else
    {
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
    }
    return pObj;
}

// @decomp va=0x140b1d280 symbol=SQObjectPtr_AssignFloat_140b1d280 status=matched name=sub_140b1d280 subsys=particles
extern "C" DECOMP_NOINLINE SQValW14* SQObjectPtr_AssignFloat_140b1d280(SQValW14* pObj, f32 flVal)
{
    SQRefObjW14* pEmpty;
    memset(&pEmpty, 0, sizeof(pEmpty));
    u32 nPrev;
    _addcarry_u32(0, pObj->m_Type & 0x08000000, 0, &nPrev);
    pObj->m_Tag = 0x05000004;
    if (nPrev)
    {
        SQRefObjW14* pOld = pObj->m_pRef;
        pObj->m_pRef = pEmpty;
        pObj->m_Float = flVal;
        SQDecRefW14(pOld);
    }
    else
    {
        pObj->m_pRef = pEmpty;
        pObj->m_Float = flVal;
    }
    return pObj;
}

// @decomp va=0x140b1db80 symbol=SQString_ToNumber_140b1db80 status=matched name=sub_140b1db80 subsys=particles
extern "C" DECOMP_NOINLINE bool SQString_ToNumber_140b1db80(const char* pStr, SQValW14* pOut)
{
    char* pEnd;
    if (sub_14119e548(pStr, ".eE"))
    {
        f32 flVal = static_cast<f32>(sub_1411b2848(pStr, &pEnd));
        if (pStr == pEnd)
            return false;
        SQObjectPtr_AssignFloat_140b1d280(pOut, flVal);
        return true;
    }
    s32 nVal = sub_1411ade3c(pStr, &pEnd, 10);
    if (pStr == pEnd)
        return false;
    SQObjectPtr_AssignInt_140b1d230(pOut, nVal);
    return true;
}

// @decomp va=0x140b1de20 symbol=SQBase_SetRootTable_140b1de20 status=matched name=sub_140b1de20 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBase_SetRootTable_140b1de20(SQVMBaseW14* pVM)
{
    SQValW14* pArgs = pVM->m_pArgs;
    SQValW14 topVal = pVM->m_pStack[pVM->m_nTop - 1];
    if (topVal.m_Type == 0x0a000020)
    {
        u8* pSS = pVM->m_pSS;
        topVal.m_pRef->m_nRefCount++;
        SQAssignSlotW14(reinterpret_cast<SQValW14*>(pSS + 0x40e8), topVal);

        u32 nNewTop = pVM->m_nTop - 1;
        pVM->m_nTop = nNewTop;
        SQValW14* pPop = &pVM->m_pStack[nNewTop];
        SQRefObjW14* pEmpty;
        memset(&pEmpty, 0, sizeof(pEmpty));
        u32 nPrev;
        _addcarry_u32(0, pPop->m_Type & 0x08000000, 0, &nPrev);
        pPop->m_Tag = 0x01000001;
        if (nPrev)
        {
            SQRefObjW14* pOld = pPop->m_pRef;
            pPop->m_pRef = pEmpty;
            SQDecRefW14(pOld);
        }
        else
        {
            pPop->m_pRef = pEmpty;
        }
    }
    else
    {
        if (sub_1410651e0(pVM, "invalid type, expected table") < 0)
            return -1;
    }

    u32 nTop = pVM->m_nTop++;
    SQValW14* pSlot = &pVM->m_pStack[nTop];
    if (pArgs[1].m_Type & 0x08000000)
        pArgs[1].m_pRef->m_nRefCount++;
    SQAssignSlotW14(pSlot, pArgs[1]);
    return 1;
}
