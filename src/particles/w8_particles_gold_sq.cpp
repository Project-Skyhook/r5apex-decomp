// Squirrel VM object, table, array, and weak-reference helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct SQRefObjGS
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    u32 _pad0c;
};

struct SQObjGS
{
    u32 m_nType;       // +0x00
    u32 m_nPad04;      // +0x04
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObjGS* m_pRef;
    };                 // +0x08
}; // size 0x10

struct SQStringGS : public SQRefObjGS
{
    u8 _pad10[0x18];
    void* m_pSS;       // +0x28
    u32 m_nLen;        // +0x30
    u32 _pad34;
    u64 m_nHash;       // +0x38
    char m_szData[1];  // +0x40
};

struct SQWeakRefGS : public SQRefObjGS
{
    u8 _pad10[0x18];
    SQObjGS m_Obj;     // +0x28
};

struct SQRefHolderGS : public SQRefObjGS
{
    u8 _pad10[0x30];
    SQRefObjGS* m_pObj; // +0x40
};

struct SQArrayGS : public SQRefObjGS
{
    u8 _pad10[0x30];
    s32 m_nBucket;     // +0x40
    u32 _pad44;
    SQObjGS* m_pVals;  // +0x48
    s32 m_nSize;       // +0x50
    s32 m_nAlloc;      // +0x54
};

struct SQVecGS
{
    s32 m_nBucket;     // +0x00
    u32 _pad04;
    SQObjGS* m_pVals;  // +0x08
    u32 m_nSize;       // +0x10
    u32 m_nAlloc;      // +0x14
};

struct SQTableNodeGS
{
    SQObjGS m_Val;     // +0x00
    SQObjGS m_Key;     // +0x10
    s32 m_nNext;       // +0x20
    u16 m_nIterNext;   // +0x24
    u16 m_nIterPrev;   // +0x26
}; // size 0x28

struct SQTableGS : public SQRefObjGS
{
    u8 _pad10[0x30];
    SQRefObjGS* m_pDelegate; // +0x40
    SQTableNodeGS* m_pNodes; // +0x48
    s32 m_nNumNodes;         // +0x50
    s32 m_nUsedNodes;        // +0x54
    s32 m_nFirstFree;        // +0x58
    s32 m_nIterHead;         // +0x5c
    s32 m_nIterTail;         // +0x60
};

struct SQVMGS
{
    u8 _pad00[0x58];
    SQObjGS* m_pStackBase;   // +0x58
    u8* m_pSS;               // +0x60
    u8 _pad68[0x10];
    u32 m_nTop;              // +0x78
    u32 _pad7c;
    u8 _pad80[0x08];
    SQObjGS* m_pStack;       // +0x88
    u8 _pad90[0x70];
    SQObjGS m_Lasterror;     // +0x100
};

struct SQObjPtrGS
{
    SQObjGS m_Obj;

    __forceinline SQObjPtrGS() {}
    __forceinline SQObjPtrGS(const SQObjGS& o)
    {
        m_Obj = o;
        if (m_Obj.m_nType & 0x8000000u)
            ++m_Obj.m_pRef->m_nRefCount;
    }
    __forceinline SQObjPtrGS(const SQObjPtrGS& o)
    {
        m_Obj = o.m_Obj;
        if (m_Obj.m_nType & 0x8000000u)
            ++m_Obj.m_pRef->m_nRefCount;
    }
    __forceinline ~SQObjPtrGS()
    {
        if (m_Obj.m_nType & 0x8000000u)
        {
            if (--m_Obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS*)>(m_Obj.m_pRef->vtable[1])(m_Obj.m_pRef);
        }
    }
    __forceinline SQObjPtrGS& operator=(const SQObjGS& o)
    {
        if (o.m_nType & 0x8000000u)
            ++o.m_pRef->m_nRefCount;
        if (m_Obj.m_nType & 0x8000000u)
        {
            SQRefObjGS* pOld = m_Obj.m_pRef;
            m_Obj = o;
            if (--pOld->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS*)>(pOld->vtable[1])(pOld);
        }
        else
        {
            m_Obj = o;
        }
        return *this;
    }
    __forceinline SQObjPtrGS& operator=(const SQObjPtrGS& o)
    {
        return (*this = o.m_Obj);
    }
};

