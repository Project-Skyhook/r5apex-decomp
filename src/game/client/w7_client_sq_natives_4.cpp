// Additional client and HUD Squirrel native bindings (batch 4).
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

struct SQSharedStateW7
{
    u8  pad0[0x4428];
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

struct CConVarW7
{
    void** vftable;
    u8     pad_8[0x64];
    s32    m_nValue;
};

struct CFloatPairObjW7
{
    u8    pad0[0xa1c];
    float m_flX;
    float m_flY;
};

struct CKeyEntryW7
{
    u8 pad0[0x4a];
    u8 m_bReadOnly;
};

struct CStateObj2dcW7
{
    u8  pad0[0x2dc];
    u16 m_wHandle;
    u8  pad_2de[0x1e];
    u8  m_bFlag2fc;
    u8  pad_2fd;
    u8  m_bFlag2fe;
};

struct IVFuncObjW7
{
    void** vftable;
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void* GetCtx_w7();
extern void SetCtxValue_w7(void* pCtx, void* pKey, const char* pszVal);
extern void ValidateName_w7(const char* pszName);
extern void DispatchStr_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern const char* LookupByIntStrBool_w7(s32 nVal, const char* pszStr, bool bFlag);
extern void DispatchHudStrPair_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern void SetSlotBool_w7(s32 slot, bool bVal);
extern void* LookupObjA_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern void* LookupObjB_w7(const SQObjectW7* pObj, const char* pszA, const char* pszB);
extern void PushObjResult_w7(SQVMW7* vm, void* pObj);
extern s32 GetKeyIndex_w7(s32 arg);
extern void ResetKey_w7(s32 idx);
extern bool CheckEntObj_w7(void* pEnt, const SQObjectW7* pObj);

extern float g_flWidthW7;
extern float g_flHeightW7;
extern IVFuncObjW7* g_pUISysW7;
extern IVFuncObjW7* g_pRenderSysW7;
extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pServerSysW7;
extern IVFuncObjW7* g_pAudioSysW7;
extern IVFuncObjW7 g_EventMgrW7;
extern u8 g_bEventMgrReadyW7;
extern IVFuncObjW7 g_StringSysW7;
extern CConVarW7* g_pCvarToggleW7;
extern CConVarW7* g_pCvarModeAW7;
extern CConVarW7* g_pCvarModeBW7;
extern void* g_pCurKeyW7;
extern CFloatPairObjW7* g_pFloatPairW7;
extern CStateObj2dcW7* g_pState2dcW7;
extern IVFuncObjW7* g_pHandleMgrW7;
extern u64 g_uCachedIdW7;
extern u64 g_uCachedTimeW7;
extern u64 g_uCurTimeW7;
extern const char g_szConstArgW7[];
extern const char g_szEmptyW7[];
extern const char g_szTagW7[];
extern const char g_szCmdW7[];
extern const char g_szPrefixW7[];
extern CKeyEntryW7* g_pKeyTableW7;

inline s32 SqEpilogue(SQVMW7* vm, s32 ret)
{
    SQSharedStateW7* ss = vm->_sharedstate;
    if (ss->_hasError == 0)
        return ret;
    sq_throwerror_w7(ss->_lasterror, vm);
    return -1;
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

// @decomp va=0x1407a8340 symbol=SqResizeViewport status=cleaned name=SqResizeViewport subsys=client_entities
extern "C" s32 SqResizeViewport(SQVMW7* vm)
{
    s32 x, y;
    reinterpret_cast<void(*)(IVFuncObjW7*, s32, s32, s32*, s32*)>(g_pUISysW7->vftable[0xa8 / 8])(
        g_pUISysW7, static_cast<s32>(g_flWidthW7), static_cast<s32>(g_flHeightW7), &x, &y);
    reinterpret_cast<void(*)(IVFuncObjW7*)>(g_pRenderSysW7->vftable[0x258 / 8])(g_pRenderSysW7);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a7ff0 symbol=SqValidateAndRegisterStr status=cleaned name=SqValidateAndRegisterStr subsys=client_entities
extern "C" s32 SqValidateAndRegisterStr(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* psz = sObj->m_szValue;
    if (psz)
        ValidateName_w7(psz);
    reinterpret_cast<void(*)(IVFuncObjW7*, const char*, const char*)>(g_StringSysW7.vftable[0x138 / 8])(&g_StringSysW7, psz, g_szTagW7);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aaa90 symbol=SqGetClientSysStr220 status=cleaned name=SqGetClientSysStr220 subsys=client_entities
extern "C" s32 SqGetClientSysStr220(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    const char* res = reinterpret_cast<const char*(*)(IVFuncObjW7*, const char*, const char*)>(g_pClientSysW7->vftable[0x220 / 8])(g_pClientSysW7, sObj->m_szValue, g_szConstArgW7);
    sq_pushstring_w7(vm, res ? res : g_szEmptyW7, -1);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1406a59a0 symbol=SqCheckEntObj status=cleaned name=SqCheckEntObj subsys=client_entities
extern "C" s32 SqCheckEntObj(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7 obj = vm->_stackbase[1];
    bool res = CheckEntObj_w7(pEnt, (obj._type != 0x1000001u) ? &obj : nullptr);
    sq_pushbool_w7(vm, res);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af500 symbol=SqRefreshCachedId status=cleaned name=SqRefreshCachedId subsys=client_entities
extern "C" s32 SqRefreshCachedId(SQVMW7* vm)
{
    void* p = reinterpret_cast<void*(*)(IVFuncObjW7*)>(g_pServerSysW7->vftable[0x220 / 8])(g_pServerSysW7);
    u64 id = reinterpret_cast<u64(*)(IVFuncObjW7*, void*, const char*)>(g_pAudioSysW7->vftable[0x270 / 8])(g_pAudioSysW7, p, g_szPrefixW7);
    if (g_uCachedIdW7 != id)
    {
        g_uCachedIdW7 = id;
        g_uCachedTimeW7 = g_uCurTimeW7;
    }
    return SqEpilogue(vm, 0);
}
