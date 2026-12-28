#include "tier0/platform.h"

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
