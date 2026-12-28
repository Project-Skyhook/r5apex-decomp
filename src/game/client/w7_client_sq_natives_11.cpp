#include "tier0/platform.h"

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
