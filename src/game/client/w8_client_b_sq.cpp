#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client Squirrel native push helpers
// ---------------------------------------------------------------------------

struct SQ_RefCounted
{
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    int _uiRef;                 // +0x08 (actually +0x08 inside SQRefCounted!)
};

struct SQ_RefObj
{
    void** vtbl;    // +0x00
    u32 _uiRef;     // +0x08
};

#pragma pack(push, 4)
struct SQ_Object
{
    u32 _type;          // +0x00
    union
    {
        float _flVec[3]; // +0x04
        struct
        {
            u32 _pad04;
            union
            {
                s32 _nInteger;
                SQ_RefObj* _pRef;
                u64 _u64;
            };          // +0x08
        };
    };
}; // sizeof = 0x10
#pragma pack(pop)
static_assert(sizeof(SQ_Object) == 0x10, "SQ_Object must be 16 bytes");

struct SQ_SharedState
{
    u8 pad_00[0x4428];
    void* _errObj;      // +0x4428
    u8 pad_4430[0x08];
    int _errorFlag;     // +0x4438
};

struct SQ_VM
{
    u8 pad_00[0x58];
    void* _pCallArgs;   // +0x58
    SQ_SharedState* _ss;// +0x60
    u8 pad_68[0x10];
    u32 _top;           // +0x78
    u8 pad_7c[0x0c];
    SQ_Object* _stack;  // +0x88
};

extern SQ_Object g_SQCachedObj;
extern u64 g_SQVecPair;
extern void* g_pSQSysInterface;

extern "C" int SQ_RaiseError(void* pErrObj, SQ_VM* v);

static __forceinline void SQ_AddRef(SQ_Object& obj)
{
    if (obj._type & 0x08000000)
        ++obj._pRef->_uiRef;
}

static __forceinline void SQ_Release(SQ_Object& obj)
{
    if (obj._type & 0x08000000)
    {
        SQ_RefObj* p = obj._pRef;
        if ((p->_uiRef += -1) == 0)
        {
            typedef void (__fastcall* ReleaseFn)(void*);
            (*(ReleaseFn*)(p->vtbl + 1))(p);
        }
    }
}

static __forceinline void SQ_AssignSlot(SQ_Object* pDst, const SQ_Object& obj)
{
    SQ_Object tmp = obj;
    if (tmp._type & 0x08000000)
        ++tmp._pRef->_uiRef;
    if (pDst->_type & 0x08000000)
    {
        SQ_RefObj* pOld = pDst->_pRef;
        *pDst = tmp;
        if ((pOld->_uiRef += -1) == 0)
        {
            typedef void (__fastcall* ReleaseFn)(void*);
            (*(ReleaseFn*)(pOld->vtbl + 1))(pOld);
        }
    }
    else
    {
        *pDst = tmp;
    }
    SQ_Release(tmp);
}

static __forceinline void SQ_AssignSlotRaw(SQ_Object* pDst, const SQ_Object& obj)
{
    if (pDst->_type & 0x08000000)
    {
        SQ_RefObj* pOld = pDst->_pRef;
        *pDst = obj;
        if (--pOld->_uiRef == 0)
        {
            typedef void (__fastcall* ReleaseFn)(void*);
            (*(ReleaseFn*)(pOld->vtbl + 1))(pOld);
        }
    }
    else
    {
        *pDst = obj;
    }
}

static __forceinline int SQ_PushAndCheck(SQ_VM* v, const SQ_Object& obj)
{
    u32 top = v->_top;
    v->_top = top + 1;
    SQ_AssignSlotRaw(&v->_stack[top], obj);
    SQ_SharedState* ss = v->_ss;
    if (ss->_errorFlag == 0)
        return 1;
    SQ_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline int SQ_PushObjPtrAndCheck(SQ_VM* v, const SQ_Object& obj)
{
    u32 top = v->_top;
    v->_top = top + 1;
    SQ_AssignSlot(&v->_stack[top], obj);
    SQ_SharedState* ss = v->_ss;
    if (ss->_errorFlag == 0)
        return 1;
    SQ_RaiseError(ss->_errObj, v);
    return -1;
}


// @decomp va=0x1407a7d20 symbol=SQ_PushGlobalVector2 status=cleaned name=SQ_PushGlobalVector2 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_PushGlobalVector2(SQ_VM* v)
{
    u64 pair = g_SQVecPair;
    float* pf = (float*)&pair;
    SQ_Object obj;
    obj._type = 0x00040000;
    obj._flVec[0] = pf[0];
    obj._flVec[1] = pf[1];
    obj._flVec[2] = 0.0f;
    return SQ_PushAndCheck(v, obj);
}

