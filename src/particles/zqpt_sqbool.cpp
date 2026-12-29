#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

struct SQRefObj
{
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    u32 m_nRefCount;            // +0x08
};

struct SQObjVal
{
    union { u64 m_Tag; u32 m_Type; };
    union
    {
        s64 m_Raw;
        s32 m_Integer;
        f32 m_Float;
        SQRefObj* m_pRef;
    };
};

static FORCEINLINE void SQDecRef(SQRefObj* pObj)
{
    _addcarry_u32(0, pObj->m_nRefCount, 0xffffffffu, &pObj->m_nRefCount);
    if (!pObj->m_nRefCount)
        pObj->Release();
}

// @decomp va=0x140b2b8d0 symbol=SQObjectPtr_AssignBool_140b2b8d0 status=cleaned name=SQObjectPtr::AssignBool subsys=particles
extern "C" DECOMP_NOINLINE SQObjVal* SQObjectPtr_AssignBool_140b2b8d0(SQObjVal* pObj, s32 nVal)
{
    SQRefObj* pEmpty;
    memset(&pEmpty, 0, sizeof(pEmpty));
    u32 nPrev;
    _addcarry_u32(0, pObj->m_Type & 0x08000000, 0, &nPrev);
    pObj->m_Tag = 0x01000008;
    if (nPrev)
    {
        SQRefObj* pOld = pObj->m_pRef;
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
        SQDecRef(pOld);
    }
    else
    {
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
    }
    return pObj;
}