extern "C" {
extern const SQObjGS g_SQNullObj_141948b18;
extern const char g_szExpectClosure_140fd5608[];
extern const char g_szArrayEmpty_140fd5708[];
extern const char g_szWeakRefFmt_1415b5d40[];
extern const char g_szTypeErr_141325e28[];
extern const char g_szExpectWeak_1415b6138[];

s32 SQVM_Call_141065280(SQVMGS* v, s32 nArgs, s32 bRet, s32 bRaise);
SQObjGS* EntGetObj_140b5eb70(void* pEnt);
s32 sq_throwerror_1410651e0(SQVMGS* v, const char* pszMsg);
void SQVM_Throw_14109aed0(SQVMGS* v, SQObjGS* pSrc, SQObjGS* pOut);
void SQVM_RaiseFmt_1410833a0(SQVMGS* v, const char* pszFmt, const char* pszType, const char* pszStr);
void SQArray_Notify_140b1d920(SQObjGS* pObj);
void sq_poptop_1410617d0(SQVMGS* v);
void SQTable_DelRef_140b34440(void* pTab, SQObjGS* pKey);
u8* SQTable_NewSlot_140b34650(void* pTab, SQObjGS* pKey, void* pOut, void* pExtra, u8 bFlag);
void sq_newarray_141062040(SQVMGS* v, s32 nSize);
void sq_arrayappend_1410621f0(SQVMGS* v, s32 nIdx);
s32 SQObj_GetLen_1410615d0(SQVMGS* v, SQObjGS* pObj);
SQStringGS* SQStr_Create_140b34c60(void* pStrTab, const char* pBuf, s32 nLen);
bool SQArray_Slice_140b20560(SQVMGS* v, SQObjGS* pArr, s32 nStart, s32 nEnd, s32 nMode);
SQObjGS* SQVec_Realloc_14108d990(void* pOld, u32 nOldBytes, u32 nNewBytes, s32 nBucket);
void SQTable_Clear_140b37b00(SQTableGS* pTab);
void SQVec_Resize_140b241f0(SQVecGS* pVec, u32 nNewSize, const SQObjGS& fill);
}

