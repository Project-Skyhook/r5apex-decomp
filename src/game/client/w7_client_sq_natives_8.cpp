// Client Squirrel native bindings (batch 8).
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{

struct SQObjectW7
{
    u32 _type;
    u32 _flags;
    union
    {
        s32         _nInteger;
        float       _flFloat;
        void*       _pPtr;
        const char* _pszString;
    };
};

struct SQRefCountedW7
{
    void** vftable;
    u32    _uiRef;
};

struct SQStringObjW7
{
    void** vftable;
    u32    _uiRef;
    u8     pad_0c[0x1c];
    void*  _sharedstate;
    u8     pad_30[0x10];
    char   m_szValue[1];
};

struct SQSharedStateW7
{
    u8  pad0[0x4048];
    void* _stringtable;
    u8  pad_4050[0x3d8];
    SQObjectW7* _lasterror;
    u8  pad_4430[0x8];
    s32 _hasError;
};

struct SQVMW7
{
    u8  pad0[0x58];
    SQObjectW7* _stackbase;
    SQSharedStateW7* _sharedstate;
    u8  pad_68[0x10];
    u32 _top;
    u8  pad_7c[0xc];
    SQObjectW7* _stack;
};

struct IVFuncObjW7
{
    void** vftable;
};

struct CTeamW7
{
    void** vftable;
    u8  pad8[0xa0c];
    s32 m_nTeamId;
};

struct CTeamVecW7
{
    CTeamW7** m_pMemory;
    s32       m_nAlloc;
    s32       m_nGrow;
    u8        pad_10[0x8];
    s32       m_nSize;
};

struct CFloat2W7
{
    float x, y;
};

struct CFloat3W7
{
    float x, y, z;
};

struct CColorVecW7
{
    s32   m_nZero;
    float r, g, b;
    float x, y, z;
};

struct CGlobalVarsW7
{
    u8    pad0[0x10];
    float m_flCurTime;
    u8    pad_14[0x14];
    float m_flFrameTime;
};

struct CConVarW7
{
    u8  pad0[0x6c];
    s32 m_nValue;
};

struct CEntityPosW7
{
    u8    pad0[0xa44];
    float m_flX;
    float m_flY;
};

struct CBlob96W7
{
    u8 data[0x60];
};

struct CSlotEntry40W7
{
    u8    pad0[0x8];
    void* m_pData;
    u8    pad_10[0xc];
    s32   m_nIndex;
    u8    pad_20[0x8];
};

struct SQReturnValW7
{
    const char* m_pszVal;
    u32         m_pad8;
    u16         m_wFlags;
    u16         m_wTag;
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushasset_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern void PushEnt_w7(SQVMW7* vm, void* pEnt);
extern bool sq_checkarg_w7(SQVMW7* vm, s32 idx, u32 expectedType, SQObjectW7** ppOut);
extern CBlob96W7* MakeBlob_w7(CBlob96W7* pOut, const char* pszStr, s32 nVal);
extern void PushBlob_w7(SQVMW7* vm, const CBlob96W7* pBlob);
extern SQStringObjW7* StringTable_Add_w7(void* pTbl, const char* pszStr, s32 len);
extern bool FindKeyIdx_w7(const char* pszKey, s32* pOut);
extern void GetKeyFloatOut_w7(void* pMgr, const char* pszKey, s32 idx, float* pOut);
extern void GetKeyIntOut_w7(void* pMgr, const char* pszKey, s32 idx, s32* pOut);
extern void Call8b3d10_w7(SQReturnValW7* pOut, const char* sA, const SQReturnValW7* pOpt, const char* sB);
extern CFloat3W7* Call8ed2e0_w7(CFloat3W7* pOut, const char* sA, const char* sB, const CFloat3W7* pIn);
extern void* Call6e2880_w7(const char* s, s32 a, const CFloat3W7* v1, const CFloat3W7* v2, float f1, float f2);
extern CFloat3W7* GetVec3_7715c0_w7(CFloat3W7* pOut, s32 a, s32 b);
extern float WrapAngle_w7(float a, float b);
extern float GetDistBase_w7(float curTime);
extern s32 GetKeyIdx0_w7(s32 zero);
extern s32 (*g_pfnLookupKey_w7)(const void* pPair, const char* pszName, s32 zero, u8 flag);

extern CTeamVecW7 g_TeamsW7;
extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7 g_DebugDrawW7;
extern IVFuncObjW7* g_pTimeSysW7;
extern IVFuncObjW7* g_pMathSysW7;
extern CConVarW7* g_pCvarRefreshW7;
extern double g_flCachedIntervalW7;
extern CGlobalVarsW7* g_pGlobalVarsW7;
extern float g_flCurveP0, g_flCurveP1, g_flCurveP2, g_flCurveP3, g_flCurveP4, g_flCurveTime;
extern CEntityPosW7* g_pLocalPosW7;
extern s32 g_nBlobModeW7;
extern void* g_pKeyMgrDataW7;
extern const char g_szEmptyW7[];
extern CSlotEntry40W7 g_SlotEntries40W7[];

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

inline void sq_push_obj(SQVMW7* vm, const SQObjectW7& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW7* dst = &vm->_stack[top];
    if (dst->_type & 0x8000000u)
    {
        SQRefCountedW7* ref = static_cast<SQRefCountedW7*>(dst->_pPtr);
        *dst = obj;
        if (--ref->_uiRef == 0)
            reinterpret_cast<void(*)(SQRefCountedW7*)>(ref->vftable[1])(ref);
    }
    else
    {
        *dst = obj;
    }
}

inline void sq_pushint_inline(SQVMW7* vm, s32 val)
{
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = val;
    sq_push_obj(vm, obj);
}

inline void sq_pushfloat_inline(SQVMW7* vm, float val)
{
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = val;
    sq_push_obj(vm, obj);
}

inline void sq_pushvec3_inline(SQVMW7* vm, float x, float y, float z)
{
    SQObjectW7 obj;
    obj._type = 0x40000u;
    *reinterpret_cast<float*>(&obj._flags) = x;
    *reinterpret_cast<float*>(&obj._pPtr) = y;
    *(reinterpret_cast<float*>(&obj._pPtr) + 1) = z;
    sq_push_obj(vm, obj);
}

inline CTeamW7* FindTeamById(s32 id)
{
    for (s32 i = 0; i < g_TeamsW7.m_nSize; ++i)
    {
        if (g_TeamsW7.m_pMemory[i]->m_nTeamId == id)
            return g_TeamsW7.m_pMemory[i];
    }
    return nullptr;
}

} // namespace

// @decomp va=0x1408f82a0 symbol=SqTeam_GetVFunc728 status=cleaned name=SqTeam_GetVFunc728 subsys=client_entities
extern "C" s32 SqTeam_GetVFunc728(SQVMW7* vm)
{
    SQObjectW7* o = &vm->_stackbase[1];
    s32 id = (o->_type == 0x5000002u) ? o->_nInteger : static_cast<s32>(o->_flFloat);
    CTeamW7* t = FindTeamById(id);
    s32 val = reinterpret_cast<s32(*)(CTeamW7*)>(t->vftable[0x728 / 8])(t);
    sq_pushint_inline(vm, val);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ae350 symbol=SqQueryClientSys938 status=cleaned name=SqQueryClientSys938 subsys=client_entities
extern "C" s32 SqQueryClientSys938(SQVMW7* vm)
{
    u8* pObj = static_cast<u8*>(vm->_stackbase[1]._pPtr);
    s32 outVal;
    u64 outAux;
    bool ok = reinterpret_cast<bool(*)(IVFuncObjW7*, const char*, s32*, u64*, s32, s32, s32)>(
        g_pClientSysW7->vftable[0x938 / 8])(g_pClientSysW7, reinterpret_cast<const char*>(pObj + 0x40), &outVal, &outAux, -1, 0, -1);
    sq_pushint_inline(vm, ok ? outVal : -1);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408f1650 symbol=SqPushMathSys10 status=cleaned name=SqPushMathSys10 subsys=client_entities
extern "C" s32 SqPushMathSys10(SQVMW7* vm)
{
    SQObjectW7* o1 = &vm->_stackbase[1];
    float a;
    if (o1->_type & 0x04000000u)
        a = (o1->_type == 0x5000002u) ? static_cast<float>(o1->_nInteger) : o1->_flFloat;
    SQObjectW7* o2 = &vm->_stackbase[2];
    float b;
    if (o2->_type & 0x04000000u)
        b = (o2->_type == 0x5000002u) ? static_cast<float>(o2->_nInteger) : o2->_flFloat;
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = reinterpret_cast<float(*)(IVFuncObjW7*, float, float)>(g_pMathSysW7->vftable[0x10 / 8])(g_pMathSysW7, a, b);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

