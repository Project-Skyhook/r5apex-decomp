// @decomp-flags /fp:precise
// Squirrel VM math abs/fabs and free-variable getter helpers

#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

struct SQRefCounted
{
    void** _vft;
    u32 _refCount;
    u32 _pad0C;
    FORCEINLINE void Release()
    {
        _refCount += -1;
        if (_refCount == 0)
            reinterpret_cast<void (*)(SQRefCounted*)>(_vft[1])(this);
    }
};

struct SQObject
{
    u32 _type;
    u32 _pad04;
    union
    {
        s32 _nInt;
        f32 _fFloat;
        SQRefCounted* _pRef;
        u64 _u64;
    };
};

struct SQVM
{
    u8 _pad00[0x58];
    SQObject* _stackBase; // +0x58
    u8 _pad60[0x18];
    u32 _top;             // +0x78
    u32 _pad7C;
    u64 _f80;
    SQObject* _stack;     // +0x88
};

static FORCEINLINE void AssignObj(SQObject* dst, const SQObject* src)
{
    if (src->_type & 0x08000000)
        ++src->_pRef->_refCount;
    SQObject val = *src;
    if (dst->_type & 0x08000000)
    {
        SQRefCounted* old = dst->_pRef;
        *dst = val;
        old->Release();
    }
    else
    {
        *dst = val;
    }
}

static FORCEINLINE void PushObj(SQVM* v, const SQObject& val)
{
    u32 idx = v->_top++;
    u64 addr;
    _addcarry_u64(0, static_cast<u64>(idx) * sizeof(SQObject), reinterpret_cast<u64>(v->_stack), &addr);
    SQObject* slot = reinterpret_cast<SQObject*>(addr);
    if (slot->_type & 0x08000000)
    {
        SQRefCounted* old = slot->_pRef;
        *slot = val;
        old->Release();
    }
    else
    {
        *slot = val;
    }
}

// Squirrel math binding: pushes the absolute value of an integer/numeric argument.
// @decomp va=0x14105cea0 symbol=SQMath_AbsInt status=cleaned name=math_abs_int subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQMath_AbsInt(SQVM* v)
{
    SQObject* o = &v->_stackBase[1];
    s32 val;
    if (o->_type == 0x05000002)
        val = o->_nInt;
    else
        val = static_cast<s32>(o->_fFloat);
    val = val < 0 ? -val : val;
    SQObject res;
    res._type = 0x05000002;
    res._pad04 = 0;
    res._u64 = 0;
    res._nInt = val;
    PushObj(v, res);
    return 1;
}

// Squirrel math binding: pushes the absolute value of a floating-point/numeric argument.
// @decomp va=0x14105d5b0 symbol=SQMath_AbsFloat status=cleaned name=math_fabs subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQMath_AbsFloat(SQVM* v)
{
    SQObject* o = &v->_stackBase[1];
    f32 val;
    if (o->_type == 0x05000004)
        val = o->_fFloat;
    else
        val = static_cast<f32>(o->_nInt);
    f32 r = static_cast<f32>(fabs(static_cast<f64>(val)));
    SQObject res;
    res._type = 0x05000004;
    res._pad04 = 0;
    res._u64 = 0;
    res._fFloat = r;
    PushObj(v, res);
    return 1;
}

// Pushes the nval-th free variable captured by the closure at stack index idx.
// @decomp va=0x141063310 symbol=sq_getfreevariable status=cleaned name=sq_getfreevariable subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_getfreevariable(SQVM* v, s32 idx, s32 nval)
{
    u32 top = v->_top;
    SQObject* stk = v->_stack;
    SQObject* o;
    if (idx >= 0)
        o = &v->_stackBase[idx - 1];
    else
        o = &stk[top + idx];
    SQObject* fv = reinterpret_cast<SQObject*>(reinterpret_cast<u8*>(o->_pRef) + 0x48) + (static_cast<s32>(o->_pad04) + nval);
    SQObject* dst = &stk[top];
    v->_top = top + 1;
    AssignObj(dst, fv);
    return 0;
}
