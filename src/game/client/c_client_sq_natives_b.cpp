// Client Squirrel native bindings and script entity helpers (part B).
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <string.h>
#include "vscript/script_instance.h"

// ===========================================================================
namespace Sec_w7_client_sq_natives_7
{
// Client Squirrel native bindings (batch 7).

namespace Inner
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

struct SQSharedStateW7
{
    u8  pad0[0x4050];
    u8  _gcList[0x3d8];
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

struct CStringObjW7
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct IVFuncObjW7
{
    void** vftable;
};

struct CFloat2W7
{
    float x;
    float y;
};

struct CItemB4W7
{
    s32 m_nValue;
    u8  pad4[0xb0];
};

struct CSlotItem16W7
{
    u8 pad0[0x8];
    u8 m_pad8[0x4];
    u8 m_padC;
    u8 m_bActive;
    u8 m_padE[2];
};

struct CTimeInfoW7
{
    u8    pad0[0x1c];
    float m_flTime;
};

struct CInfoD58W7
{
    u8  pad0[0x178];
    s32 m_nCount;
};

struct CStrResult238W7
{
    u8    pad0[0x238];
    void* m_pKey;
};

struct CResolvedW7
{
    u8    pad0[0x30];
    void* m_pEnt;
};

struct CNode30W7
{
    s32 m_nId;
    u8  pad4[0x2c];
    s32 m_nFlag;
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushint_w7(SQVMW7* vm, s32 val);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void PushEnt_w7(SQVMW7* vm, void* pEnt);
extern void sq_pushobject_w7(SQVMW7* vm, const void* pObj);
extern void GC_AddToList_w7(void* pGCList, void* pObj);
extern void MemFree_w7(void* pObj, s32 size);
extern s32 GetArgIntOpt_w7(s32 idx, const char* pszFmt, ...);
extern char* FormatErr_w7(char* pBuf, const char* pszMsg);
extern void SqErrorMsg_w7(SQVMW7* vm, const char* pszMsg);
extern s32 Call7f9610_w7(s32 idx, const void* pA, const void* pB);
extern CStrResult238W7* GetObjFromArg_w7(const SQObjectW7* pObj);
extern CResolvedW7* Lookup98e380_w7(void* pMgr, void* pKey);
extern u32 GetTimeMs_w7();
extern s32 Call8b42d0_w7(const SQObjectW7* pObj, s32 val);
extern bool Call8b6f00_w7(const void* a, const void* b, const void* c, const void* d, const void* e, const void* f, const void* g, const void* h, float fl);
extern void Call6ebda0_w7(s32 a, const char* s1, const char* s2, s32 b, float f1, float f2);
extern void Call6ec380_w7(s32 a, float f1, const char* s1, const char* s2, float f2, float f3);
extern void* FindSlot5aa830_w7(void* pTbl, const char* sFmt, const char* sName, s32 zero);
extern s32 ActivateSlot5aae20_w7(void* pTbl, void* pSlot, bool bFlag);
extern CNode30W7* GetNode720b40_w7(const void* pA, const void* pB, const void* pC);
extern void* Call8b41c0_w7(void* pOut, const char* pszName);
extern void* Call8b3990_w7(void* pOut, const char* sA, const char* sB);
extern void Call8b3d10_w7(void* pOut, const char* sA, s32 zero, const char* sB);
extern float CallEnt67afc0_w7(void* pEnt, float f);
extern s32 CallEnt7caf10_w7(void* pEnt, s32 a, const char* s);
extern void* GetObj861b0_w7(const SQObjectW7* pObj);
extern void DoObj786680_w7(void* pObj);

extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pMgr878W7;
extern IVFuncObjW7* g_pOverlayW7;
extern IVFuncObjW7* g_pTimeSysW7;
extern IVFuncObjW7 g_ScreenObjW7;
extern void* g_pLookupMgrW7;
extern void* g_pExpectedOwnerW7;
extern s32 g_nSelectedIdxW7;
extern CItemB4W7 g_ItemsB4W7[];
extern u32 g_bTimePausedW7;
extern u32 g_uBaseTimeW7;
extern u32 g_uStartTimeW7;
extern float g_flTimeOffsetW7;
extern float g_flTimeScaleW7;
extern float g_flTextScaleW7;
extern void* g_pLoadedSlotW7;
extern u8 g_SlotTblW7[];
extern const char g_szLoadFmtW7[];
extern const char g_szErr1W7[];
extern const char g_szErr2W7[];
extern const char g_szErr3W7[];
extern const char g_szErr4W7[];
extern const char g_szErr5W7[];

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

inline void sq_pushvec2_inline(SQVMW7* vm, float x, float y)
{
    SQObjectW7 obj;
    obj._type = 0x40000u;
    *reinterpret_cast<float*>(&obj._flags) = x;
    *reinterpret_cast<float*>(&obj._pPtr) = y;
    *(reinterpret_cast<float*>(&obj._pPtr) + 1) = 0.0f;
    sq_push_obj(vm, obj);
}

struct SQReturnValW7
{
    u64 m_pObj;
    u32 m_pad8;
    u16 m_wFlags;
    u16 m_wTag;
};

inline void PushReturnVal(SQVMW7* vm, SQReturnValW7 val)
{
    sq_pushobject_w7(vm, &val);
    if (val.m_wTag == 0x23)
    {
        u32* pRef = reinterpret_cast<u32*>(val.m_pObj);
        if (pRef && (val.m_wFlags & 2))
        {
            if (*pRef & 0x8000000u)
                GC_AddToList_w7(vm->_sharedstate->_gcList, pRef);
            if (val.m_wFlags & 1)
                MemFree_w7(pRef, 8);
        }
    }
}

}
using namespace Inner; // namespace

// @decomp va=0x1407aa4d0 symbol=SqPushClientSysCountD58 status=cleaned name=SqPushClientSysCountD58 subsys=client_entities
extern "C" s32 SqPushClientSysCountD58(SQVMW7* vm)
{
    CInfoD58W7* info = reinterpret_cast<CInfoD58W7*(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0xd58 / 8])(g_pClientSysW7);
    s32 count = info ? info->m_nCount : 0;
    if (count == 0)
        count = 1;
    sq_pushint_inline(vm, count);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408499b0 symbol=SqPushCall7f9610 status=cleaned name=SqPushCall7f9610 subsys=client_entities
extern "C" s32 SqPushCall7f9610(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    s32 idx = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = Call7f9610_w7(idx, reinterpret_cast<u8*>(sb) + 0x24, reinterpret_cast<u8*>(sb) + 0x34);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407b02f0 symbol=SqCall6ebda0 status=cleaned name=SqCall6ebda0 subsys=client_entities
extern "C" s32 SqCall6ebda0(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float f2 = (sb[6]._type == 0x5000004u) ? sb[6]._flFloat : static_cast<float>(sb[6]._nInteger);
    float f1 = (sb[5]._type == 0x5000004u) ? sb[5]._flFloat : static_cast<float>(sb[5]._nInteger);
    s32 b = (sb[4]._type == 0x5000002u) ? sb[4]._nInteger : static_cast<s32>(sb[4]._flFloat);
    s32 a = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    CStringObjW7* s1 = static_cast<CStringObjW7*>(sb[2]._pPtr);
    CStringObjW7* s2 = static_cast<CStringObjW7*>(sb[3]._pPtr);
    Call6ebda0_w7(a, s1->m_szValue, s2->m_szValue, b, f1, f2);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407b0170 symbol=SqCall6ec380 status=cleaned name=SqCall6ec380 subsys=client_entities
extern "C" s32 SqCall6ec380(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float f3 = (sb[6]._type == 0x5000004u) ? sb[6]._flFloat : static_cast<float>(sb[6]._nInteger);
    float f2 = (sb[5]._type == 0x5000004u) ? sb[5]._flFloat : static_cast<float>(sb[5]._nInteger);
    float f1 = (sb[2]._type == 0x5000004u) ? sb[2]._flFloat : static_cast<float>(sb[2]._nInteger);
    s32 a = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    CStringObjW7* s1 = static_cast<CStringObjW7*>(sb[3]._pPtr);
    CStringObjW7* s2 = static_cast<CStringObjW7*>(sb[4]._pPtr);
    Call6ec380_w7(a, f1, s1->m_szValue, s2->m_szValue, f2, f3);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407af440 symbol=SqPushScreenVec2 status=cleaned name=SqPushScreenVec2 subsys=client_entities
extern "C" s32 SqPushScreenVec2(SQVMW7* vm)
{
    CFloat2W7 v;
    reinterpret_cast<void(*)(IVFuncObjW7*, CFloat2W7*)>(g_ScreenObjW7.vftable[0x260 / 8])(&g_ScreenObjW7, &v);
    sq_pushvec2_inline(vm, v.x, v.y);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408f9990 symbol=SqOverlayDrawText status=cleaned name=SqOverlayDrawText subsys=client_entities
extern "C" s32 SqOverlayDrawText(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float y = (sb[2]._type == 0x5000004u) ? sb[2]._flFloat : static_cast<float>(sb[2]._nInteger);
    float x = (sb[1]._type == 0x5000004u) ? sb[1]._flFloat : static_cast<float>(sb[1]._nInteger);
    IVFuncObjW7* ov = g_pOverlayW7;
    if (ov)
    {
        CStringObjW7* sObj = static_cast<CStringObjW7*>(sb[3]._pPtr);
        reinterpret_cast<void(*)(IVFuncObjW7*, float, float, float, s32, s32, s32, s32, const char*, s32)>(
            ov->vftable[0x58 / 8])(ov, x, y, g_flTextScaleW7, 0xff, 0xff, 0xff, 0xff, sObj->m_szValue, 0);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408fa280 symbol=SqPushCall8b6f00 status=cleaned name=SqPushCall8b6f00 subsys=client_entities
extern "C" s32 SqPushCall8b6f00(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    u8* base = reinterpret_cast<u8*>(sb);
    float fl = (sb[9]._type == 0x5000004u) ? sb[9]._flFloat : static_cast<float>(sb[9]._nInteger);
    bool res = Call8b6f00_w7(
        base + 0x14, base + 0x24, base + 0x34, base + 0x44,
        base + 0x54, base + 0x64, base + 0x74, base + 0x84, fl);
    sq_pushbool_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407accd0 symbol=SqPushElapsedSeconds status=cleaned name=SqPushElapsedSeconds subsys=client_entities
extern "C" s32 SqPushElapsedSeconds(SQVMW7* vm)
{
    u32 elapsed = g_uBaseTimeW7;
    if (!g_bTimePausedW7)
        elapsed += GetTimeMs_w7() - g_uStartTimeW7;
    sq_pushint_inline(vm, static_cast<s32>(elapsed / 1000u));
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ad2d0 symbol=SqPushClientSys648Checked status=cleaned name=SqPushClientSys648Checked subsys=client_entities
extern "C" s32 SqPushClientSys648Checked(SQVMW7* vm)
{
    s32 val;
    if (!reinterpret_cast<bool(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0x628 / 8])(g_pClientSysW7))
    {
        Warning_w7("GetTeam(): not connected to a server");
        val = 0;
    }
    else
    {
        val = reinterpret_cast<s32(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0x648 / 8])(g_pClientSysW7);
    }
    sq_pushint_inline(vm, val);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1406a5c70 symbol=SqPushEntFloat67afc0 status=cleaned name=SqPushEntFloat67afc0 subsys=client_entities
extern "C" s32 SqPushEntFloat67afc0(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7* sb = vm->_stackbase;
    float f = (sb[1]._type == 0x5000004u) ? sb[1]._flFloat : static_cast<float>(sb[1]._nInteger);
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = CallEnt67afc0_w7(pEnt, f);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407a3c10 symbol=SqCreateNode720b40 status=cleaned name=SqCreateNode720b40 subsys=client_entities
extern "C" s32 SqCreateNode720b40(SQVMW7* vm)
{
    u8* sb = reinterpret_cast<u8*>(vm->_stackbase);
    s32 flag = vm->_stackbase[4]._nInteger;
    CNode30W7* node = GetNode720b40_w7(sb + 0x14, sb + 0x24, sb + 0x34);
    s32 ret;
    if (!node)
        ret = -1;
    else
    {
        node->m_nFlag = (flag != 0);
        SQObjectW7 obj;
        obj._type = 0x800u;
        obj._flags = 0;
        obj._pPtr = reinterpret_cast<void*>(static_cast<u64>(static_cast<u32>(node->m_nId)));
        sq_push_obj(vm, obj);
        ret = 1;
    }
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}
} // namespace Sec_w7_client_sq_natives_7

// ===========================================================================
namespace Sec_w7_client_sq_natives_8
{
// Client Squirrel native bindings (batch 8).

namespace Inner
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

}
using namespace Inner; // namespace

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
} // namespace Sec_w7_client_sq_natives_8

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native bindings (batch 9)
// ---------------------------------------------------------------------------

struct SQObjectW9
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

struct SQVecObjW9
{
    u32   _type;
    float x, y, z;
};

struct SQRefCountedW9
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedStateW9
{
    u8  pad0[0x4428];
    void* _lasterror; // +0x4428
    u8  pad_4430[0x8];
    s32 _hasError;    // +0x4438
};

struct SQVMW9
{
    u8  pad0[0x58];
    SQObjectW9* _stackbase;      // +0x58
    SQSharedStateW9* _sharedstate; // +0x60
    u8  pad_68[0x10];
    u32 _top;                    // +0x78
    u8  pad_7c[0xc];
    SQObjectW9* _stack;          // +0x88
};

struct SQStrW9
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct Vec3W9
{
    float x, y, z;
};

struct CDefRecW9
{
    u8 pad_000[0x684];
    float m_flVal; // +0x684
};

struct CDefSlotW9
{
    u8 pad_00[0x10];
    CDefRecW9* m_pRec; // +0x10
};

struct CEntSubW9
{
    u8 pad_00[0x34];
    u16 m_nDefIdx; // +0x34
};

struct CEntSubFlagW9
{
    u8 pad_00[0x74];
    u32 m_fFlags; // +0x74
};

struct CEntSubVecW9
{
    float m_flScale; // +0x00
    Vec3W9 m_vA;     // +0x04
    Vec3W9 m_vB;     // +0x10
};

struct CEntWrapW9
{
    void** vftable;
    void*  m_pSub;   // +0x08
};

struct CEntStatW9
{
    u8 pad_000[0x3e0];
    s32 m_nCur; // +0x3e0
    u8 pad_3e4[0x12c];
    s32 m_nMax; // +0x510
};

struct CEntBoolW9
{
    void** vftable;
    u8 pad_0008[0x3a8a];
    u8 m_bFlag2; // +0x3a92
    u8 m_bFlag3; // +0x3a93
};

struct CEntIdW9
{
    void** vftable;
    u32 m_nId; // +0x08
};

struct CEntFlag520W9
{
    u8 pad_000[0x394];
    u32 m_fFlags; // +0x394
    u8 pad_398[0x188];
    u8 m_bReady;  // +0x520
};

struct CEntIdxW9
{
    void** vftable;
    u8 pad_0008[0x1a2c];
    s32 m_nSlot; // +0x1a34
};

struct CStateEntryW9
{
    u8 pad_000[0xf8c];
    s32 m_nState; // +0xf8c
    u8 pad_f90[0xb38];
};

static inline s32 sq_getint9(const SQObjectW9& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloat9(const SQObjectW9& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline void sq_pushobj9(SQVMW9* vm, const SQObjectW9& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW9* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedW9* pOld = static_cast<SQRefCountedW9*>(pSlot->_pPtr);
        *pSlot = obj;
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vftable[1])(pOld);
    }
    else
    {
        *pSlot = obj;
    }
}

static inline s32 sq_ret9(SQVMW9* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    extern void sq9_throw(void* pErr, SQVMW9* vm);
    sq9_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C"
{
    extern u8 g_ScriptDamageInfoTag_142317F20[];
    extern u8 g_ClientEntityTag_141F30CF0[];
    extern u8 g_TagObjW9[];
    extern u16 g_InvalidDefIdxW9;
    extern CDefSlotW9* g_pDefTableW9;
    extern CStateEntryW9* g_pStateTableW9;
    extern u32 g_nSavedIdW9;
    extern Vec3W9 g_vDefaultW9;

    void* sq9_cast(SQVMW9* vm, SQObjectW9* pObj, void* pTag);
    void* sq9_cast_raw(void* unused, SQObjectW9* pObj, void* pTag);
    void sq9_throw(void* pErr, SQVMW9* vm);
    void sq9_warn(const char* fmt, ...);
    void sq9_pushbool(SQVMW9* vm, bool bVal);
    void sq9_pushstr(SQVMW9* vm, const char* s, s32 len);
    bool sq9_getctx(SQVMW9* vm, void** ppOut);

    void fn_702cc0(void* pEnt, s32 a);
    void fn_8b3b60(void* pEnt, const char* s, SQObjectW9* pOpt);
    void fn_7fb480(s32 a, s32 b, void* pEnt);
    void fn_702c30(s32 a, const float* pVec, void* pEnt, s32 b);
    void fn_774880(void* pEnt, s32 a, const char* s1, const char* s2, s32 b);
    void fn_8744d0(void* pEnt, float a, float b, float c, float d);
    void fn_7fb800(s32 a, s32 b, void* pEnt, s32 c, s32 d, const float* pVec);
    void fn_8ce600(void* pEnt, s32 a, s32 b, s32 c, float f1, float f2, s32 d);
    const char* fn_7fa250(void* pEnt);
    void* fn_7719c0(void* pEnt, const char* s);
    void sq9_pushobjptr(SQVMW9* vm, void* pObj);
    bool fn_8ba680(void* pEnt, const float* pA, const float* pB);
    bool fn_89d1b0(void* pEnt, s32 a);
    bool fn_89d530(void* pEnt, s32 a, bool b);
    void fn_87a9b0(void* pCtx, void* pEnt, s32 a, s32 b);
    void fn_7cdfa0(void* pCtx, void* pEnt, float a, float b, const char* s);
    bool fn_871f30(void* pEnt, float a, float b, float c);
    void fn_690000(void* pCtx, void* pEnt, float a, bool b, s32 c, float d);
    float fn_874250(void* pEnt, const float* pVec, float f1, float f2);
}

extern "C" {

// @decomp va=0x14082b110 symbol=Client_GetDefFloatW9 status=cleaned name=Client_GetDefFloatW9 subsys=client_entities
float Client_GetDefFloatW9(SQObjectW9* pObj)
{
    if (pObj)
    {
        CEntWrapW9* pEnt = static_cast<CEntWrapW9*>(sq9_cast_raw(pObj, pObj, g_ScriptDamageInfoTag_142317F20));
        if (pEnt)
        {
            CEntSubW9* pSub = static_cast<CEntSubW9*>(pEnt->m_pSub);
            if (pSub && pSub->m_nDefIdx != g_InvalidDefIdxW9)
            {
                CDefRecW9* pRec = g_pDefTableW9[pSub->m_nDefIdx].m_pRec;
                if (pRec)
                    return pRec->m_flVal;
            }
            return 1.0f;
        }
    }
    sq9_warn("first parameter is not a ScriptDamageInfo object");
    return 0.0f;
}

// @decomp va=0x140848d50 symbol=SqClient_848D50 status=cleaned name=SqClient_848D50 subsys=client_entities
s32 SqClient_848D50(SQVMW9* vm)
{
    SQObjectW9* sb = vm->_stackbase;
    SQObjectW9 obj = sb[3];
    void* pEnt = sq9_cast(vm, &obj, g_ClientEntityTag_141F30CF0);
    sb = vm->_stackbase;
    s32 a2 = sq_getint9(sb[2]);
    s32 a1 = sq_getint9(sb[1]);
    fn_7fb480(a1, a2, pEnt);
    return sq_ret9(vm, 0);
}

// @decomp va=0x140849150 symbol=SqClient_849150 status=cleaned name=SqClient_849150 subsys=client_entities
s32 SqClient_849150(SQVMW9* vm)
{
    SQObjectW9 obj = vm->_stackbase[1];
    const char* s = fn_7fa250(sq9_cast(vm, &obj, g_ClientEntityTag_141F30CF0));
    sq9_pushstr(vm, s, -1);
    return sq_ret9(vm, 1);
}

// @decomp va=0x1408fc470 symbol=SqClient_8FC470 status=cleaned name=SqClient_8FC470 subsys=client_entities
s32 SqClient_8FC470(SQVMW9* vm)
{
    SQObjectW9 obj = vm->_stackbase[1];
    CEntIdW9* pEnt = static_cast<CEntIdW9*>(sq9_cast(vm, &obj, g_ClientEntityTag_141F30CF0));
    if (pEnt && reinterpret_cast<bool (*)(void*)>(pEnt->vftable[0x518 / 8])(pEnt))
        g_nSavedIdW9 = pEnt->m_nId;
    else
        sq9_warn("Given ent is not a player_waypoint.");
    return sq_ret9(vm, 0);
}

// @decomp va=0x140843c30 symbol=SqClient_843C30 status=cleaned name=SqClient_843C30 subsys=client_entities
s32 SqClient_843C30(SQVMW9* vm)
{
    SQObjectW9 obj = vm->_stackbase[1];
    Vec3W9 v;
    if (obj._type != 0x1000001u)
    {
        CEntWrapW9* pEnt = static_cast<CEntWrapW9*>(sq9_cast(vm, &obj, g_ScriptDamageInfoTag_142317F20));
        if (pEnt)
        {
            CEntSubVecW9* pSub = static_cast<CEntSubVecW9*>(pEnt->m_pSub);
            v.x = pSub->m_flScale * pSub->m_vA.x;
            v.y = pSub->m_flScale * pSub->m_vA.y;
            v.z = pSub->m_flScale * pSub->m_vA.z;
            goto push;
        }
    }
    sq9_warn("first parameter is not a ScriptDamageInfo object");
    v = g_vDefaultW9;
push:
    SQVecObjW9* pRet = reinterpret_cast<SQVecObjW9*>(&obj);
    pRet->_type = 0x40000u;
    pRet->x = v.x;
    pRet->y = v.y;
    pRet->z = v.z;
    sq_pushobj9(vm, obj);
    return sq_ret9(vm, 1);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native bindings (batch 10)
// ---------------------------------------------------------------------------

struct SQObjectW10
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

struct SQVecObjW10
{
    u32   _type;
    float x, y, z;
};

struct SQRefCountedW10
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedStateW10
{
    u8    pad0[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVMW10
{
    u8               pad0[0x58];
    SQObjectW10*     _stackbase;   // +0x58
    SQSharedStateW10* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;         // +0x78
    u8               pad_7c[0xc];
    SQObjectW10*     _stack;       // +0x88
};

struct SQStrW10
{
    u8   pad0[0x40];
    char m_szValue[1];
};

struct Vec3W10
{
    float x, y, z;
};

struct CDefRecW10
{
    u8 pad_000[0x26d];
    u8 m_bFlag; // +0x26d
};

struct CDefSlotW10
{
    u8 pad_00[0x10];
    CDefRecW10* m_pRec; // +0x10
};

struct CEntSubW10
{
    u8 pad_00[0x34];
    u16 m_nDefIdx; // +0x34
};

struct CEntWrapW10
{
    void** vftable;
    CEntSubW10* m_pSub; // +0x08
};

struct CConVarW10
{
    u8 pad_00[0x58];
    const char* m_pszString; // +0x58
};

struct CSysSlotW10
{
    u8    pad_00[0x08];
    float m_flVal; // +0x08
    u8    pad_0c[0x01];
    u8    m_bValid;// +0x0d
    u8    pad_0e[0x02];
};

static inline s32 sq_getint10(const SQObjectW10& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloat10(const SQObjectW10& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline float sq_optfloat10(const SQObjectW10& o, float defVal)
{
    float v = defVal;
    if (o._type & 0x04000000u)
        v = (o._type == 0x5000002u) ? static_cast<float>(o._nInteger) : o._flFloat;
    return v;
}

static inline void sq_pushobj10(SQVMW10* vm, const SQObjectW10& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW10* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedW10* pOld = static_cast<SQRefCountedW10*>(pSlot->_pPtr);
        *pSlot = obj;
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vftable[1])(pOld);
    }
    else
    {
        *pSlot = obj;
    }
}

static inline s32 sq_ret10(SQVMW10* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    extern void sq10_throw(void* pErr, SQVMW10* vm);
    sq10_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C"
{
    extern u8 g_TagEntW10[];
    extern u16 g_InvalidDefIdxW10;
    extern CDefSlotW10* g_pDefTableW10;
    extern const char g_szErrW10[];
    extern const char g_szErr2W10[];
    extern void* g_pMgr8F9W10;
    extern void* g_pMgr7B1W10;
    extern u8 g_bFlag7ADW10;
    extern u32 g_nCVarFlagsW10;
    extern CConVarW10* g_pCVarStrW10;
    extern const char g_szDefaultA[];
    extern const char g_szDefaultB[];
    extern const char g_szCVarNameW10[];
    extern u8 g_bReset7B1W10;
    extern u8 g_Arr6B2W10[];
    extern Vec3W10 g_VecZeroW10;
    extern void* g_pGlobalArgW10;

    void* sq10_cast(void* unused, SQObjectW10* pObj, void* pTag);
    void sq10_throw(void* pErr, SQVMW10* vm);
    void sq10_warn(const char* fmt, ...);

    void fn_7529b0(const char* s1, s32 a, s32 b, s32 c, s32 d, s32 e, const char* s2, s32 f, bool g, bool h, bool i);
    void fn_7528d0(const char* s1, s32 a, s32 b, s32 c, s32 d, const char* s2, s32 e, bool f, bool g, bool h);
    void fn_430a30(Vec3W10* pOut, void* pArg);
    float fn_c5bd80(float a, float b, float c, float d, float e);
    Vec3W10* fn_c5bed0(Vec3W10* pOut, float a, float b, float c, const float* v0, const float* v1);
    Vec3W10* fn_7158c0(Vec3W10* pOut, const Vec3W10* pIn);
}

extern "C" {

// @decomp va=0x1407b2770 symbol=SqClient_7B2770 status=cleaned name=SqClient_7B2770 subsys=client_entities
s32 SqClient_7B2770(SQVMW10* vm)
{
    SQObjectW10* sb = vm->_stackbase;
    s32 i8 = sq_getint10(sb[8]);
    s32 i6 = sq_getint10(sb[6]);
    s32 i5 = sq_getint10(sb[5]);
    s32 i4 = sq_getint10(sb[4]);
    s32 i3 = sq_getint10(sb[3]);
    s32 i2 = sq_getint10(sb[2]);
    bool b11 = sb[11]._nInteger != 0;
    SQStrW10* s7 = static_cast<SQStrW10*>(sb[7]._pPtr);
    bool b10 = sb[10]._nInteger != 0;
    bool b9 = sb[9]._nInteger != 0;
    SQStrW10* s1 = static_cast<SQStrW10*>(sb[1]._pPtr);
    fn_7529b0(s1->m_szValue, i2, i3, i4, i5, i6, s7->m_szValue, i8, b9, b10, b11);
    return sq_ret10(vm, 0);
}

// @decomp va=0x1407b28b0 symbol=SqClient_7B28B0 status=cleaned name=SqClient_7B28B0 subsys=client_entities
s32 SqClient_7B28B0(SQVMW10* vm)
{
    SQObjectW10* sb = vm->_stackbase;
    s32 i7 = sq_getint10(sb[7]);
    s32 i5 = sq_getint10(sb[5]);
    s32 i4 = sq_getint10(sb[4]);
    s32 i3 = sq_getint10(sb[3]);
    s32 i2 = sq_getint10(sb[2]);
    bool b10 = sb[10]._nInteger != 0;
    SQStrW10* s6 = static_cast<SQStrW10*>(sb[6]._pPtr);
    bool b9 = sb[9]._nInteger != 0;
    bool b8 = sb[8]._nInteger != 0;
    SQStrW10* s1 = static_cast<SQStrW10*>(sb[1]._pPtr);
    fn_7528d0(s1->m_szValue, i2, i3, i4, i5, s6->m_szValue, i7, b8, b9, b10);
    return sq_ret10(vm, 0);
}

// @decomp va=0x1408f9510 symbol=SqClient_8F9510 status=cleaned name=SqClient_8F9510 subsys=client_entities
s32 SqClient_8F9510(SQVMW10* vm)
{
    SQObjectW10* sb = vm->_stackbase;
    float f8 = sq_getfloat10(sb[8]);
    s32 i6 = sq_getint10(sb[6]);
    s32 i5 = sq_getint10(sb[5]);
    s32 i4 = sq_getint10(sb[4]);
    s32 i3 = sq_getint10(sb[3]);
    if (g_pMgr8F9W10)
    {
        void** vtbl = *reinterpret_cast<void***>(g_pMgr8F9W10);
        reinterpret_cast<void (*)(void*, float*, float*, s32, s32, s32, s32, bool, float)>(vtbl[0xd0 / 8])(
            g_pMgr8F9W10,
            reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x14),
            reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x24),
            i3, i4, i5, i6, sb[7]._nInteger != 0, f8);
    }
    return sq_ret10(vm, 0);
}

// @decomp va=0x1408f9610 symbol=SqClient_8F9610 status=cleaned name=SqClient_8F9610 subsys=client_entities
s32 SqClient_8F9610(SQVMW10* vm)
{
    SQObjectW10* sb = vm->_stackbase;
    float f7 = sq_getfloat10(sb[7]);
    s32 i5 = sq_getint10(sb[5]);
    s32 i4 = sq_getint10(sb[4]);
    s32 i3 = sq_getint10(sb[3]);
    if (g_pMgr8F9W10)
    {
        void** vtbl = *reinterpret_cast<void***>(g_pMgr8F9W10);
        reinterpret_cast<void (*)(void*, float*, float*, s32, s32, s32, bool, float)>(vtbl[0x28 / 8])(
            g_pMgr8F9W10,
            reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x14),
            reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x24),
            i3, i4, i5, sb[6]._nInteger != 0, f7);
    }
    return sq_ret10(vm, 0);
}

// @decomp va=0x1407adfe0 symbol=SqClient_7ADFE0 status=cleaned name=SqClient_7ADFE0 subsys=client_entities
s32 SqClient_7ADFE0(SQVMW10* vm)
{
    s32 val;
    if (!g_bFlag7ADW10)
        val = -1;
    else
    {
        const char* s;
        if (g_nCVarFlagsW10 & 0x1000u)
            s = g_szDefaultA;
        else
            s = g_pCVarStrW10->m_pszString ? g_pCVarStrW10->m_pszString : g_szDefaultB;
        val = (s[0] != '\0') ? 1 : 0;
    }
    SQObjectW10 ret;
    ret._type = 0x5000002u;
    ret._flags = 0;
    ret._pPtr = nullptr;
    ret._nInteger = val;
    sq_pushobj10(vm, ret);
    return sq_ret10(vm, 1);
}

// @decomp va=0x1408f6c60 symbol=SqClient_8F6C60 status=cleaned name=SqClient_8F6C60 subsys=client_entities
s32 SqClient_8F6C60(SQVMW10* vm)
{
    SQObjectW10* sb = vm->_stackbase;
    float f5 = sq_getfloat10(sb[5]);
    float f4 = sq_getfloat10(sb[4]);
    float f3 = sq_getfloat10(sb[3]);
    float f2 = sq_getfloat10(sb[2]);
    float f1 = sq_getfloat10(sb[1]);
    SQObjectW10 ret;
    ret._type = 0x5000004u;
    ret._flags = 0;
    ret._pPtr = nullptr;
    ret._flFloat = fn_c5bd80(f1, f2, f3, f4, f5);
    sq_pushobj10(vm, ret);
    return sq_ret10(vm, 1);
}

// @decomp va=0x1408f6a00 symbol=SqClient_8F6A00 status=cleaned name=SqClient_8F6A00 subsys=client_entities
s32 SqClient_8F6A00(SQVMW10* vm)
{
    SQObjectW10* sb = vm->_stackbase;
    float f3 = sq_getfloat10(sb[3]);
    float f2 = sq_getfloat10(sb[2]);
    float f1 = sq_getfloat10(sb[1]);
    Vec3W10 out;
    fn_c5bed0(
        &out, f1, f2, f3,
        reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x44),
        reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x54));
    SQVecObjW10 ret;
    ret._type = 0x40000u;
    ret.x = out.x;
    ret.y = out.y;
    ret.z = out.z;
    sq_pushobj10(vm, *reinterpret_cast<SQObjectW10*>(&ret));
    return sq_ret10(vm, 1);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native bindings (batch 11)
// ---------------------------------------------------------------------------

struct SQObjectW11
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

struct SQRefCountedW11
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedStateW11
{
    u8    pad0[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVMW11
{
    u8               pad0[0x58];
    SQObjectW11*     _stackbase;    // +0x58
    SQSharedStateW11* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;          // +0x78
    u8               pad_7c[0xc];
    SQObjectW11*     _stack;        // +0x88
};

static inline s32 sq_getint11(const SQObjectW11& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloat11(const SQObjectW11& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline float sq_optfloat11(const SQObjectW11& o)
{
    float v;
    if (o._type & 0x04000000u)
        v = (o._type == 0x5000002u) ? static_cast<float>(o._nInteger) : o._flFloat;
    return v;
}

static inline s32 sq_optint11(const SQObjectW11& o)
{
    s32 v;
    if (o._type & 0x04000000u)
        v = (o._type == 0x5000004u) ? static_cast<s32>(o._flFloat) : o._nInteger;
    return v;
}

static inline void sq_pushobj11(SQVMW11* vm, const SQObjectW11& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW11* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedW11* pOld = static_cast<SQRefCountedW11*>(pSlot->_pPtr);
        *pSlot = obj;
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vftable[1])(pOld);
    }
    else
    {
        *pSlot = obj;
    }
}

static inline s32 sq_ret11(SQVMW11* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    extern void sq11_throw(void* pErr, SQVMW11* vm);
    sq11_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

struct CVRefW11
{
    void** vftable;
    u8    pad_08[0x20];
    float m_flVal; // +0x28
    s32   m_nVal;  // +0x2c
};

struct CVBaseW11
{
    u8       pad_00[0x40];
    CVRefW11 m_Self; // +0x40
};

struct CPlayerSlotW11
{
    u8  pad_00[0x38];
    s32 m_nIdx; // +0x38
};

struct ICVarMgrW11
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual CVBaseW11* FindVar(const char* name) = 0; // +0x80
};

extern "C"
{
    extern void* g_pSys8F1W11;
    extern ICVarMgrW11* g_pCVarMgrW11;
    extern CVBaseW11 g_CVBaseAW11;
    extern CVBaseW11 g_CVBaseBW11;
    extern CVRefW11 g_CVNullW11;
    extern u8 g_bCVWarnW11;
    extern const char g_szCVNameAW11[];
    extern const char g_szCVNameBW11[];
    extern const char g_szErrW11[];
    extern SQObjectW11 g_GlobalObjW11;
    extern u32 g_nLocalIdW11;
    extern s32 g_nSlotIdsW11[2];
    extern CPlayerSlotW11* g_pSlotTableW11[];
    extern CPlayerSlotW11* g_pFallbackAW11;
    extern CPlayerSlotW11* g_pFallbackBW11;
    extern CPlayerSlotW11* g_pCompareW11;
    extern u8 g_bFlagsTableW11[];

    void sq11_throw(void* pErr, SQVMW11* vm);
    void sq11_pushbool(SQVMW11* vm, bool bVal);
    void sq11_warn(const char* fmt, ...);
    u32 sq11_getid();
    float fn_8cc1a0(float a, float b, float c);
    void fn_7841d0(SQVMW11* vm, s32 idx, SQObjectW11* pObj, s32 a, bool b);
    s32 fn_7841d0_ret(SQVMW11* vm, s32 idx, SQObjectW11* pObj, s32 a, bool b);
}

static inline CPlayerSlotW11* GetLocalSlotW11()
{
    u32 isAlt = (sq11_getid() != g_nLocalIdW11) ? 1u : 0u;
    s32 off = g_nSlotIdsW11[isAlt];
    if (off != 0)
    {
        CPlayerSlotW11* p = g_pSlotTableW11[off + (isAlt << 9)];
        if (p)
            return p;
    }
    return !isAlt ? g_pFallbackBW11 : g_pFallbackAW11;
}

static inline CVRefW11* ResolveCVarW11(const char* name, CVBaseW11* pDefault)
{
    CVBaseW11* pBase = g_pCVarMgrW11 ? g_pCVarMgrW11->FindVar(name) : pDefault;
    CVRefW11* pRef = pBase ? &pBase->m_Self : nullptr;
    if (!pRef)
        pRef = &g_CVNullW11;
    if (pRef == &g_CVNullW11 && !g_pCVarMgrW11 && g_bCVWarnW11)
        g_bCVWarnW11 = 0;
    return pRef;
}

extern "C" {

// @decomp va=0x1408f1580 symbol=SqClient_8F1580 status=cleaned name=SqClient_8F1580 subsys=client_entities
s32 SqClient_8F1580(SQVMW11* vm)
{
    SQObjectW11* sb = vm->_stackbase;
    float f = sq_optfloat11(sb[1]);
    void* pSys = g_pSys8F1W11;
    SQObjectW11 ret;
    ret._pPtr = nullptr;
    ret._type = 0x5000004u;
    ret._flags = 0;
    ret._flFloat = (*reinterpret_cast<float (**)(void*, float, float)>(*reinterpret_cast<void***>(pSys) + 2))(pSys, 0.0f, f);
    sq_pushobj11(vm, ret);
    return sq_ret11(vm, 1);
}

// @decomp va=0x1407a62a0 symbol=SqClient_7A62A0 status=cleaned name=SqClient_7A62A0 subsys=client_entities
s32 SqClient_7A62A0(SQVMW11* vm)
{
    SQObjectW11* sb = vm->_stackbase;
    u32 idx = static_cast<u32>(sq_optint11(sb[1]));
    s32 res;
    if (idx <= 0x8au)
    {
        SQObjectW11 obj = sb[2];
        res = fn_7841d0_ret(vm, idx, &obj, 1, false);
    }
    else
    {
        sq11_warn(g_szErrW11);
        res = -1;
    }
    return sq_ret11(vm, res);
}

// @decomp va=0x1407a6460 symbol=SqClient_7A6460 status=cleaned name=SqClient_7A6460 subsys=client_entities
s32 SqClient_7A6460(SQVMW11* vm)
{
    SQObjectW11* sb = vm->_stackbase;
    u32 idx = static_cast<u32>(sq_optint11(sb[1]));
    s32 res;
    if (idx <= 0x8au)
    {
        SQObjectW11 obj = sb[2];
        res = fn_7841d0_ret(vm, idx, &obj, 1, true);
    }
    else
    {
        sq11_warn(g_szErrW11);
        res = -1;
    }
    return sq_ret11(vm, res);
}

// @decomp va=0x1407a6180 symbol=SqClient_7A6180 status=cleaned name=SqClient_7A6180 subsys=client_entities
s32 SqClient_7A6180(SQVMW11* vm)
{
    SQObjectW11* sb = vm->_stackbase;
    u32 idx = static_cast<u32>(sq_optint11(sb[1]));
    s32 res;
    if (idx <= 0x8au)
    {
        SQObjectW11 obj = sb[2];
        res = fn_7841d0_ret(vm, idx, &obj, 0, false);
    }
    else
    {
        sq11_warn(g_szErrW11);
        res = -1;
    }
    return sq_ret11(vm, res);
}

// @decomp va=0x1407a63d0 symbol=SqClient_7A63D0 status=cleaned name=SqClient_7A63D0 subsys=client_entities
s32 SqClient_7A63D0(SQVMW11* vm)
{
    SQObjectW11* sb = vm->_stackbase;
    u32 idx = static_cast<u32>(sq_optint11(sb[1]));
    s32 res;
    if (idx <= 0x8au)
    {
        SQObjectW11 obj = sb[2];
        res = fn_7841d0_ret(vm, idx, &obj, 0, true);
    }
    else
    {
        sq11_warn(g_szErrW11);
        res = -1;
    }
    return sq_ret11(vm, res);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native bindings (batch 12)
// ---------------------------------------------------------------------------

struct SQObjectW12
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

struct SQVecObjW12
{
    u32   _type;
    float x, y, z;
};

struct SQRefCountedW12
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedStateW12
{
    u8    pad0[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVMW12
{
    u8               pad0[0x58];
    SQObjectW12*     _stackbase;    // +0x58
    SQSharedStateW12* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;          // +0x78
    u8               pad_7c[0xc];
    SQObjectW12*     _stack;        // +0x88
};

static inline s32 sq_getint12(const SQObjectW12& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloat12(const SQObjectW12& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline s32 sq_optint12(const SQObjectW12& o)
{
    s32 v;
    if (o._type & 0x04000000u)
        v = (o._type == 0x5000004u) ? static_cast<s32>(o._flFloat) : o._nInteger;
    return v;
}

static inline float sq_optfloat12(const SQObjectW12& o)
{
    float v;
    if (o._type & 0x04000000u)
        v = (o._type == 0x5000002u) ? static_cast<float>(o._nInteger) : o._flFloat;
    return v;
}

static inline void sq_pushobj12(SQVMW12* vm, const SQObjectW12& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectW12* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedW12* pOld = static_cast<SQRefCountedW12*>(pSlot->_pPtr);
        *pSlot = obj;
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vftable[1])(pOld);
    }
    else
    {
        *pSlot = obj;
    }
}

static inline s32 sq_ret12(SQVMW12* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    extern void sq12_throw(void* pErr, SQVMW12* vm);
    sq12_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

struct CNode7A3W12
{
    s32   m_nId;    // +0x00
    u8    pad_04[0x2c];
    s32   m_nType;  // +0x30
    float m_flA;    // +0x34
    float m_flB;    // +0x38
    float m_flC;    // +0x3c
    u8    pad_40[0x30];
    float m_flD;    // +0x70
};

struct CSlot6B2W12
{
    u8 pad_00[0x15];
    u8 m_bValid;
};

struct CBaseTbl6B2W12
{
    u8  pad_000[0x210];
    s32 m_nSlots[3]; // +0x210
};

struct CPlayerIdx7A6W12
{
    u8  pad_00[0x38];
    s32 m_nIdx; // +0x38
};

struct CEventMsg848W12
{
    void* fn;
    u8    bVal;
    u8    pad_09[7];
};

extern "C"
{
    extern u8 g_TagEntW12[];
    extern u8 g_Arr6B2W12[];
    extern CBaseTbl6B2W12 g_Tbl6B2W12;
    extern const char g_szErrAW12[];
    extern const char g_szErrBW12[];
    extern const char g_szErrCW12[];
    extern u8 g_bFlag848W12;
    extern u8* g_pPlayers7A6W12[];
    extern const char g_szTag7A6W12[];

    void* sq12_cast(SQVMW12* vm, SQObjectW12* pObj, void* pTag);
    void sq12_throw(void* pErr, SQVMW12* vm);
    void sq12_warn(const char* fmt, ...);
    void sq12_pushbool(SQVMW12* vm, bool bVal);
    void sq12_pushint(SQVMW12* vm, s32 v);
    void sq12_pushent(SQVMW12* vm, void* pEnt);

    CNode7A3W12* fn_720b40_w12(const float* a, const float* b, const float* c);
    bool fn_720cb0_w12(float a, float b, float c);
    void* fn_9cd1a0_w12(const float* v0, float f1, float f2, const float* v1, float f3, float f4, float f5, void* pEnt);
    CPlayerIdx7A6W12* fn_c44b60_w12();
    s32 fn_7840a0_w12(SQVMW12* vm, void* pDst, SQObjectW12* pObj, bool bFlag, bool bZero, const char* sTag, s32 idx);
    void* fn_3de660_w12(void* pFn, s32 sz, s32 align);
    void fn_3df1b0_w12(s32 sz);
    void fn_848b60_cb();
    void fn_848b60_vt();
}

extern "C" {

// @decomp va=0x1408f8070 symbol=SqClient_8F8070 status=cleaned name=SqClient_8F8070 subsys=client_entities
s32 SqClient_8F8070(SQVMW12* vm)
{
    SQObjectW12 obj = vm->_stackbase[8];
    void* pEnt = sq12_cast(vm, &obj, g_TagEntW12);
    SQObjectW12* sb = vm->_stackbase;
    float f7 = sq_getfloat12(sb[7]);
    float f6 = sq_getfloat12(sb[6]);
    float f5 = sq_getfloat12(sb[5]);
    float f3 = sq_getfloat12(sb[3]);
    float f2 = sq_getfloat12(sb[2]);
    void* pRes = fn_9cd1a0_w12(
        reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x14),
        f2, f3,
        reinterpret_cast<float*>(reinterpret_cast<u8*>(sb) + 0x44),
        f5, f6, f7, pEnt);
    sq12_pushent(vm, pRes);
    return sq_ret12(vm, 1);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity leaf helpers (batch 2)
// ---------------------------------------------------------------------------

struct Vec3L2
{
    float x, y, z;
};

struct Vec4L2
{
    float x, y, z, w;
};

struct GlobalsTimeL2
{
    u8    pad_00[0x10];
    s32   framecount; // +0x10
};

struct CvarIntL2
{
    u8  pad_00[0x6c];
    s32 value; // +0x6c
};

struct EntNormL2
{
    u8    pad_00[0x1bb4];
    Vec3L2 m_vDir;       // +0x1bb4
    u8    pad_1bc0[0xc];
    s32   m_nStamp;      // +0x1bcc
    s32   m_bValid;      // +0x1bd0
};

struct WrapNormL2
{
    u8         pad_00[0x8];
    EntNormL2* m_pEnt; // +0x08
};

struct ClampWrapL2
{
    u8  pad_00[0x2240];
    u8* m_pData; // +0x2240
};

struct Mat3x4L2
{
    float m[3][4];
};

struct MatHostChildL2
{
    void** vtbl;
};

struct MatHostL2
{
    u8              pad_00[0x90];
    MatHostChildL2* m_pChild; // +0x90
};

struct ViewObjL2
{
    void** vtbl;
};

struct HudRectStateL2
{
    float x;
    float y;
    float scale;
    s32   a;
    s32   b;
    s32   c;
    s32   d;
    u8    active;
};

struct SQValL2
{
    union
    {
        u64 raw;
        s32 i;
    };
    u32 pad_08;
    u32 type;
};

struct NanInitL2
{
    s32   f_00;       // +0x00
    s32   f_04;       // +0x04
    s32   f_08;       // +0x08
    Vec3L2 v_0c;      // +0x0c
    Vec4L2 rows[3];   // +0x18
    s32   f_48;       // +0x48
};

struct SQRefCountedL2
{
    void** vtbl;
    u32    _uiRef;
};

struct SQObjL2
{
    u32 _type;
    u32 _flags;
    union
    {
        u64   _raw;
        void* _pPtr;
    };
};

struct SQSharedStateL2
{
    u8    pad_00[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVML2
{
    u8               pad_00[0x58];
    SQObjL2*         _stackbase;   // +0x58
    SQSharedStateL2* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;         // +0x78
    u8               pad_7c[0xc];
    SQObjL2*         _stack;       // +0x88
};

struct SQStrL2
{
    u8   pad_00[0x40];
    char m_szValue[1];
};

struct SQHandleResL2
{
    u64 handle;
    u32 pad_08;
    u16 pad_0c;
    u16 kind; // +0x0e
};

struct SQVecObjL2
{
    u32   _type;
    float x, y, z;
};

extern "C"
{
    extern CvarIntL2*     g_pEnableNormL2;
    extern GlobalsTimeL2* g_pGlobalsL2;
    extern float          g_flEpsL2;
    extern Vec3L2         g_vGlobalDirL2;
    extern s32            g_nOffMaxL2;
    extern s32            g_nOffMinL2;
    extern Mat3x4L2       g_GlobalMatL2;
    extern HudRectStateL2 g_HudRectL2;
    extern s32            g_nHudZeroA_L2;
    extern s32            g_nHudZeroB_L2;
    extern s32            g_nHudZeroC_L2;
    extern s32            g_nHudZeroD_L2;
    extern u8             g_bHudActiveL2;
    extern float          g_flHudScaleL2;
    extern float          g_flHudXL2;
    extern float          g_flHudYL2;
    extern Vec3L2         g_vNanDefL2;
    extern const char     g_szEmptyL2[];
    extern const char     g_szErrFmtL2[];
    extern const char     g_szErrMsgL2[];

    void l2_sq_call(void* a0, void* a1, SQValL2* pArgs, s32 nArgs, void* a4, void* a5);
    void l2_sq_throw(void* pErr, SQVML2* vm);
    void l2_lookup_handle(SQHandleResL2* pOut, const char* s1, s32 flags, const char* s2);
    void l2_sq_report(const char* fmt, const char* msg, const char* s1, const char* s2);
    void l2_sq_push_str(SQVML2* vm, const char* s, s32 len);
    void l2_sq_vec_combine(SQVecObjL2* pOut, const float* pA, const float* pB);
    void l2_vec_to_angles(const Vec3L2* pVec, Vec3L2* pAng);
}

static inline s32 sq_retL2(SQVML2* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    l2_sq_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C" {

// @decomp va=0x1408f7540 symbol=SqClient_8F7540 status=cleaned name=SqClient_8F7540 subsys=client_entities
s32 SqClient_8F7540(SQVML2* vm)
{
    SQVecObjL2* sb = reinterpret_cast<SQVecObjL2*>(vm->_stackbase);
    SQVecObjL2 combined;
    l2_sq_vec_combine(&combined, &sb[1].x, &sb[2].x);
    Vec3L2 ang;
    l2_vec_to_angles(reinterpret_cast<const Vec3L2*>(&combined), &ang);
    combined._type = 0x00040000u;
    combined.x = ang.x;
    combined.y = ang.y;
    combined.z = ang.z;
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjL2* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedL2* pOld = static_cast<SQRefCountedL2*>(pSlot->_pPtr);
        *pSlot = *reinterpret_cast<SQObjL2*>(&combined);
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vtbl[1])(pOld);
    }
    else
    {
        *pSlot = *reinterpret_cast<SQObjL2*>(&combined);
    }
    return sq_retL2(vm, 1);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings (lower-half batch 1)
// ---------------------------------------------------------------------------

struct SQObj_A1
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

struct SQStr_A1
{
    u8   pad_00[0x40];
    char m_szValue[1];
};

struct SQShared_A1
{
    u8    pad_00[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x08];
    s32   _hasError;  // +0x4438
};

struct SQVM_A1
{
    u8           pad_00[0x58];
    SQObj_A1*    _stackbase;   // +0x58
    SQShared_A1* _sharedstate; // +0x60
};

struct CCEntry_A1
{
    u8 pad_00[0x08];
    u8 pad_08[0x04];
    u8 m_bFlag;   // +0x0c
    u8 m_bLoaded; // +0x0d
    u8 pad_0e[0x02];
};

struct CCMgr_A1
{
    CCEntry_A1 m_Entries[32]; // +0x000..+0x1ff
    u8         pad_200[0x10];
    s32        m_nSlots[3];   // +0x210..+0x21b
};

extern "C"
{
    extern CCMgr_A1  g_CCMgr_A1;
    extern void*     g_pPhaseShift_A1;
    extern s32       g_CCLayerSlots_A1[3];
    extern u8        g_Tag_69CFC0[];

    void  sq_a1_throw(void* pErr, SQVM_A1* vm);
    void  sq_a1_pushbool(SQVM_A1* vm, s32 bVal);
    bool  sq_a1_getent(SQVM_A1* vm, void** ppEnt);
    void  sq_a1_warn(const char* fmt, ...);

    void* CC_FindSlot_A1(CCMgr_A1* pMgr, const char* pszFmt, const char* pszName, s32 zero);
    s32   CC_Activate_A1(CCMgr_A1* pMgr, void* pSlot, bool bFlag);
    void  CC_ClearSlot_A1(CCMgr_A1* pMgr, s32 idx, bool bFlag);

    bool  Ent_6A3B40(void* pEnt, const char* s1, const char* s2);
}

static __forceinline s32 sq_getint_a1(const SQObj_A1& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static __forceinline float sq_getfloat_a1(const SQObj_A1& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static __forceinline s32 sq_ret_a1(SQVM_A1* vm, s32 n)
{
    SQShared_A1* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return n;
    sq_a1_throw(ss->_lasterror, vm);
    return -1;
}

extern "C" {

// @decomp va=0x1406b2850 symbol=CC_ScriptRegisterPhaseShift_W8 status=cleaned name=CColorCorrectionMgr::ScriptRegisterPhaseShift subsys=client_entities
s32 CC_ScriptRegisterPhaseShift_W8(SQVM_A1* vm)
{
    const char* pszName = static_cast<SQStr_A1*>(vm->_stackbase[1]._pPtr)->m_szValue;
    if (g_pPhaseShift_A1)
    {
        sq_a1_warn("PhaseShift colorcorrection has already been registered.\n");
        sq_a1_pushbool(vm, 0);
    }
    else
    {
        void* pSlot = CC_FindSlot_A1(&g_CCMgr_A1, "PHASE_SHIFT_COLORCORRECTION", pszName, 0);
        s32 status = CC_Activate_A1(&g_CCMgr_A1, pSlot, true);
        s32 bOk = 0;
        void* pRes = (status == 1) ? pSlot : nullptr;
        g_pPhaseShift_A1 = pRes;
        if (pRes)
            bOk = 1;
        sq_a1_pushbool(vm, bOk);
    }
    return sq_ret_a1(vm, 1);
}

// @decomp va=0x1406a3b40 symbol=SqEnt_6A3B40 status=cleaned name=sub_1406a3b40 subsys=client_entities
s32 SqEnt_6A3B40(SQVM_A1* vm)
{
    void* pEnt;
    if (!sq_a1_getent(vm, &pEnt))
        return -1;
    SQObj_A1* sb = vm->_stackbase;
    const char* s2 = static_cast<SQStr_A1*>(sb[2]._pPtr)->m_szValue;
    const char* s1 = static_cast<SQStr_A1*>(sb[1]._pPtr)->m_szValue;
    bool bRes = Ent_6A3B40(pEnt, s1, s2);
    sq_a1_pushbool(vm, bRes);
    return sq_ret_a1(vm, 1);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings (lower-half batch 2)
// ---------------------------------------------------------------------------

struct SQObj_A2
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

struct SQStr_A2
{
    u8   pad_00[0x40];
    char m_szValue[1];
};

struct SQRefCounted_A2
{
    void** vftable;
    u32    _uiRef;
};

struct SQShared_A2
{
    u8    pad_00[0x4050];
    u8    _gcList[0x3d8];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x08];
    s32   _hasError;  // +0x4438
};

struct SQVM_A2
{
    u8           pad_00[0x58];
    SQObj_A2*    _stackbase;   // +0x58
    SQShared_A2* _sharedstate; // +0x60
    u8           pad_68[0x10];
    u32          _top;         // +0x78
    u8           pad_7c[0x0c];
    SQObj_A2*    _stack;       // +0x88
};

struct SQReturnVal_A2
{
    u64 m_pObj;
    u32 m_pad8;
    u16 m_wFlags;
    u16 m_wTag;
};

struct CCEntry_A2
{
    u8    pad_00[0x08];
    float m_flWeight; // +0x08
    u8    m_bFlag;    // +0x0c
    u8    m_bLoaded;  // +0x0d
    u8    pad_0e[0x02];
};

struct CCMgr_A2
{
    u8         pad_00[0x08];
    CCEntry_A2 m_Entries[32];
};

extern "C"
{
    extern u8       g_CCRaw_A2[];
    extern u8       g_Tag_A2[];

    void  sq_a2_throw(void* pErr, SQVM_A2* vm);
    bool  sq_a2_getent(SQVM_A2* vm, void** ppEnt);
    void  sq_a2_warn(const char* fmt, ...);
    void* sq_a2_cast(SQVM_A2* vm, const SQObj_A2* pObj, void* pTag);
    void  sq_a2_pushret(SQVM_A2* vm, const void* pVal);
    void  sq_a2_gcadd(void* pGCList, void* pObj);
    void  sq_a2_free(void* pObj, s32 size);

    SQReturnVal_A2* Ent_6B1DB0(void* pEnt, SQReturnVal_A2* pOut, const char* pszName);
    s32   Ent_6B0380(void* pEnt, s32 idx, const char* pszName);
    float Ent_6AF5F0(void* pEnt, const char* s1, const char* s2);
    float Ent_6AF530(void* pEnt, const char* s1, const char* s2);
    void  Ent_6AEE40(void* pEnt, void* pTarget, float f2, float f3, const char* pszName);
    void  Ent_69CE70(void* pEnt, float f1, bool b2, s32 i3, float f4);
}

static __forceinline s32 sq_getint_a2(const SQObj_A2& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static __forceinline float sq_getfloat_a2(const SQObj_A2& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static __forceinline void sq_pushobj_a2(SQVM_A2* vm, const SQObj_A2& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObj_A2* dst = &vm->_stack[top];
    if (dst->_type & 0x08000000u)
    {
        SQRefCounted_A2* ref = static_cast<SQRefCounted_A2*>(dst->_pPtr);
        *dst = obj;
        if (--ref->_uiRef == 0)
            reinterpret_cast<void (*)(SQRefCounted_A2*)>(ref->vftable[1])(ref);
    }
    else
    {
        *dst = obj;
    }
}

static __forceinline void sq_pushret_a2(SQVM_A2* vm, SQReturnVal_A2 val)
{
    sq_a2_pushret(vm, &val);
    if (val.m_wTag == 0x23)
    {
        u32* pRef = reinterpret_cast<u32*>(val.m_pObj);
        if (pRef && (val.m_wFlags & 2))
        {
            if (*pRef & 0x08000000u)
                sq_a2_gcadd(vm->_sharedstate->_gcList, pRef);
            if (val.m_wFlags & 1)
                sq_a2_free(pRef, 8);
        }
    }
}

static __forceinline s32 sq_ret_a2(SQVM_A2* vm, s32 n)
{
    SQShared_A2* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return n;
    sq_a2_throw(ss->_lasterror, vm);
    return -1;
}

extern "C" {

// @decomp va=0x1406b1db0 symbol=SqEnt_6B1DB0 status=cleaned name=sub_1406b1db0 subsys=client_entities
s32 SqEnt_6B1DB0(SQVM_A2* vm)
{
    void* pEnt;
    if (!sq_a2_getent(vm, &pEnt))
        return -1;
    const char* pszName = static_cast<SQStr_A2*>(vm->_stackbase[1]._pPtr)->m_szValue;
    SQReturnVal_A2 tmp;
    sq_pushret_a2(vm, *Ent_6B1DB0(pEnt, &tmp, pszName));
    return sq_ret_a2(vm, 1);
}

// @decomp va=0x1406b0380 symbol=SqEnt_6B0380 status=cleaned name=sub_1406b0380 subsys=client_entities
s32 SqEnt_6B0380(SQVM_A2* vm)
{
    void* pEnt;
    if (!sq_a2_getent(vm, &pEnt))
        return -1;
    SQObj_A2* sb = vm->_stackbase;
    const char* pszName = static_cast<SQStr_A2*>(sb[2]._pPtr)->m_szValue;
    s32 idx = sq_getint_a2(sb[1]);
    SQObj_A2 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = Ent_6B0380(pEnt, idx, pszName);
    sq_pushobj_a2(vm, obj);
    return sq_ret_a2(vm, 1);
}

// @decomp va=0x1406af5f0 symbol=SqEnt_6AF5F0 status=cleaned name=sub_1406af5f0 subsys=client_entities
s32 SqEnt_6AF5F0(SQVM_A2* vm)
{
    void* pEnt;
    if (!sq_a2_getent(vm, &pEnt))
        return -1;
    SQObj_A2* sb = vm->_stackbase;
    const char* s2 = static_cast<SQStr_A2*>(sb[2]._pPtr)->m_szValue;
    const char* s1 = static_cast<SQStr_A2*>(sb[1]._pPtr)->m_szValue;
    SQObj_A2 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = Ent_6AF5F0(pEnt, s1, s2);
    sq_pushobj_a2(vm, obj);
    return sq_ret_a2(vm, 1);
}

// @decomp va=0x1406af530 symbol=SqEnt_6AF530 status=cleaned name=sub_1406af530 subsys=client_entities
s32 SqEnt_6AF530(SQVM_A2* vm)
{
    void* pEnt;
    if (!sq_a2_getent(vm, &pEnt))
        return -1;
    SQObj_A2* sb = vm->_stackbase;
    const char* s2 = static_cast<SQStr_A2*>(sb[2]._pPtr)->m_szValue;
    const char* s1 = static_cast<SQStr_A2*>(sb[1]._pPtr)->m_szValue;
    SQObj_A2 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = Ent_6AF530(pEnt, s1, s2);
    sq_pushobj_a2(vm, obj);
    return sq_ret_a2(vm, 1);
}

// @decomp va=0x14069ce70 symbol=SqEnt_69CE70 status=cleaned name=sub_14069ce70 subsys=client_entities
s32 SqEnt_69CE70(SQVM_A2* vm)
{
    void* pEnt;
    if (!sq_a2_getent(vm, &pEnt))
        return -1;
    SQObj_A2* sb = vm->_stackbase;
    float f4 = sq_getfloat_a2(sb[4]);
    s32 i3 = sq_getint_a2(sb[3]);
    s32 b2 = sb[2]._nInteger;
    float f1 = sq_getfloat_a2(sb[1]);
    Ent_69CE70(pEnt, f1, b2 != 0, i3, f4);
    return sq_ret_a2(vm, 0);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client clone families: entity factories, tree lookup, SQ refs
// ---------------------------------------------------------------------------

struct IMemAlloc_CFW8;
struct IMemAllocVtbl_CFW8
{
    u8    pad_00[0x08];
    void* (*Alloc)(IMemAlloc_CFW8* pThis, u64 nSize);
};
struct IMemAlloc_CFW8
{
    IMemAllocVtbl_CFW8* vtbl;
};

extern "C" IMemAlloc_CFW8* CreateGlobalMemAlloc();
static IMemAlloc_CFW8* g_pMemAlloc;

struct CEntFactoryVtblW8
{
    u8 pad_00[0x100];
    void (*InitAsClientEnt)(void* pThis, s32 entnum, s32 serialNum, bool bFlag);
};

struct CEntFactoryObjW8
{
    CEntFactoryVtblW8* vtbl0;   // +0x00
    u64                pad_08;  // +0x08
    void**             vtbl1;   // +0x10
    void**             vtbl2;   // +0x18
    void**             vtbl3;   // +0x20
    void**             vtbl4;   // +0x28
    u8                 pad_30[0x712];
    u16                m_hSlot; // +0x742
    u8                 pad_744[0x2fc];
};

struct TreeFindLinksW8
{
    s32 left;
    s32 right;
};

struct TreeFindInnerW8
{
    u8   pad_00[0x08];
    bool (*LessFunc)(const void* a, const void* b); // +0x08
    u8*  m_pMemory;                                 // +0x10 (stride 0x20, key at +0x10)
    u8   pad_18[0x10];
    s32  m_Root;                                    // +0x28
};

struct TreeFindSubW8
{
    u8               pad_00[0x28];
    TreeFindInnerW8* m_pTree; // +0x28
};

struct TreeFindOwnerW8
{
    u8             pad_00[0x448];
    TreeFindSubW8* m_pSub; // +0x448
};

struct SQVal16W8
{
    u64 m_pObj;
    u32 m_pad8;
    u16 m_wFlags;
    u16 m_wTag;
};

struct SQSharedCFW8
{
    u8    pad_00[0x4050];
    u8    m_FreeList[0x3d8];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x08];
    s32   _hasError;  // +0x4438
};

struct SQVMCFW8
{
    u8            pad_00[0x60];
    SQSharedCFW8* _sharedstate; // +0x60
};

extern "C"
{
    extern void* g_EntVtbl_5FADA0_0[];
    extern void* g_EntVtbl_5FADA0_1[];
    extern void* g_EntVtbl_5FADA0_2[];
    extern void* g_EntVtbl_5FADA0_3[];
    extern void* g_EntVtbl_5FADA0_4[];

    extern void* g_EntVtbl_6D8DF0_0[];
    extern void* g_EntVtbl_6D8DF0_1[];
    extern void* g_EntVtbl_6D8DF0_2[];
    extern void* g_EntVtbl_6D8DF0_3[];
    extern void* g_EntVtbl_6D8DF0_4[];

    void BaseCtor_5FADA0(void* pEnt);
    void ReleaseHandle_5FADA0(u16 h);
    void BaseCtor_6D8DF0(void* pEnt);
    void ReleaseHandle_6D8DF0(u16 h);

    void TreeWarn_W8(const char* msg);
    void TreeWarnFmt_W8(const char* fmt, const char* arg);
    TreeFindLinksW8* TreeLinks_6EE2E0(void* pLinks, s32 idx);
    void TreeDispatch_6EE2E0(TreeFindOwnerW8* pOwner, s32 idx);
    void TreeDispatch_6EE400(TreeFindOwnerW8* pOwner, s32 idx);

    bool sqcf_get_69fbe0(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_69fbe0(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a0490(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a0490(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a58d0(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a58d0(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a7390(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a7390(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a7460(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a7460(void* pIn, SQVal16W8* pOut);

    void sqcf_pushval(SQVMCFW8* vm, SQVal16W8* pVal);
    void sqcf_release_obj(void* pList, void* pObj);
    void sqcf_free_mem(void* pObj, s32 sz);
    void sqcf_throw(void* pErr, SQVMCFW8* vm);
}

static __forceinline void* FactoryCreateEntW8(
    s32 entnum, s32 serialNum, u64 objSize,
    void (*baseCtor)(void*), void (*relHandle)(u16),
    void** v0, void** v1, void** v2, void** v3, void** v4)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    CEntFactoryObjW8* pEnt = static_cast<CEntFactoryObjW8*>(g_pMemAlloc->vtbl->Alloc(g_pMemAlloc, objSize));
    memset(pEnt, 0, objSize);
    if (pEnt)
    {
        baseCtor(pEnt);
        u16 h = pEnt->m_hSlot;
        pEnt->vtbl1 = v1;
        void*** pRend = &pEnt->vtbl2;
        *pRend = v2;
        pEnt->vtbl0 = reinterpret_cast<CEntFactoryVtblW8*>(v0);
        pEnt->vtbl3 = v3;
        pEnt->vtbl4 = v4;
        if (h != 0xffff && h != 0xfffd)
            relHandle(h);
        pEnt->m_hSlot = 0xfffd;
        pEnt->vtbl0->InitAsClientEnt(pEnt, entnum, serialNum, true);
        return pEnt ? pRend : nullptr;
    }
    return nullptr;
}

static __forceinline void TreeFindAndDispatchW8(
    TreeFindOwnerW8* pOwner, const char* pszName,
    void (*dispatch)(TreeFindOwnerW8*, s32))
{
    if (!pOwner)
    {
        TreeWarn_W8("NULL owner");
        return;
    }
    TreeFindSubW8* pSub = pOwner->m_pSub;
    if (!pSub)
    {
        TreeWarn_W8("NULL sub");
        return;
    }
    if (!pszName)
        return;

    TreeFindInnerW8* pTree = pSub->m_pTree;
    const char* key = pszName;
    s32 idx = pTree->m_Root;
    while (idx != -1)
    {
        const void* elem = pTree->m_pMemory + 0x10 + (static_cast<s64>(idx) << 5);
        if (pTree->LessFunc(&key, elem))
        {
            idx = TreeLinks_6EE2E0(&pTree->LessFunc, idx)->left;
        }
        else if (pTree->LessFunc(elem, &key))
        {
            idx = TreeLinks_6EE2E0(&pTree->LessFunc, idx)->right;
        }
        else
        {
            break;
        }
    }

    if (idx == -1)
    {
        TreeWarnFmt_W8("Missing key %s", pszName);
        return;
    }
    dispatch(pOwner, idx);
}

static __forceinline void PushReturnValCF(SQVMCFW8* vm, SQVal16W8 val)
{
    sqcf_pushval(vm, &val);
    if (val.m_wTag == 0x23)
    {
        u32* pRef = reinterpret_cast<u32*>(val.m_pObj);
        if (pRef && (val.m_wFlags & 2))
        {
            if (*pRef & 0x08000000u)
                sqcf_release_obj(vm->_sharedstate->m_FreeList, pRef);
            if (val.m_wFlags & 1)
                sqcf_free_mem(pRef, 8);
        }
    }
}

static __forceinline s32 SqRefEvalW8(
    SQVMCFW8* vm,
    bool (*getter)(SQVMCFW8*, void**),
    SQVal16W8* (*evalFn)(void*, SQVal16W8*))
{
    void* pObj;
    if (getter(vm, &pObj))
    {
        SQVal16W8 tmp;
        PushReturnValCF(vm, *evalFn(pObj, &tmp));
        if (vm->_sharedstate->_hasError == 0)
            return 1;
        sqcf_throw(vm->_sharedstate->_lasterror, vm);
    }
    return -1;
}

extern "C" {

// @decomp va=0x14069fbe0 symbol=SqRefEval_69FBE0 status=cleaned name=sub_14069fbe0 subsys=client_entities
s32 SqRefEval_69FBE0(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_69fbe0, sqcf_eval_69fbe0); }

// @decomp va=0x1406a0490 symbol=SqRefEval_6A0490 status=cleaned name=sub_1406a0490 subsys=client_entities
s32 SqRefEval_6A0490(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a0490, sqcf_eval_6a0490); }

// @decomp va=0x1406a58d0 symbol=SqRefEval_6A58D0 status=cleaned name=sub_1406a58d0 subsys=client_entities
s32 SqRefEval_6A58D0(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a58d0, sqcf_eval_6a58d0); }

// @decomp va=0x1406a7390 symbol=SqRefEval_6A7390 status=cleaned name=sub_1406a7390 subsys=client_entities
s32 SqRefEval_6A7390(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a7390, sqcf_eval_6a7390); }

// @decomp va=0x1406a7460 symbol=SqRefEval_6A7460 status=cleaned name=sub_1406a7460 subsys=client_entities
s32 SqRefEval_6A7460(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a7460, sqcf_eval_6a7460); }

} // extern "C"

// ===========================================================================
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

// ===========================================================================
namespace ClientSqBindings
{

struct SQVMShared
{
    u8    pad_00[0x4428];
    void* m_pErrCtx;
    u8    pad_4430[0x08];
    s32   m_nErrFlag;
};

struct SQState
{
    u8          pad_00[0x60];
    SQVMShared* m_pShared;
};

extern "C"
{
    extern s32 g_cnt_14D4D96E4;
    extern u8 g_flag_14171DC2E;
    extern u64 g_qword_168590DD0;
    extern u64 g_qword_168590DD8;
    extern u64 g_qword_168590DE0;
    extern void* g_pEngine_14D415040;

    void sub_141055b50(void* errCtx, SQState* s);
    s32 sub_1407224c0(SQState* s, u8 a, s32 b, s32 c);
    void sub_141061cd0(SQState* s, bool b);
    void sub_1408ddb70(const char* msg);
}

static FORCEINLINE s32 RetOne(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 1;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407af890 symbol=SQ_IncGlobalCounter status=cleaned name=SQ_IncGlobalCounter subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_IncGlobalCounter(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    ++g_cnt_14D4D96E4;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407b13d0 symbol=SQ_SetGlobalFlag status=cleaned name=SQ_SetGlobalFlag subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetGlobalFlag(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    g_flag_14171DC2E = 1;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407b19f0 symbol=SQ_ClearGlobalTriplet status=cleaned name=SQ_ClearGlobalTriplet subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClearGlobalTriplet(SQState* s)
{
    g_qword_168590DD0 = 0;
    g_qword_168590DD8 = 0;
    g_qword_168590DE0 = 0;
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407a53c0 symbol=SQ_ForwardCall717 status=cleaned name=SQ_ForwardCall717 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ForwardCall717(SQState* s)
{
    s32 ret = sub_1407224c0(s, 7, 1, 7);
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag != 0)
    {
        sub_141055b50(sh->m_pErrCtx, s);
        return -1;
    }
    return ret;
}

// @decomp va=0x140846900 symbol=SQ_CheckEngineReadyPair status=cleaned name=SQ_CheckEngineReadyPair subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_CheckEngineReadyPair(SQState* s)
{
    typedef bool (*Fn)(void*);
    void** vt0 = *reinterpret_cast<void***>(g_pEngine_14D415040);
    bool r = reinterpret_cast<Fn>(vt0[0x488 / 8])(g_pEngine_14D415040);
    if (r)
    {
        void** vt1 = *reinterpret_cast<void***>(g_pEngine_14D415040);
        r = reinterpret_cast<Fn>(vt1[0x490 / 8])(g_pEngine_14D415040);
    }
    sub_141061cd0(s, r);
    return RetOne(s);
}

// @decomp va=0x1407ad390 symbol=Script_UserHasEAAccess status=cleaned name=Script_UserHasEAAccess subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_UserHasEAAccess(SQState* s)
{
    bool r;
    if (g_pEngine_14D415040)
    {
        typedef bool (*Fn)(void*);
        void** vt = *reinterpret_cast<void***>(g_pEngine_14D415040);
        r = reinterpret_cast<Fn>(vt[0x530 / 8])(g_pEngine_14D415040);
    }
    else
    {
        sub_1408ddb70("Script_UserHasEAAccess: no engine pointer.\n");
        r = false;
    }
    sub_141061cd0(s, r);
    return RetOne(s);
}

} // namespace ClientSqBindings

// ===========================================================================
// Client entity script binding (0x140680000..0x140780000).

namespace ClientSqApplyEnt
{

extern "C" ScriptBinding::SQTypeTag g_entClass_69cfc0;
extern "C" void ApplyEnt_69CFC0(void* receiver, void* ent, float a, bool b, s32 c, float d);

} // namespace ClientSqApplyEnt
namespace ClientSqApplyEnt
{

extern "C" {

// @decomp va=0x14069cfc0 symbol=SQ_ApplyEnt_14069CFC0 status=cleaned name=SQ_ApplyEnt subsys=client_entities
DECOMP_NOINLINE int SQ_ApplyEnt_14069CFC0(ScriptBinding::VM* vm)
{
    void* receiver;
    if (!ScriptBinding::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptBinding::Value* args = vm->args;
    float d = args[5].type == 0x05000004 ? args[5].number : float(args[5].integer);
    s32 c = args[4].type == 0x05000002 ? args[4].integer : int(args[4].number);
    s32 b = args[3].integer;
    float a = args[2].type == 0x05000004 ? args[2].number : float(args[2].integer);
    ScriptBinding::Value arg = args[1];
    void* entity = ScriptBinding::CastType(arg.tagLane, &arg, &g_entClass_69cfc0);
    ApplyEnt_69CFC0(receiver, entity, a, b != 0, c, d);
    return ScriptBinding::Finish(vm, 0);
}

} // extern "C"
} // namespace ClientSqApplyEnt

// ===========================================================================
namespace ClientModelFxApi
{

struct SQVMShared
{
    u8    pad_00[0x4428];
    void* m_pErrCtx;
    u8    pad_4430[0x08];
    s32   m_nErrFlag;
};

struct SQObject
{
    s32 type;
    s32 pad;
    union
    {
        u64   raw;
        s32   i;
        f32   f;
        void* p;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10");

struct SQState
{
    u8          pad_00[0x58];
    SQObject*   m_pArgs;
    SQVMShared* m_pShared;
};

extern "C"
{
    extern u8 g_typeTag_141F30CF0[];

    void sub_141055b50(void* errCtx, SQState* s);
    void* sub_141056980(SQState* s, SQObject* obj, void* tag);
    void sub_1408ddb70(const char* msg);
    void sub_1406ee190(void* ent);
}

static FORCEINLINE s32 RetZero(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407aff70 symbol=SQ_ModelFX_DisableAllGroups status=cleaned name=SQ_ModelFX_DisableAllGroups subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ModelFX_DisableAllGroups(SQState* s)
{
    SQObject obj = s->m_pArgs[1];
    u8* ent = reinterpret_cast<u8*>(sub_141056980(s, &obj, g_typeTag_141F30CF0));
    if (!ent)
        sub_1408ddb70("ModelFX_DisableAllGroups: null entity");
    else if (!*reinterpret_cast<void**>(ent + 0x448))
        sub_1408ddb70("ModelFX_DisableAllGroups: entity has no model FX");
    else
        sub_1406ee190(ent);
    return RetZero(s);
}

} // namespace ClientModelFxApi
