// Source Engine Squirrel/script binding helpers.
#include "tier0/platform.h"

struct RefObj
{
    void** vtbl;
    u32    refs;
    void   Release() { reinterpret_cast<void(__fastcall*)(RefObj*)>(vtbl[1])(this); }
};

struct SQVal
{
    u32 type;
    u32 pad_04;
    RefObj* ref;
    const char* Text() const { return reinterpret_cast<const char*>(ref) + 0x40; }
};

struct SQVM
{
    u8     pad_00[0x58];
    SQVal* stackBase;
    u8     pad_60[0x18];
    u32    top;
    u8     pad_7c[0x0c];
    SQVal* stack;
};

extern "C" {
void __fastcall SQVM_PrintObjVal_14109aed0(SQVM* vm, const SQVal* obj, SQVal* out);
void __cdecl SQVM_RaiseError_1410833a0(SQVM* vm, const char* fmt, ...);
}

static FORCEINLINE void AssignSQVal(SQVal* dst, const SQVal& src)
{
    if (src.type & 0x8000000u)
        ++src.ref->refs;
    if (dst->type & 0x8000000u)
    {
        RefObj* old = dst->ref;
        *dst = src;
        old->refs += -1;
        if (old->refs == 0)
            old->Release();
    }
    else
    {
        *dst = src;
    }
}

// Push class object of an instance argument onto the Squirrel stack.
// @decomp va=0x140b24020 symbol=SQ_InstanceGetClass_nm4 status=cleaned name=sub_140b24020 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_InstanceGetClass_nm4(SQVM* vm)
{
    SQVal* arg = vm->stackBase;
    SQVal tmp;
    SQVal cls;
    if (arg->type != 0xa008000u)
    {
        tmp.type = 0x1000001u;
        tmp.pad_04 = 0;
        tmp.ref = nullptr;
        SQVM_PrintObjVal_14109aed0(vm, arg, &tmp);
        SQVM_RaiseError_1410833a0(vm, "wrong argument type, expected '%s' got '%.50s'", "instance", tmp.Text());
        if ((tmp.type & 0x8000000u) != 0 && --tmp.ref->refs == 0)
            tmp.ref->Release();
        return -1;
    }
    cls.type = 0x8004000u;
    cls.pad_04 = 0;
    cls.ref = *reinterpret_cast<RefObj**>(reinterpret_cast<u8*>(arg->ref) + 0x48);
    ++cls.ref->refs;
    u32 t = vm->top;
    vm->top = t + 1;
    AssignSQVal(&vm->stack[t], cls);
    if ((cls.type & 0x8000000u) != 0 && --cls.ref->refs == 0)
        cls.ref->Release();
    return 1;
}
