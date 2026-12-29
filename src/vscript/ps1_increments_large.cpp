// Source Engine vscript: PreIncrement, PostIncrement, PreIncrementMember, and PostIncrementMember implementations.
#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        float number;
    };

    FORCEINLINE void SetInteger(int value)
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x05000002;
            flags = 0;
            ref = nullptr;
            integer = value;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x05000002;
            flags = 0;
            ref = nullptr;
            integer = value;
        }
    }
};

struct VM;
extern "C" void SetFloat_140B1D280(Object&, float);
extern "C" void Raise_1410833A0(VM*, const char*, ...);

static DECOMP_NOINLINE const char* TypeName_140B2BD50(s32 nType)
{
    switch (nType)
    {
    case 0x00000000: return "var";
    case 0x00040000: return "vector";
    case 0x01000001: return "null";
    case 0x01000008: return "bool";
    case 0x04000000: return "float or int";
    case 0x05000002: return "int";
    case 0x05000004: return "float";
    case 0x08000010: return "string";
    case 0x08000040: return "array";
    case 0x08000100: return "function";
    case 0x08000200: return "function";
    case 0x08000400: return "asset";
    case 0x08001000: return "thread";
    case 0x08002000: return "function";
    case 0x08004000: return "class";
    case 0x08010000: return "weakref";
    case 0x08080000: return "unimplemented function";
    case 0x08100000: return "structdef";
    case 0x08200000: return "struct instance";
    case 0x0a000020: return "table";
    case 0x0a000080: return "userdata";
    case 0x00000800: return "userdata";
    case 0x0a008000: return "instance";
    case 0x0a400000: return "entity";
    default: return nullptr;
    }
}

struct Record
{
    byte reserved[0x48];
    Object members[1];
};
struct Instance
{
    u32 type;
    int base;
    Record* record;
};
}

// @decomp va=0x14109c2b0 symbol=PreIncrement_14109C2B0 status=cleaned name=PreIncrement subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool PreIncrement_14109C2B0(VM* vm, Object& result, Object& value, int step)
{
    if (value.type == 0x05000002)
    {
        value.integer += step;
        result.SetInteger(value.integer);
    }
    else if (value.type == 0x05000004)
    {
        value.number += step;
        SetFloat_140B1D280(result, value.number);
    }
    else
    {
        Raise_1410833A0(vm, "Cannot increment or decrement %s", TypeName_140B2BD50(value.type));
        return false;
    }
    return true;
}

// @decomp va=0x14109c360 symbol=PostIncrement_14109C360 status=cleaned name=PostIncrement subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool PostIncrement_14109C360(VM* vm, Object& result, Object& value, int step)
{
    if (value.type == 0x05000002)
    {
        result.SetInteger(value.integer);
        value.integer += step;
        return true;
    }
    if (value.type == 0x05000004)
    {
        SetFloat_140B1D280(result, value.number);
        value.number += step;
        return true;
    }
    Raise_1410833A0(vm, "Cannot increment or decrement %s", TypeName_140B2BD50(value.type));
    return false;
}

// @decomp va=0x14109c640 symbol=PreIncrementMember_14109C640 status=cleaned name=PreIncrementMember subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool PreIncrementMember_14109C640(VM* vm, Object& result, Instance& self, int field, int step)
{
    Object& value = self.record->members[self.base + field];
    if (value.type == 0x05000002)
    {
        value.integer += step;
        result.SetInteger(value.integer);
    }
    else if (value.type == 0x05000004)
    {
        value.number += step;
        SetFloat_140B1D280(result, value.number);
    }
    else
    {
        Raise_1410833A0(vm, "Cannot increment or decrement %s", TypeName_140B2BD50(value.type));
        return false;
    }
    return true;
}

// @decomp va=0x14109c700 symbol=PostIncrementMember_14109C700 status=cleaned name=PostIncrementMember subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool PostIncrementMember_14109C700(VM* vm, Object& result, Instance& self, int field, int step)
{
    Object& value = self.record->members[self.base + field];
    if (value.type == 0x05000002)
    {
        result.SetInteger(value.integer);
        value.integer += step;
        return true;
    }
    if (value.type == 0x05000004)
    {
        SetFloat_140B1D280(result, value.number);
        value.number += step;
        return true;
    }
    Raise_1410833A0(vm, "Cannot increment or decrement %s", TypeName_140B2BD50(value.type));
    return false;
}
