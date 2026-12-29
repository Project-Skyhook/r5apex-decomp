// Client Squirrel native bindings (batch 5).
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
    u8  pad0[0x4428];
    SQObjectW7* _lasterror;
    u8  pad_4430[0x8];
    s32 _hasError;
};

struct SQVMW7
{
    u8  pad0[0x54];
    u32 _stackbase_idx;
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

struct CConVarW7
{
    void** vftable;
    u8     pad_8[0x64];
    s32    m_nValue;
};

struct IVFuncObjW7
{
    void** vftable;
};

struct CEntInfoW7
{
    void* m_pEntity;
    u32   m_SerialNumber;
    s32   m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct CEntWithSub3e8W7
{
    u8 pad0[0x3e8];
    IVFuncObjW7* m_pSub;
};

struct CPlayerDataW7
{
    u8    pad0[0x2219];
    u8    m_bTeamIdx;
    u8    pad_221a[0x6];
    void* m_pData;
};

struct CSlotFlagW7
{
    u8 pad0[0x19];
    u8 m_nFlags;
    u8 pad_1a[0xe];
};

struct CFloat2W7
{
    float x;
    float y;
};

struct CFloat3W7
{
    float x;
    float y;
    float z;
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void PushEnt_w7(SQVMW7* vm, void* pEnt);
extern void* HashString_w7(const char* pszStr);
extern void DoSlotActionA_w7(s32 slot, const SQObjectW7* pObj);
extern void DoSlotActionB_w7(s32 slot, const SQObjectW7* pObj);
extern void* EntLookupVec_w7(void* pEnt, const void* pA, const void* pB, float flVal);
extern bool CheckStringKey_w7(const char* pszKey);
extern void CallPos3_w7(s32 idx, const void* pPosA, const CFloat3W7* pPosB, void* pGlobal);
extern u16 FindSymId_w7(void* pTbl, const char* pszName);
extern void CallVec3_w7(SQVMW7* vm, const CFloat3W7* pVec);
extern void CallMultiArg_w7(s32 g, s32 a, const char* sA, const char* sB, s32 b);
extern s32 SetSlotFlagObj_w7(SQVMW7* vm, s32 slot, const SQObjectW7* pObj, s32 flag);
extern void SetSlotFlagObjBool_w7(SQVMW7* vm, s32 slot, const SQObjectW7* pObj, s32 flag, bool bVal);
extern CEntWithSub3e8W7* GetObjFromArg_w7(const SQObjectW7* pObj);
extern void CallFloat4Str_w7(float flVal, const char* s1, const char* s2, bool bFlag, const char* s3, const char* s4);
extern s32 CallPlayerHelper_w7(const void* pTbl, void* pData, void* pCtx);
extern const char* GetPlayerName_w7(void* pEnt);
extern s32 GetKeyIdx_w7(s32 slot);
extern void* GetObjIdx_w7(s32 slot);
extern void ValidateStr_w7(const char* pszStr);
extern s32 FormatStr_w7(char* pBuf, s32 size, const char* fmt, ...);
extern void RegisterStr_w7(const char* pBuf, const char* pRaw, s32 zero);
extern u64 ParseUint_w7(const char* pStr, char** ppEnd, s32 base);
extern void* GetAsyncMgr_w7();
extern void DispatchAsync_w7(void* pMgr, u64 id, s32 timeout, void* pCb, void* pNull);
extern void AsyncCallback_w7();

extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pHudSysW7;
extern IVFuncObjW7 g_EventMgrW7;
extern u8 g_bEventMgrReadyW7;
extern IVFuncObjW7 g_HandlePoolW7;
extern u8 g_bHandleValidW7;
extern u32 g_hActiveEntW7;
extern CEntInfoW7 g_EntityListW7[];
extern void* g_pGlobalCtxW7;
extern char g_szSymTblW7[];
extern IVFuncObjW7* g_pSymMgrW7;
extern s32 g_nGlobalIdW7;
extern CConVarW7* g_pCvarAW7;
extern CConVarW7* g_pCvarBW7;
extern s32 g_nHandleVal0W7;
extern s32 g_nHandleVal1W7;
extern IVFuncObjW7* g_pMatSysW7;
extern const void* g_pTeamTableW7[];
extern u32 g_hLocalPlayerW7;
extern u8 g_pLocalCtxW7[];
extern const char g_szEmptyW7[];
extern IVFuncObjW7* g_pFactoryW7;
extern CSlotFlagW7 g_SlotFlagsW7[];
extern void* g_pBoundObjsW7[];
extern u8 g_bFlagByteW7;
extern IVFuncObjW7 g_ScreenObjW7;
extern const char g_szFmtW7[];
extern char g_szBufW7[0x40];
extern const char g_szFmtShortW7[];
extern float g_flParamAW7;
extern float g_flParamBW7;

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

inline void sq_pushobj_inline(SQVMW7* vm, u32 type, u64 payload)
{
    SQObjectW7 obj;
    obj._type = type;
    obj._flags = 0;
    obj._pPtr = reinterpret_cast<void*>(payload);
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

inline void* ResolveHandle(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

inline s32 sq_getint_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000002u)
        return o->_nInteger;
    return static_cast<s32>(o->_flFloat);
}

inline float sq_getfloat_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000004u)
        return o->_flFloat;
    return static_cast<float>(o->_nInteger);
}

} // namespace

