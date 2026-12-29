// Additional client Squirrel native bindings.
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

struct CGlobalVarsW7
{
    u8    pad0[0x10];
    float m_flCurTime;
};

struct CStrResultW7
{
    s32  m_nLen;
    u8   pad_4[0xc];
    char m_szText[0x1ef];
    u8   m_bValid;
};

struct CSlotDescW7
{
    const char* m_pszName;
    u8          pad_8[0x118];
};

struct CTaskParamsW7
{
    s32   m_nSize;
    s32   m_nPad;
    void* m_pCallback;
    s32   m_nParam0;
    s32   m_nParam1;
    s32   m_nParam2;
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

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern void sq_pushasset_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void SetSlotFlag_w7(void* pObj, s32 slot);
extern void (*g_pfnScheduleTask_w7)(const CTaskParamsW7* pParams);
extern void* g_pTaskCallback_w7;
extern void EntitySetFlagInt_w7(void* pEnt, bool bFlag, s32 val);
extern void* HashString_w7(const char* pszStr);
extern bool EntityCheckPair_w7(void* pEnt, const char* pszA, const char* pszB);
extern void* GetObjFromArg_w7(const SQObjectW7* pObj);
extern void DoObjActionA_w7(void* pObj);
extern void DoObjActionB_w7(void* pObj);
extern void DoObjActionStr_w7(const SQObjectW7* pObj, const char* pszStr);
extern void SetIntFloatFlag_w7(s32 nVal, float flVal, bool bFlag);

extern u8 g_SlotTableW7[];
extern CFloat2W7 g_Vec2GlobalW7;
extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pHudSysW7;
extern CGlobalVarsW7* g_pGlobalVarsW7;
extern float g_flLastTimeW7;
extern IVFuncObjW7 g_EventMgrW7;
extern u8 g_bEventMgrReadyW7;
extern IVFuncObjW7 g_ConfigObjW7;
extern s32 g_nSelectedIdxW7;
extern u8 g_ItemEntriesW7[];
extern IVFuncObjW7* g_pEngineSysW7;
extern u8 g_bSysInitializedW7;
extern CSlotDescW7* g_pSlotDescsW7;
extern const char g_szEmptyW7[];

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

// @decomp va=0x1406b2a60 symbol=SqSetSlotFlagChecked status=cleaned name=SqSetSlotFlagChecked subsys=client_entities
extern "C" s32 SqSetSlotFlagChecked(SQVMW7* vm)
{
    s32 slot = sq_getint_arg(vm, 1);
    if (static_cast<u32>(slot) <= 0x1fu)
        SetSlotFlag_w7(g_SlotTableW7, slot);
    else
        Warning_w7("ScriptColorCorrection_Release: Invalid colorcorrection index: %d\n");
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a83c0 symbol=SqScheduleDefaultTask status=cleaned name=SqScheduleDefaultTask subsys=client_entities
extern "C" s32 SqScheduleDefaultTask(SQVMW7* vm)
{
    CTaskParamsW7 params;
    params.m_nSize = 0x20;
    params.m_pCallback = g_pTaskCallback_w7;
    params.m_nParam0 = 0xe;
    params.m_nParam1 = 8;
    params.m_nParam2 = 0x1f4;
    g_pfnScheduleTask_w7(&params);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407a90e0 symbol=SqCheckClientSysDD8 status=cleaned name=SqCheckClientSysDD8 subsys=client_entities
extern "C" s32 SqCheckClientSysDD8(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    if (!reinterpret_cast<bool(*)(IVFuncObjW7*, s32)>(g_pClientSysW7->vftable[0xdd8 / 8])(g_pClientSysW7, idx))
        Warning_w7("Unable to execute this message");
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1406af430 symbol=SqEntitySetFlagInt status=cleaned name=SqEntitySetFlagInt subsys=client_entities
extern "C" s32 SqEntitySetFlagInt(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7* sb = vm->_stackbase;
    s32 val = (sb[2]._type == 0x5000002u) ? sb[2]._nInteger : static_cast<s32>(sb[2]._flFloat);
    EntitySetFlagInt_w7(pEnt, sb[1]._nInteger != 0, val);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aae40 symbol=SqDispatchHashC48 status=cleaned name=SqDispatchHashC48 subsys=client_entities
extern "C" s32 SqDispatchHashC48(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (sObj->m_szValue[0] == '\0')
        Warning_w7("userIdString cannot be an empty string");
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc48 / 8])(g_pClientSysW7, h);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aaf30 symbol=SqDispatchHashC20 status=cleaned name=SqDispatchHashC20 subsys=client_entities
extern "C" s32 SqDispatchHashC20(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (sObj->m_szValue[0] == '\0')
        Warning_w7("userIdString cannot be an empty string");
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0xc20 / 8])(g_pClientSysW7, h);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aafa0 symbol=SqDispatchHash5E8 status=cleaned name=SqDispatchHash5E8 subsys=client_entities
extern "C" s32 SqDispatchHash5E8(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (sObj->m_szValue[0] == '\0')
        Warning_w7("userIdString cannot be an empty string");
    else
    {
        void* h = HashString_w7(sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, void*)>(g_pClientSysW7->vftable[0x5e8 / 8])(g_pClientSysW7, h);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408463a0 symbol=SqHudSysCall4C8 status=cleaned name=SqHudSysCall4C8 subsys=client_entities
extern "C" s32 SqHudSysCall4C8(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    if (idx < 0)
        Warning_w7("Count must be >= 0 (%d)");
    else
        reinterpret_cast<void(*)(IVFuncObjW7*, s32)>(g_pHudSysW7->vftable[0x4c8 / 8])(g_pHudSysW7, idx);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x140847410 symbol=SqHudSysCall528 status=cleaned name=SqHudSysCall528 subsys=client_entities
extern "C" s32 SqHudSysCall528(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    if (idx < 0)
        Warning_w7("achievementId CANNOT be negative");
    else
        reinterpret_cast<void(*)(IVFuncObjW7*, s32)>(g_pHudSysW7->vftable[0x528 / 8])(g_pHudSysW7, idx);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407abd50 symbol=SqDoObjActionA status=cleaned name=SqDoObjActionA subsys=client_entities
extern "C" s32 SqDoObjActionA(SQVMW7* vm)
{
    SQObjectW7 obj = vm->_stackbase[1];
    void* p = GetObjFromArg_w7((obj._type != 0x1000001u) ? &obj : nullptr);
    DoObjActionA_w7(p);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407abe40 symbol=SqDoObjActionB status=cleaned name=SqDoObjActionB subsys=client_entities
extern "C" s32 SqDoObjActionB(SQVMW7* vm)
{
    SQObjectW7 obj = vm->_stackbase[1];
    void* p = GetObjFromArg_w7((obj._type != 0x1000001u) ? &obj : nullptr);
    DoObjActionB_w7(p);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x14070b5c0 symbol=SqSetConfigMode status=cleaned name=SqSetConfigMode subsys=client_entities
extern "C" s32 SqSetConfigMode(SQVMW7* vm)
{
    s32 mode = sq_getint_arg(vm, 1);
    if (static_cast<u32>(mode) <= 5u)
        reinterpret_cast<void(*)(IVFuncObjW7*, s32)>(g_ConfigObjW7.vftable[0x238 / 8])(&g_ConfigObjW7, mode);
    else
        Warning_w7("ActivateOffhandWeaponByIndex: Invalid offhand weapon index specified.");
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407aa970 symbol=SqGetClientSysStr270 status=cleaned name=SqGetClientSysStr270 subsys=client_entities
extern "C" s32 SqGetClientSysStr270(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    const char* s = reinterpret_cast<const char*(*)(IVFuncObjW7*, s64)>(g_pClientSysW7->vftable[0x270 / 8])(g_pClientSysW7, idx);
    sq_pushstring_w7(vm, s, -1);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ad400 symbol=SqInitClientSys8B0 status=cleaned name=SqInitClientSys8B0 subsys=client_entities
extern "C" s32 SqInitClientSys8B0(SQVMW7* vm)
{
    reinterpret_cast<void(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0x8b0 / 8])(g_pClientSysW7);
    if (g_bSysInitializedW7)
        Warning_w7("LiveStream_Resume called when live stream wasn't disabled.\n");
    else
    {
        reinterpret_cast<void(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0x8b0 / 8])(g_pClientSysW7);
        g_bSysInitializedW7 = 1;
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408fa6b0 symbol=SqGetSlotDescName status=cleaned name=SqGetSlotDescName subsys=client_entities
extern "C" s32 SqGetSlotDescName(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    sq_pushstring_w7(vm, g_pSlotDescsW7[idx].m_pszName, -1);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407aa450 symbol=SqGetClientSysStrD58 status=cleaned name=SqGetClientSysStrD58 subsys=client_entities
extern "C" s32 SqGetClientSysStrD58(SQVMW7* vm)
{
    CStrResultW7* res = reinterpret_cast<CStrResultW7*(*)(IVFuncObjW7*)>(g_pClientSysW7->vftable[0xd58 / 8])(g_pClientSysW7);
    const char* psz = (res && res->m_bValid && res->m_nLen >= 1) ? res->m_szText : g_szEmptyW7;
    sq_pushstring_w7(vm, psz, -1);
    return SqEpilogue(vm, 1);
}
