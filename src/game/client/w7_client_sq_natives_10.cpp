#include "tier0/platform.h"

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