static __forceinline void AssignObjGS(SQObjGS& dst, const SQObjGS& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObjGS* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static __forceinline void PushObjGS(SQVMGS* v, const SQObjGS& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObjGS(v->m_pStack[nTop], src);
}

static __forceinline void PushObjValGS(SQVMGS* v, SQObjPtrGS src)
{
    PushObjGS(v, src.m_Obj);
}


// @decomp va=0x140b38440 symbol=SQVM_PushEntObjNullGS status=cleaned name=sub_140b38440 subsys=particles
extern "C" void SQVM_PushEntObjNullGS(SQVMGS* v, void* pEnt)
{
    SQObjGS* pObj;
    if (pEnt && (pObj = EntGetObj_140b5eb70(pEnt)) != nullptr)
    {
        PushObjValGS(v, SQObjPtrGS(*pObj));
        return;
    }
    PushObjGS(v, g_SQNullObj_141948b18);
}

// @decomp va=0x140b37b00 symbol=SQTable_ClearGS status=cleaned name=sub_140b37b00 subsys=particles
extern "C" void SQTable_ClearGS(SQTableGS* pTab)
{
    s32 i = pTab->m_nIterHead;
    while (i != -1)
    {
        AssignObjGS(pTab->m_pNodes[i].m_Val, g_SQNullObj_141948b18);
        AssignObjGS(pTab->m_pNodes[i].m_Key, g_SQNullObj_141948b18);
        pTab->m_pNodes[i].m_nNext = -1;
        s32 nNext = pTab->m_pNodes[i].m_nIterNext;
        if (nNext == i)
            break;
        i = nNext;
    }
    pTab->m_nUsedNodes = 0;
    pTab->m_nFirstFree = pTab->m_nNumNodes - 1;
    pTab->m_nIterHead = -1;
    pTab->m_nIterTail = -1;
}

// @decomp va=0x140b1eb10 symbol=SQVM_SetSlotGS status=cleaned name=sub_140b1eb10 subsys=particles
extern "C" s32 SQVM_SetSlotGS(SQVMGS* v)
{
    SQObjPtrGS obj(v->m_pStackBase[1]);
    if (obj.m_Obj.m_nType != 0x8001000u)
        return sq_throwerror_1410651e0(v, g_szExpectClosure_140fd5608);
    SQObjPtrGS val(v->m_pStackBase[2]);
    u8* pTarget = reinterpret_cast<u8*>(obj.m_Obj.m_pRef);
    *reinterpret_cast<s32*>(pTarget + 0x14c) = 1;
    AssignObjGS(*reinterpret_cast<SQObjGS*>(pTarget + 0x150), val.m_Obj);
    return 0;
}


// @decomp va=0x140b38340 symbol=SQVM_PushEntObjGS status=cleaned name=sub_140b38340 subsys=particles
extern "C" void SQVM_PushEntObjGS(SQVMGS* v, void* pEnt)
{
    if (pEnt)
    {
        PushObjValGS(v, SQObjPtrGS(*EntGetObj_140b5eb70(pEnt)));
        return;
    }
    PushObjGS(v, g_SQNullObj_141948b18);
}


static __forceinline u64 HashObjGS(const SQObjGS& key)
{
    switch (key.m_nType)
    {
    case 0x1000008u:
    case 0x5000002u:
        return static_cast<s64>(key.m_nInt);
    case 0x5000004u:
        return static_cast<s64>(static_cast<s32>(key.m_flVal));
    case 0x8000010u:
    case 0x8000400u:
        return reinterpret_cast<SQStringGS*>(key.m_pRef)->m_nHash;
    default:
        return (static_cast<s64>(key.m_uVal) >> 3) ^ static_cast<s64>(static_cast<s32>(key.m_nPad04));
    }
}



// @decomp va=0x140b25430 symbol=SQVM_SetFlagObjGS status=cleaned name=sub_140b25430 subsys=particles
extern "C" void SQVM_SetFlagObjGS(u8* pSelf, SQVMGS* v, const SQObjGS* pObj)
{
    PushObjValGS(v, SQObjPtrGS(*pObj));
    sq_poptop_1410617d0(v);
    if (pObj->m_nType & 0x8000000u)
        SQTable_DelRef_140b34440(v->m_pSS + 0x4050, const_cast<SQObjGS*>(pObj));
    u8* pSub = *reinterpret_cast<u8**>(pSelf + 0xa10);
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(pSub + 0x68)) = 1;
    pSub = *reinterpret_cast<u8**>(pSelf + 0xa10);
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(pSub + 0x70)) = 1;
}


// @decomp va=0x140b2f540 symbol=SQObjBlock7_DtorGS status=cleaned name=sub_140b2f540 subsys=particles
static __forceinline void ReleaseObjGS(SQObjGS& o)
{
    if (o.m_nType & 0x8000000u)
    {
        if (--o.m_pRef->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS*)>(o.m_pRef->vtable[1])(o.m_pRef);
    }
}

extern "C" void SQObjBlock7_DtorGS(SQObjGS* pArr)
{
    ReleaseObjGS(pArr[6]);
    ReleaseObjGS(pArr[5]);
    ReleaseObjGS(pArr[4]);
    ReleaseObjGS(pArr[3]);
    ReleaseObjGS(pArr[2]);
    ReleaseObjGS(pArr[1]);
    ReleaseObjGS(pArr[0]);
}


