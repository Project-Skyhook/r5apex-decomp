// @decomp-flags /fp:precise
// Squirrel allocator and math min/max helpers

#include "tier0/platform.h"

struct IMemAllocF
{
    virtual void V00();
    virtual void* Alloc(u64 sz); // +0x08
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Free(void* p);  // +0x28
};

extern IMemAllocF* g_pMemAllocF;
extern IMemAllocF* CreateGlobalMemAllocF();
extern u64 g_nSQTotalMemF;
extern u64 g_nSQContextMemF[];

extern "C" void DeleteSized(void* p, u64 sz);
extern "C" __declspec(noreturn) void InvalidParamNoInfoNoReturn();

// @decomp va=0x1410522f0 symbol=StdDeallocate8_w7 status=matched name=Std_Deallocate8 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void StdDeallocate8_w7(void* /*alloc*/, void* p, u64 count)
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

struct SQObjF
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

struct SQVMF
{
    u8 _pad00[0x58];
    SQObjF* _stackBase; // +0x58
};

struct SQRefPtrHolderF
{
    void* _p;
};

extern s32 sq_pushinteger_f(SQVMF* v, s32 n);

// @decomp va=0x141048ed0 symbol=SQ_Free64_w7 status=matched name=SQ_Free64 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_Free64_w7(SQRefPtrHolderF* holder, s32 /*unused*/, s32 ctx)
{
    void* p = holder->_p;
    g_nSQTotalMemF -= 0x40;
    g_nSQContextMemF[ctx] -= 0x40;
    if (!g_pMemAllocF)
        g_pMemAllocF = CreateGlobalMemAllocF();
    g_pMemAllocF->Free(p);
    return 0;
}

// @decomp va=0x14105d080 symbol=sq_math_min_int_w7 status=matched name=sq_math_min_int subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_math_min_int_w7(SQVMF* v)
{
    SQObjF* sb = v->_stackBase;
    s32 a = sb[1]._type == 0x05000002 ? sb[1]._nInt : static_cast<s32>(sb[1]._fFloat);
    s32 b = sb[2]._type == 0x05000002 ? sb[2]._nInt : static_cast<s32>(sb[2]._fFloat);
    s32 res = b;
    if (a < b)
        res = a;
    sq_pushinteger_f(v, res);
    return 1;
}

// @decomp va=0x14105d0d0 symbol=sq_math_max_int_w7 status=matched name=sq_math_max_int subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_math_max_int_w7(SQVMF* v)
{
    SQObjF* sb = v->_stackBase;
    s32 a = sb[1]._type == 0x05000002 ? sb[1]._nInt : static_cast<s32>(sb[1]._fFloat);
    s32 b = sb[2]._type == 0x05000002 ? sb[2]._nInt : static_cast<s32>(sb[2]._fFloat);
    s32 res = b;
    if (a > b)
        res = a;
    sq_pushinteger_f(v, res);
    return 1;
}
