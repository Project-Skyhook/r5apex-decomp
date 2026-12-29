// @decomp-flags /fp:precise
// Squirrel allocator and math integer min/max helpers

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void V00();
    virtual void* Alloc(u64 sz); // +0x08
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Free(void* p);  // +0x28
};

extern IMemAlloc* g_pMemAlloc;
extern IMemAlloc* CreateGlobalMemAlloc();
extern u64 g_nSQTotalMem;
extern u64 g_nSQContextMem[];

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

struct SQObject
{
    u32 _type;
    u32 _pad04;
    union
    {
        s32 _nInt;
        f32 _fFloat;
        void* _pVoid;
        u64 _u64;
    };
};

struct SQVM
{
    u8 _pad00[0x58];
    SQObject* _stackBase; // +0x58
};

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