// @decomp va=0x140b241f0 symbol=SQVec_ResizeGS status=cleaned name=sub_140b241f0 subsys=particles
extern "C" void SQVec_ResizeGS(SQVecGS* pVec, u32 nNewSize, const SQObjGS& fill)
{
    if (nNewSize > pVec->m_nAlloc)
    {
        u32 nAlloc = nNewSize ? nNewSize : 4u;
        pVec->m_pVals = SQVec_Realloc_14108d990(pVec->m_pVals, pVec->m_nAlloc * 16u, nAlloc * 16u, pVec->m_nBucket);
        pVec->m_nAlloc = nAlloc;
    }
    if (nNewSize > pVec->m_nSize)
    {
        do
        {
            SQObjGS* pDst = &pVec->m_pVals[pVec->m_nSize];
            *pDst = fill;
            if (pDst->m_nType & 0x8000000u)
                ++pDst->m_pRef->m_nRefCount;
            ++pVec->m_nSize;
        } while (pVec->m_nSize < nNewSize);
    }
    else
    {
        for (u32 i = nNewSize; i < pVec->m_nSize; ++i)
        {
            SQObjGS* pDst = &pVec->m_pVals[i];
            if (pDst->m_nType & 0x8000000u)
            {
                if (--pDst->m_pRef->m_nRefCount == 0)
                    reinterpret_cast<void(*)(SQRefObjGS*)>(pDst->m_pRef->vtable[1])(pDst->m_pRef);
            }
        }
        pVec->m_nSize = nNewSize;
    }
}




// @decomp va=0x140b1f7f0 symbol=SQVM_ToCharGS status=cleaned name=sub_140b1f7f0 subsys=particles
extern "C" s32 SQVM_ToCharGS(SQVMGS* v)
{
    SQObjGS* pArg = v->m_pStackBase;
    char ch = (pArg->m_nType == 0x5000004u) ? static_cast<char>(static_cast<s32>(pArg->m_flVal)) : static_cast<char>(pArg->m_nInt);
    u8* pSS = v->m_pSS;
    SQStringGS* pStr = SQStr_Create_140b34c60(*reinterpret_cast<void**>(pSS + 0x4048), &ch, 1);
    pStr->m_pSS = pSS;
    SQObjGS o;
    o.m_nType = 0x8000010u;
    o.m_nPad04 = 0;
    o.m_pRef = pStr;
    PushObjValGS(v, SQObjPtrGS(o));
    return 1;
}


// @decomp va=0x140b24120 symbol=sq_getweakrefvalGS status=cleaned name=sq_getweakrefval subsys=particles
extern "C" s32 sq_getweakrefvalGS(SQVMGS* v)
{
    SQObjGS* pArg = v->m_pStackBase;
    if (pArg->m_nType != 0x8010000u)
    {
        if (sq_throwerror_1410651e0(v, g_szExpectWeak_1415b6138) < 0)
            return -1;
    }
    else
    {
        SQWeakRefGS* pWeak = reinterpret_cast<SQWeakRefGS*>(pArg->m_pRef);
        PushObjValGS(v, SQObjPtrGS(pWeak->m_Obj));
    }
    return 1;
}

// @decomp va=0x140b37c00 symbol=SQTable_FinalizeGS status=cleaned name=SQTable::Finalize subsys=particles
extern "C" void SQTable_FinalizeGS(SQRefHolderGS* pTab)
{
    SQTable_Clear_140b37b00(reinterpret_cast<SQTableGS*>(pTab));
    if (pTab)
    {
        if (pTab->m_pObj)
        {
            if (--pTab->m_pObj->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS*)>(pTab->m_pObj->vtable[1])(pTab->m_pObj);
            pTab->m_pObj = nullptr;
        }
        pTab->m_pObj = nullptr;
    }
}
