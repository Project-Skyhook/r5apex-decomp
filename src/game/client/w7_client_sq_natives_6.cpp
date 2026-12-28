// Client Squirrel native bindings (batch 6).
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

struct CEntInfoW7
{
    void* m_pEntity;
    u32   m_SerialNumber;
    s32   m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct CEntWith38W7
{
    u8  pad0[0x38];
    s32 m_iEntIndex;
    u8  pad_3c[0x54];
    u8  m_bFlag90;
};

struct CSlotRecW7
{
    u8  pad0[0x8];
    u8  m_bValid;
    u8  pad_9[0x7];
    // wait: r10+0x15 = valid byte, r8 = r10+8, r8+0xc = target byte
};

struct CSlotItem16W7
{
    u8 pad0[0x8];
    u8 m_pad8[0x5];
    u8 m_bActive;
    u8 m_padE[2];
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

struct CEntry40W7
{
    u8    m_bId;
    u8    pad1[0xb];
    CFloat2W7 m_a;
    float m_az;
    CFloat2W7 m_b;
    float m_bz;
    CFloat2W7 m_c;
    float m_cz;
};

struct CItemB4W7
{
    s32 m_nValue;
    u8  pad4[0xb0];
};

struct CTable36W7
{
    s32 m_nId;
    u8  pad4[0x20];
};

struct CStateObj40W7
{
    u8 pad0[0x19];
    u8 m_bFlag;
};

struct CGlobalEntryW7
{
    s32   m_nType;
    s32   m_nArg0;
    s32   m_nPad8;
    s32   m_nArg1;
    u8    pad_10[0xc];
};

extern void sq_throwerror_w7(SQObjectW7* pErr, SQVMW7* vm);
extern void Warning_w7(const char* fmt, ...);
extern void sq_pushbool_w7(SQVMW7* vm, bool bVal);
extern void sq_pushstring_w7(SQVMW7* vm, const char* pszStr, s32 len);
extern bool sq_getentity_w7(SQVMW7* vm, void** ppEnt);
extern void PushEnt_w7(SQVMW7* vm, void* pEnt);
extern double GetDoubleVal_w7();
extern const char* LookupByIdx_w7(s32 idx);
extern bool IsValidStr_w7(const char* pszStr);
extern s32 FormatStr_w7(char* pBuf, s32 size, const char* fmt, ...);
extern void GetSlotIntOut_w7(s32 zero, s32* pOut);
extern CEntry40W7* GetEntry40_w7(s32 one);
extern s32 GetEntIntArg_w7(const char* pszStr, s32 four);
extern s32 LookupHash_w7(s32 val);
extern s32 LookupPair_w7(const char* sA, const char* sB);
extern s32 GetKeyIdx0_w7(s32 zero);
extern void PreSetByte_w7(s32 idx);
extern void PostSetByte_w7(s32 idx);
extern bool GetSlotBit_w7(s32 two, u16* pOut);
extern float GetFloatByIdx_w7(s32 idx);
extern s32 GetIdx22cc0_w7();
extern s32 GetEntProp3cc380_w7(u8* pSub);
extern s32 GetEntProp3cc350_w7(u8* pSub);
extern void EntAction690120_w7(void* pEnt, float a, bool b, s32 c, float d);
extern float GetScaleByIdx_w7(s32 idx);
extern void Call6ec070_w7(s32 a, const char* s1, const char* s2, float f1, float f2, const char* s3);

extern u32 g_hLocalPlayerW7;
extern CEntInfoW7 g_EntityListW7[];
extern void* g_pTableW7;
extern const char g_szEmptyW7[];
extern IVFuncObjW7* g_pClientSysW7;
extern IVFuncObjW7* g_pHudSysW7;
extern IVFuncObjW7* g_pSubSysW7;
extern IVFuncObjW7 g_ScreenObjW7;
extern IVFuncObjW7* g_pKeyMgrW7;
extern const char g_szFmtCmdW7[];
extern u64 g_BitSetW7[];
extern s32 g_nArr3W7[3];
extern CSlotItem16W7 g_Slots16W7[32];
extern CGlobalEntryW7 g_GlobalEntriesW7[4];
extern u8 g_bByteTableW7[];
extern CTable36W7 g_Table36W7[];
extern s32 g_nSelectedIdxW7;
extern CItemB4W7 g_ItemsB4W7[];
extern CFloat3W7 g_Vec3GlobalAW7;
extern CFloat3W7 g_Vec3GlobalBW7;
extern CFloat2W7 g_Vec2GlobalW7;
extern CFloat2W7 g_Vec2ArrayW7[];
extern s32 g_nScaleIdxW7;
extern CStateObj40W7 g_StateObjsW7[];
extern const char g_szFmtKeyW7[];
extern void (*g_pfnLockW7)(void* p);
extern void (*g_pfnUnlockW7)(void* p);
extern u8 g_LockObjW7[];
extern u32 g_BitMaskW7[];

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

inline void sq_pushfloat_inline(SQVMW7* vm, float val)
{
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = val;
    sq_push_obj(vm, obj);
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

inline void sq_pushvec3_inline(SQVMW7* vm, float x, float y, float z)
{
    SQObjectW7 obj;
    obj._type = 0x40000u;
    *reinterpret_cast<float*>(&obj._flags) = x;
    *reinterpret_cast<float*>(&obj._pPtr) = y;
    *(reinterpret_cast<float*>(&obj._pPtr) + 1) = z;
    sq_push_obj(vm, obj);
}

inline s32 sq_getint_arg(SQVMW7* vm, s32 idx)
{
    SQObjectW7* o = &vm->_stackbase[idx];
    if (o->_type == 0x5000002u)
        return o->_nInteger;
    return static_cast<s32>(o->_flFloat);
}

inline void* ResolveHandleExt(u32 idx)
{
    if (idx == 0xffffffu)
        return nullptr;
    u32 h = (idx & 0x3fffu) | ((idx << 2) & 0xffff0000u);
    CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(h)];
    if (info->m_SerialNumber == (h >> 16))
        return info->m_pEntity;
    return nullptr;
}

} // namespace

// @decomp va=0x1407ac9b0 symbol=SqPushDoubleAsFloat status=cleaned name=SqPushDoubleAsFloat subsys=client_entities
extern "C" s32 SqPushDoubleAsFloat(SQVMW7* vm)
{
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = static_cast<float>(GetDoubleVal_w7());
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ac5b0 symbol=SqExecFormattedCmd status=cleaned name=SqExecFormattedCmd subsys=client_entities
extern "C" s32 SqExecFormattedCmd(SQVMW7* vm)
{
    CStringObjW7* sObj = static_cast<CStringObjW7*>(vm->_stackbase[1]._pPtr);
    if (IsValidStr_w7(sObj->m_szValue))
    {
        char buf[0x80];
        FormatStr_w7(buf, sizeof(buf), g_szFmtCmdW7, sObj->m_szValue);
        reinterpret_cast<void(*)(IVFuncObjW7*, const char*)>(g_pClientSysW7->vftable[0xb8 / 8])(g_pClientSysW7, buf);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407ad1d0 symbol=SqPushSlotIntOut status=cleaned name=SqPushSlotIntOut subsys=client_entities
extern "C" s32 SqPushSlotIntOut(SQVMW7* vm)
{
    s32 val;
    GetSlotIntOut_w7(0, &val);
    sq_pushint_inline(vm, val);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407ad130 symbol=SqPushSlotLookupHash status=cleaned name=SqPushSlotLookupHash subsys=client_entities
extern "C" s32 SqPushSlotLookupHash(SQVMW7* vm)
{
    s32 val;
    GetSlotIntOut_w7(0, &val);
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = LookupHash_w7(val);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af300 symbol=SqPushScreenFloat250 status=cleaned name=SqPushScreenFloat250 subsys=client_entities
extern "C" s32 SqPushScreenFloat250(SQVMW7* vm)
{
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = reinterpret_cast<float(*)(IVFuncObjW7*)>(g_ScreenObjW7.vftable[0x250 / 8])(&g_ScreenObjW7);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407b0240 symbol=SqCall6ec070 status=cleaned name=SqCall6ec070 subsys=client_entities
extern "C" s32 SqCall6ec070(SQVMW7* vm)
{
    SQObjectW7* sb = vm->_stackbase;
    float f2 = (sb[5]._type == 0x5000004u) ? sb[5]._flFloat : static_cast<float>(sb[5]._nInteger);
    float f1 = (sb[4]._type == 0x5000004u) ? sb[4]._flFloat : static_cast<float>(sb[4]._nInteger);
    s32 a = (sb[1]._type == 0x5000002u) ? sb[1]._nInteger : static_cast<s32>(sb[1]._flFloat);
    CStringObjW7* s1 = static_cast<CStringObjW7*>(sb[2]._pPtr);
    CStringObjW7* s2 = static_cast<CStringObjW7*>(sb[3]._pPtr);
    CStringObjW7* s3 = static_cast<CStringObjW7*>(sb[6]._pPtr);
    Call6ec070_w7(a, s1->m_szValue, s2->m_szValue, f1, f2, s3->m_szValue);
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1407ae590 symbol=SqPushFloatByIdx status=cleaned name=SqPushFloatByIdx subsys=client_entities
extern "C" s32 SqPushFloatByIdx(SQVMW7* vm)
{
    s32 idx = sq_getint_arg(vm, 1);
    SQObjectW7 obj;
    obj._type = 0x5000004u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._flFloat = GetFloatByIdx_w7(idx);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1407af650 symbol=SqPushVec3GlobalA status=cleaned name=SqPushVec3GlobalA subsys=client_entities
extern "C" s32 SqPushVec3GlobalA(SQVMW7* vm)
{
    sq_pushvec3_inline(vm, g_Vec3GlobalAW7.x, g_Vec3GlobalAW7.y, g_Vec3GlobalAW7.z);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408f8670 symbol=SqPushVec3GlobalB status=cleaned name=SqPushVec3GlobalB subsys=client_entities
extern "C" s32 SqPushVec3GlobalB(SQVMW7* vm)
{
    sq_pushvec3_inline(vm, g_Vec3GlobalBW7.x, g_Vec3GlobalBW7.y, g_Vec3GlobalBW7.z);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1406b0790 symbol=SqPushEntProp3cc380 status=cleaned name=SqPushEntProp3cc380 subsys=client_entities
extern "C" s32 SqPushEntProp3cc380(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = GetEntProp3cc380_w7(static_cast<u8*>(pEnt) + 0x10);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1406b0b20 symbol=SqPushEntProp3cc350 status=cleaned name=SqPushEntProp3cc350 subsys=client_entities
extern "C" s32 SqPushEntProp3cc350(SQVMW7* vm)
{
    void* pEnt;
    if (!sq_getentity_w7(vm, &pEnt))
        return -1;
    SQObjectW7 obj;
    obj._type = 0x5000002u;
    obj._flags = 0;
    obj._pPtr = nullptr;
    obj._nInteger = GetEntProp3cc350_w7(static_cast<u8*>(pEnt) + 0x10);
    sq_push_obj(vm, obj);
    return SqEpilogue(vm, 1);
}

