#include "tier0/platform.h"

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