// @decomp va=0x1407aadc0 symbol=SqCheckHashC50 status=cleaned name=SqCheckHashC50 subsys=client_entities
extern "C" s32 SqCheckHashC50(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    bool res;
    if (sObj->m_szValue[0] == '\0')
    {
        Warning_w7("userIdString cannot be an empty string");
        res = false;
    }
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        res = reinterpret_cast<bool(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc50 / 8])(g_pClientSysW7, h);
    }
    sq_pushbool_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407aaeb0 symbol=SqCheckHashC28 status=cleaned name=SqCheckHashC28 subsys=client_entities
extern "C" s32 SqCheckHashC28(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    bool res;
    if (sObj->m_szValue[0] == '\0')
    {
        Warning_w7("userIdString cannot be an empty string");
        res = false;
    }
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        res = reinterpret_cast<bool(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc28 / 8])(g_pClientSysW7, h);
    }
    sq_pushbool_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408fa7c0 symbol=SqDoSlotActionA status=cleaned name=SqDoSlotActionA subsys=client_entities
extern "C" s32 SqDoSlotActionA(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    SQObjectW7 obj = sb[2];
    const SQObjectW7* pObj = (obj._type != 0x1000001u) ? &obj : nullptr;
    s32 slot = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    DoSlotActionA_w7(slot, pObj);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408fa850 symbol=SqDoSlotActionB status=cleaned name=SqDoSlotActionB subsys=client_entities
extern "C" s32 SqDoSlotActionB(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    SQObjectW7 obj = sb[2];
    const SQObjectW7* pObj = (obj._type != 0x1000001u) ? &obj : nullptr;
    s32 slot = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    DoSlotActionB_w7(slot, pObj);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1406a46d0 symbol=SqEntLookupVec status=cleaned name=SqEntLookupVec subsys=client_entities
extern "C" s32 SqEntLookupVec(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7* sb = vm->_stackbase;
    float flVal = (sb[3]._type == 0x5000004u) ? sb[3]._flFloat : static_cast<float>(sb[3]._nInteger);
    void* res = EntLookupVec_w7(pEnt, reinterpret_cast<u8*>(sb) + 0x14, reinterpret_cast<u8*>(sb) + 0x24, flVal);
    PushEnt_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ae280 symbol=SqCallMultiArg status=cleaned name=SqCallMultiArg subsys=client_entities
extern "C" s32 SqCallMultiArg(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    s32 b = (sb[5]._type == 0x5000002u) ? sb[5]._nInteger : static_cast<s32>(sb[5]._flFloat);
    s32 a = (sb[2]._type == 0x5000002u) ? sb[2]._nInteger : static_cast<s32>(sb[2]._flFloat);
    CStringObjW7* sA = static_cast<CStringObjW7*>(sb[3]._pPtr);
    CStringObjW7* sB = static_cast<CStringObjW7*>(sb[4]._pPtr);
    CallMultiArg_w7(g_nGlobalIdW7, a, sA->m_szValue, sB->m_szValue, b);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a6210 symbol=SqSetSlotObj0 status=cleaned name=SqSetSlotObj0 subsys=client_entities
extern "C" s32 SqSetSlotObj0(SQVMW7* vm)
{
    SQObjectW7* o = &vm->_stackbase[1];
    s32 slot;
    if (o->_type & 0x04000000u)
        slot = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    s32 ret;
    if (static_cast<u32>(slot) <= 0x8au)
    {
        SQObjectW7 obj = vm->_stackbase[2];
        ret = SetSlotFlagObj_w7(vm, slot, &obj, 0);
    }
    else
    {
        Warning_w7("Invalid button ID %d\n");
        ret = -1;
    }
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407a6340 symbol=SqSetSlotObj1 status=cleaned name=SqSetSlotObj1 subsys=client_entities
extern "C" s32 SqSetSlotObj1(SQVMW7* vm)
{
    SQObjectW7* o = &vm->_stackbase[1];
    s32 slot;
    if (o->_type & 0x04000000u)
        slot = (o->_type == 0x5000004u) ? static_cast<s32>(o->_flFloat) : o->_nInteger;
    s32 ret;
    if (static_cast<u32>(slot) <= 0x8au)
    {
        SQObjectW7 obj = vm->_stackbase[2];
        ret = SetSlotFlagObj_w7(vm, slot, &obj, 1);
    }
    else
    {
        Warning_w7("Invalid button ID %d\n");
        ret = -1;
    }
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407a5ee0 symbol=SqPushHandle0 status=cleaned name=SqPushHandle0 subsys=client_entities
extern "C" s32 SqPushHandle0(SQVMW7* vm)
{
    sq_pushobj_inline(vm, 0x800u, static_cast<u32>(g_nHandleVal0W7));
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407a5f70 symbol=SqPushHandle1 status=cleaned name=SqPushHandle1 subsys=client_entities
extern "C" s32 SqPushHandle1(SQVMW7* vm)
{
    sq_pushobj_inline(vm, 0x800u, static_cast<u32>(g_nHandleVal1W7));
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408f9cb0 symbol=SqValidateMatSysKey status=cleaned name=SqValidateMatSysKey subsys=client_entities
extern "C" s32 SqValidateMatSysKey(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* psz = sObj->m_szValue;
    if (psz && psz[0] != '\0')
    {
        if (!reinterpret_cast<s32(*)(IVFuncObjW7*, const char*)>(g_pMatSysW7->vftable[0x10 / 8])(g_pMatSysW7, psz))
            Warning_w7("Couldn't precache '%s'.\n", psz);
    }
    else
    {
        Warning_w7("Empty model name.\n");
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407b0420 symbol=SqCallFloat4Str status=cleaned name=SqCallFloat4Str subsys=client_entities
extern "C" s32 SqCallFloat4Str(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float flVal = (sb[1]._type == 0x5000004u) ? sb[1]._flFloat : static_cast<float>(sb[1]._nInteger);
    CStringObjW7* s1 = static_cast<CStringObjW7*>(sb[2]._pPtr);
    CStringObjW7* s2 = static_cast<CStringObjW7*>(sb[3]._pPtr);
    CStringObjW7* s3 = static_cast<CStringObjW7*>(sb[5]._pPtr);
    CStringObjW7* s4 = static_cast<CStringObjW7*>(sb[6]._pPtr);
    CallFloat4Str_w7(flVal, s1->m_szValue, s2->m_szValue, sb[4]._nInteger != 0, s3->m_szValue, s4->m_szValue);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407ab1c0 symbol=SqPushFlagByteInt status=cleaned name=SqPushFlagByteInt subsys=client_entities
extern "C" s32 SqPushFlagByteInt(SQVMW7* vm)
{
    sq_pushint_inline(vm, g_bFlagByteW7);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af3a0 symbol=SqSetScreenVec2 status=cleaned name=SqSetScreenVec2 subsys=client_entities
extern "C" s32 SqSetScreenVec2(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float y = (sb[2]._type == 0x5000004u) ? sb[2]._flFloat : static_cast<float>(sb[2]._nInteger);
    float x = (sb[1]._type == 0x5000004u) ? sb[1]._flFloat : static_cast<float>(sb[1]._nInteger);
    CFloat2W7 v;
    v.x = x;
    v.y = y;
    reinterpret_cast<void(*)(IVFuncObjW7*, const CFloat2W7*)>(g_ScreenObjW7.vftable[0x258 / 8])(&g_ScreenObjW7, &v);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a8070 symbol=SqFormatAndRegisterStr status=cleaned name=SqFormatAndRegisterStr subsys=client_entities
extern "C" s32 SqFormatAndRegisterStr(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* psz = sObj->m_szValue;
    if (psz)
        ValidateStr_w7(psz);
    char buf[0x104];
    FormatStr_w7(buf, sizeof(buf), g_szFmtW7, psz);
    RegisterStr_w7(buf, psz, 0);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x140846300 symbol=SqHudSysGetFormattedStr status=cleaned name=SqHudSysGetFormattedStr subsys=client_entities
extern "C" s32 SqHudSysGetFormattedStr(SQVMW7* vm)
{
    const char* s = reinterpret_cast<const char*(*)(IVFuncObjW7*)>(g_pHudSysW7->vftable[0x450 / 8])(g_pHudSysW7);
    const char* out;
    if (!s)
        out = g_szEmptyW7;
    else
    {
        FormatStr_w7(g_szBufW7, sizeof(g_szBufW7), g_szFmtShortW7, s);
        out = g_szBufW7;
    }
    sq_pushstring_w7(vm, out, -1);
    return SqEpilogue(vm, 1);
}

