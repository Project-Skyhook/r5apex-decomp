// Particles: implements FindString, FindAsset.
#include "tier0/platform.h"

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    int top;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" int InvalidType_1410615D0(VM*, int);
extern "C" int Error_1410651E0(VM*, const char*);
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" void PushInteger_141061C70(VM*, int);

static FORCEINLINE int Length(VM* vm, const Value& v)
{
    const s32 type = v.type;
    switch (type)
    {
    case 0x8000010:
    case 0x8000400:
        return *reinterpret_cast<const int*>(v.stringObject + 0x30);
    case 0x8000040:
        return *reinterpret_cast<const int*>(v.stringObject + 0x50);
    case 0xA000020:
        return *reinterpret_cast<const int*>(v.stringObject + 0x54);
    case 0xA000080:
        return *reinterpret_cast<const int*>(v.stringObject + 0x48);
    default:
        return InvalidType_1410615D0(vm, type);
    }
}

static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.type = 0x01000001;
    tmp.padding = 0;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, &tmp);
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

template<bool asset>
static FORCEINLINE bool GetString(VM* vm, int index, const char** output)
{
    Value* arg = &vm->args[index];
    if (arg->type != (asset ? 0x08000400 : 0x08000010))
    {
        Value temporary;
        WrongType(vm, arg, temporary, asset ? "asset" : "string");
        return false;
    }
    *output = arg->Text();
    return true;
}

}

// @decomp va=0x140b21af0 symbol=FindString_140B21AF0 status=cleaned name=FindString subsys=particles
extern "C" DECOMP_NOINLINE int FindString_140B21AF0(VM* vm)
{
    int start = 0;
    const char* text;
    const char* pattern;
    int count = vm->top - vm->base;
    if (count <= 1 || !GetString<false>(vm, 0, &text) || !GetString<false>(vm, 1, &pattern))
        return Error_1410651E0(vm, "invalid param");
    Value* args = vm->args;
    if (count > 2 && (args[2].type & 0x04000000))
        start = args[2].type == 0x05000004 ? int(args[2].number) : args[2].integer;
    if (Length(vm, args[0]) > start && start >= 0)
    {
        const char* found = Find_14119E548(text + start, pattern);
        if (found)
        {
            PushInteger_141061C70(vm, int(found - text));
            return 1;
        }
    }
    return 0;
}

// @decomp va=0x140b21e90 symbol=FindAsset_140B21E90 status=cleaned name=FindAsset subsys=particles
extern "C" DECOMP_NOINLINE int FindAsset_140B21E90(VM* vm)
{
    int start = 0;
    const char* text;
    const char* pattern;
    int count = vm->top - vm->base;
    if (count <= 1 || !GetString<true>(vm, 0, &text) || !GetString<false>(vm, 1, &pattern))
        return Error_1410651E0(vm, "invalid param");
    Value* args = vm->args;
    if (count > 2 && (args[2].type & 0x04000000))
        start = args[2].type == 0x05000004 ? int(args[2].number) : args[2].integer;
    if (Length(vm, args[0]) > start && start >= 0)
    {
        const char* found = Find_14119E548(text + start, pattern);
        if (found)
        {
            PushInteger_141061C70(vm, int(found - text));
            return 1;
        }
    }
    return 0;
}
