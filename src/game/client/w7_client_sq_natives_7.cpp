// Client Squirrel native bindings (batch 7).
#include "tier0/platform.h"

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

} // namespace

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

