#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD and RUI Squirrel native bindings (batch 3)
// ---------------------------------------------------------------------------

struct SQObjectH3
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

struct SQRefCountedH3
{
    void** vftable;
    u32    _uiRef;
};

struct SQSharedStateH3
{
    u8    pad0[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVMH3
{
    u8               pad0[0x58];
    SQObjectH3*      _stackbase;   // +0x58
    SQSharedStateH3* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;         // +0x78
    u8               pad_7c[0xc];
    SQObjectH3*      _stack;       // +0x88
};

struct SQStrH3
{
    u8   pad0[0x40];
    char m_szValue[1];
};

static inline s32 sq_getintH3(const SQObjectH3& o)
{
    return (o._type == 0x5000002u) ? o._nInteger : static_cast<s32>(o._flFloat);
}

static inline float sq_getfloatH3(const SQObjectH3& o)
{
    return (o._type == 0x5000004u) ? o._flFloat : static_cast<float>(o._nInteger);
}

static inline void sq_pushobjH3(SQVMH3* vm, const SQObjectH3& obj)
{
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjectH3* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedH3* pOld = static_cast<SQRefCountedH3*>(pSlot->_pPtr);
        *pSlot = obj;
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vftable[1])(pOld);
    }
    else
    {
        *pSlot = obj;
    }
}

static inline s32 sq_retH3(SQVMH3* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    extern void h3_throw(void* pErr, SQVMH3* vm);
    h3_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C"
{
    extern s32 g_nHudCounterH3;
    extern const char g_szHudLimitErrH3[];
    void h3_throw(void* pErr, SQVMH3* vm);
    void h3_warn(const char* fmt, ...);
    void h3_fn_97e7e0(SQObjectH3* pOpt, const char* s, float f1, float f2, float f3);
    float h3_fn_9a81d0(s32 idx);
}

extern "C" {

// @decomp va=0x1409be790 symbol=SqHud_9BE790 status=cleaned name=SqHud_9BE790 subsys=hud_and_rui
s32 SqHud_9BE790(SQVMH3* vm)
{
    s32 cur = g_nHudCounterH3;
    s32 next = cur + 1;
    g_nHudCounterH3 = next;
    if (next > 0x40)
        h3_warn(g_szHudLimitErrH3);
    SQObjectH3 ret;
    ret._pPtr = nullptr;
    ret._type = 0x5000002u;
    ret._flags = 0;
    ret._nInteger = (next <= 0x40) ? cur : 0;
    sq_pushobjH3(vm, ret);
    return sq_retH3(vm, 1);
}

// @decomp va=0x1409b6b60 symbol=SqHud_9B6B60 status=cleaned name=SqHud_9B6B60 subsys=hud_and_rui
s32 SqHud_9B6B60(SQVMH3* vm)
{
    s32 idx = sq_getintH3(vm->_stackbase[1]);
    SQObjectH3 ret;
    ret._type = 0x5000004u;
    ret._flags = 0;
    ret._pPtr = nullptr;
    ret._flFloat = h3_fn_9a81d0(idx);
    sq_pushobjH3(vm, ret);
    return sq_retH3(vm, 1);
}

} // extern "C"
