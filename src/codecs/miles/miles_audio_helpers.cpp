// @decomp-flags /fp:precise

// Squirrel VM class, string, type, allocator, math, and free-variable helpers.

#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

struct IMemAlloc
{
    virtual void V00();
    virtual void* Alloc(u64 sz); // +0x08
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Free(void* p);  // +0x28
};

struct SQRefCounted
{
    void** _vft;
    u32 _refCount;
    u32 _pad0C;
    void Release()
    {
        _refCount += -1;
        if (!_refCount)
        {
            reinterpret_cast<void (*)(SQRefCounted*)>(_vft[1])(this);
        }
    }
};

struct SQString
{
    u8 _pad00[0x28];
    void* _shared;  // +0x28
    s32 _len;       // +0x30
    u8 _pad34[0x0C];
    char _val[1];   // +0x40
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
        SQString* _pStr;
        u64 _u64;
    };
};

struct SQSharedState
{
    u8 _pad0000[0x4048];
    void* _strTable;    // +0x4048
    u8 _pad4050[0x3E0];
    s32 _nContext;      // +0x4430
    u8 _pad4434[0x0C];
    char* _scratch;     // +0x4440
    s32 _scratchSize;   // +0x4448
};

struct SQVM
{
    u8 _pad00[0x58];
    SQObject* _stackBase;   // +0x58
    SQSharedState* _shared; // +0x60
    u8 _pad68[0x10];
    u32 _top;               // +0x78
    u32 _pad7C;
    u64 _f80;
    SQObject* _stack;       // +0x88
};

extern IMemAlloc* g_pMemAlloc;
extern IMemAlloc* CreateGlobalMemAlloc();
extern u64 g_nSQTotalMem;
extern u64 g_nSQContextMem[];

struct SQClass
{
    virtual void Destruct(s32 flags); // +0x00
    u8 _pad08[0x10];
    s32 _nContext;                    // +0x18
    u8 _pad1C[0x1C];
    SQSharedState* _shared;           // +0x38
    u8 _pad40[0x68];
    void* _hookData;                  // +0xA8
    u32 _nameType;                    // +0xB0
    u32 _padB4;
    SQString* _name;                  // +0xB8
    void (*_hook)(void*, s32, s32);   // +0xC0
};

struct SQUserData
{
    u8 _pad00[0x40];
    SQRefCounted* _delegate; // +0x40
};

extern char* SQ_Realloc(char* p, s32 oldSize, s32 newSize, s32 ctx);
extern const char* IdType2Name(u32 type);
extern s32 sq_sprintf(char* dst, const char* fmt, ...);
extern s32 sq_throwerror(SQVM* v, const char* err);
extern s32 sq_snprintf(char* dst, s64 size, const char* fmt, ...);
extern SQString* SQString_Create(void* strTable, const char* s, s32 len);

// Releases and clears the delegate object attached to an SQUserData instance.
// @decomp va=0x141060f30 symbol=SQUserData_ReleaseDelegate status=cleaned name=SQUserData::ReleaseDelegate subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQUserData_ReleaseDelegate(SQUserData* self)
{
    if (!self)
        return;
    SQRefCounted* d = self->_delegate;
    if (d)
    {
        d->_refCount += -1;
        if (d->_refCount == 0)
        {
            SQRefCounted* p = self->_delegate;
            reinterpret_cast<void (*)(SQRefCounted*)>(p->_vft[1])(p);
        }
        self->_delegate = nullptr;
    }
    self->_delegate = nullptr;
}

// Formats and throws an "unexpected type <name>" error on the Squirrel VM.
// @decomp va=0x1410615d0 symbol=sq_aux_invalidtype status=cleaned name=sq_aux_invalidtype subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_aux_invalidtype(SQVM* v, u32 type)
{
    SQSharedState* ss = v->_shared;
    if (ss->_scratchSize < 100)
    {
        ss->_scratch = SQ_Realloc(ss->_scratch, ss->_scratchSize, 150, ss->_nContext);
        ss->_scratchSize = 150;
    }
    sq_sprintf(ss->_scratch, "unexpected type %s", IdType2Name(type));
    const char* err = v->_shared->_scratch;
    return sq_throwerror(v, err);
}

// Computes the Squirrel one-at-a-time string hash seeded with h.
// @decomp va=0x141062aa0 symbol=sq_hashstr status=cleaned name=sq_hashstr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE u64 sq_hashstr(const char* s, u64 h)
{
    char c;
    while ((c = *s++) != '\0')
    {
        h = (h + c) * 0x401;
        h ^= (h >> 6);
    }
    return h;
}

// Invokes any release hook, destroys, accounts for 0xD0 bytes, and frees an SQClass.
// @decomp va=0x141067740 symbol=SQClass_Release status=cleaned name=SQClass::Release subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQClass_Release(SQClass* self)
{
    if (self->_hook)
        self->_hook(self->_hookData, 0, self->_nContext);
    self->Destruct(0);
    SQSharedState* ss = self->_shared;
    g_nSQTotalMem -= 0xD0;
    g_nSQContextMem[ss->_nContext] -= 0xD0;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    g_pMemAlloc->Free(self);
}

// Formats a human-readable description ("/*class*/ <name>" or "/*unnamed class*/").
// @decomp va=0x1410677c0 symbol=SQClass_Describe status=cleaned name=SQClass::Describe subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQClass_Describe(SQClass* self, char* buf, s32 len)
{
    const char* name = self->_name->_val;
    if (self->_nameType == 0x01000001)
        return sq_snprintf(buf, len, "/*unnamed class*/", name);
    return sq_snprintf(buf, len, "/*class*/ %s", name);
}

// Destroys, accounts for 0x98 bytes, and frees an SQFunctionProtoUnimplemented.
// @decomp va=0x141068b20 symbol=SQFuncProtoUnimpl_Release status=cleaned name=SQFunctionProtoUnimplemented::Release subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQFuncProtoUnimpl_Release(SQClass* self)
{
    self->Destruct(0);
    s64 ctx = self->_nContext;
    g_nSQTotalMem -= 0x98;
    g_nSQContextMem[ctx] -= 0x98;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    g_pMemAlloc->Free(self);
}

// Returns a pointer to the inline payload of a stack slot if its type is 0x40000.
// @decomp va=0x141063a40 symbol=sq_gettypeptr status=cleaned name=sq_gettypeptr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* sq_gettypeptr(SQVM* v, s32 idx)
{
    SQObject* o;
    if (idx >= 0)
        o = &v->_stackBase[idx - 1];
    else
        o = &v->_stack[v->_top + idx];
    if (o->_type == 0x40000)
        return &o->_pad04;
    return nullptr;
}

// Assigns a dev-only string label to the native closure at the top of the VM stack.
// @decomp va=0x141062510 symbol=sq_setnativeclosuredevonly status=cleaned name=sq_setnativeclosuredevonly subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_setnativeclosuredevonly(SQVM* v, s32 idx, const char* name)
{
    u32 slot = v->_top - 1;
    u64 addr;
    _addcarry_u64(0, static_cast<u64>(slot) * sizeof(SQObject), reinterpret_cast<u64>(v->_stack), &addr);
    SQObject o = *reinterpret_cast<SQObject*>(addr);
    if (o._type == 0x08000200)
    {
        SQSharedState* ss = v->_shared;
        SQString* s = SQString_Create(ss->_strTable, name, -1);
        SQObject tmp;
        tmp._type = 0x08000010;
        tmp._pad04 = 0;
        tmp._pStr = s;
        s->_shared = ss;
        SQRefCounted* ref = reinterpret_cast<SQRefCounted*>(s);
        SQObject* dst = reinterpret_cast<SQObject*>(reinterpret_cast<u8*>(o._pRef) + 0x80);
        ref->_refCount += 2;
        if (dst->_type & 0x08000000)
        {
            SQRefCounted* oldRef = dst->_pRef;
            *dst = tmp;
            oldRef->Release();
        }
        else
        {
            *dst = tmp;
        }
        ref->_refCount += -1;
        if (ref->_refCount == 0)
            reinterpret_cast<void (*)(SQRefCounted*)>(ref->_vft[1])(ref);
        return 0;
    }
    return sq_throwerror(v, "the object is not a nativeclosure");
}

extern "C" void DeleteSized(void* p, u64 sz);
extern "C" __declspec(noreturn) void InvalidParamNoInfoNoReturn();

// Deallocates count 8-byte elements, unwinding over-aligned header for allocations >= 4 KB.
// @decomp va=0x1410522f0 symbol=StdDeallocate8 status=cleaned name=std::allocator::deallocate_8 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void StdDeallocate8(void* /*alloc*/, void* p, u64 count)
{
    u64 bytes = count * 8;
    if (bytes >= 0x1000)
    {
        uintptr_t pv = reinterpret_cast<uintptr_t>(p);
        uintptr_t raw = reinterpret_cast<uintptr_t*>(pv)[-1];
        bytes += 0x27;
        uintptr_t diff = pv - raw;
        if (diff < 8 || diff > 0x27)
            InvalidParamNoInfoNoReturn();
        p = reinterpret_cast<void*>(raw);
    }
    DeleteSized(p, bytes);
}

struct SQRefPtrHolder
{
    void* _p;
};

extern s32 sq_pushinteger(SQVM* v, s32 n);

// Accounts for and frees a fixed 64-byte Squirrel allocation in the given context.
// @decomp va=0x141048ed0 symbol=SQ_Free64 status=cleaned name=SQ_Free64 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_Free64(SQRefPtrHolder* holder, s32 /*unused*/, s32 ctx)
{
    void* p = holder->_p;
    g_nSQTotalMem -= 0x40;
    g_nSQContextMem[ctx] -= 0x40;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    g_pMemAlloc->Free(p);
    return 0;
}

// Squirrel math binding: returns the smaller of two integer/numeric arguments.
// @decomp va=0x14105d080 symbol=sq_math_min_int status=cleaned name=sq_math_min_int subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_math_min_int(SQVM* v)
{
    SQObject* sb = v->_stackBase;
    s32 a = sb[1]._type == 0x05000002 ? sb[1]._nInt : static_cast<s32>(sb[1]._fFloat);
    s32 b = sb[2]._type == 0x05000002 ? sb[2]._nInt : static_cast<s32>(sb[2]._fFloat);
    s32 res = b;
    if (a < b)
        res = a;
    sq_pushinteger(v, res);
    return 1;
}

// Squirrel math binding: returns the larger of two integer/numeric arguments.
// @decomp va=0x14105d0d0 symbol=sq_math_max_int status=cleaned name=sq_math_max_int subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_math_max_int(SQVM* v)
{
    SQObject* sb = v->_stackBase;
    s32 a = sb[1]._type == 0x05000002 ? sb[1]._nInt : static_cast<s32>(sb[1]._fFloat);
    s32 b = sb[2]._type == 0x05000002 ? sb[2]._nInt : static_cast<s32>(sb[2]._fFloat);
    s32 res = b;
    if (a > b)
        res = a;
    sq_pushinteger(v, res);
    return 1;
}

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
