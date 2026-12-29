// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vscript: SQVM::Get implementation.
#include <intrin.h>
#include <stdlib.h>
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
    union { RefCounted* ref; int integer; float number; };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag)
    {
        ref = value;
        type = tag;
        flags = 0;
        ++ref->refs;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};
struct VM;
extern "C" void SQVM_RaiseError(VM*, const char*, ...);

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

struct Shared
{
    byte pad[0x42a8];
    Object delegates[13];
};
struct VM
{
    byte data[0x58];
    Object* base;
    Shared* shared;
    byte stack[0x80];
    RefCounted* root;
};
struct Table : RefCounted
{
    byte data[0x30];
    RefCounted* delegate;
};
struct String : RefCounted
{
    byte pad[0x20];
    int length;
    byte reserved[12];
    char text[1];
};
extern "C" bool Lookup_140B373C0(RefCounted*, const Object&, ObjectPtr&);
extern "C" bool GetInstance_1410613E0(RefCounted*, const Object&, ObjectPtr&);
extern "C" bool Miles_GetClassMember_141061380(RefCounted*, const Object&, ObjectPtr&);
extern "C" bool SQArray_CopyAt(RefCounted*, int, ObjectPtr&);
extern "C" ObjectPtr* SQObjectPtr_AssignInt_140b1d230(ObjectPtr*, int);

static FORCEINLINE bool GetArray(RefCounted* array, int i, ObjectPtr& value)
{
    if (i < 0)
        return false;
    return SQArray_CopyAt(array, i, value);
}
}

// @decomp va=0x1410a1780 symbol=Get_1410A1780 status=cleaned name=SQVM::Get subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Get_1410A1780(VM* vm, const Object& self, const Object& key, ObjectPtr& value, bool raw, bool fallback)
{
    const u32 type = self.type;
    if (self.type == 0x0a000020)
    {
        RefCounted* table = self.ref;
        do
        {
            if (Lookup_140B373C0(table, key, value))
                return true;
            table = static_cast<Table*>(table)->delegate;
        } while (table);
        if (!raw && Lookup_140B373C0(vm->shared->delegates[0].ref, key, value))
            return true;
    }
    else if (self.type & 0x408000)
    {
        if (GetInstance_1410613E0(self.ref, key, value))
            return true;
        if (!raw && Lookup_140B373C0(vm->shared->delegates[10].ref, key, value))
            return true;
    }
    else if (self.type == 0x08000040)
    {
        if (key.type == 0x05000002)
            return GetArray(self.ref, key.integer, value);
        if (key.type == 0x05000004)
        {
            int i = int(key.number);
            if (float(i) == key.number)
                return GetArray(self.ref, i, value);
            SQVM_RaiseError(vm, "Cannot index %s with fractional float %g", TypeName_140B2BD50(type), key.number);
            return false;
        }
        if (!raw && Lookup_140B373C0(vm->shared->delegates[1].ref, key, value))
            return true;
    }
    else switch (int(self.type))
    {
    case 0x08000010:
        if (key.type & 0x04000000)
        {
            int i = key.type == 0x05000004 ? int(key.number) : key.integer;
            String* str = static_cast<String*>(self.ref);
            if (abs(i) < str->length)
            {
                SQObjectPtr_AssignInt_140b1d230(&value, str->text[i < 0 ? str->length - i : i]);
                return true;
            }
        }
        else if (!raw && Lookup_140B373C0(vm->shared->delegates[2].ref, key, value))
            return true;
        break;
    case 0x08000400:
        if (key.type & 0x04000000)
        {
            int i = key.type == 0x05000004 ? int(key.number) : key.integer;
            String* str = static_cast<String*>(self.ref);
            if (abs(i) < str->length)
            {
                SQObjectPtr_AssignInt_140b1d230(&value, str->text[i < 0 ? str->length - i : i]);
                return true;
            }
        }
        else if (!raw && Lookup_140B373C0(vm->shared->delegates[3].ref, key, value))
            return true;
        break;
    case 0x05000002:
        if (!raw && Lookup_140B373C0(vm->shared->delegates[4].ref, key, value))
            return true;
        break;
    case 0x05000004:
        if (!raw && Lookup_140B373C0(vm->shared->delegates[5].ref, key, value))
            return true;
        break;
    case 0x01000008:
        if (!raw && Lookup_140B373C0(vm->shared->delegates[6].ref, key, value))
            return true;
        break;
    case 0x08000200:
    case 0x08000100:
        if (!raw && Lookup_140B373C0(vm->shared->delegates[7].ref, key, value))
            return true;
        break;
    case 0x08001000:
        if (!raw && Lookup_140B373C0(vm->shared->delegates[8].ref, key, value))
            return true;
        break;
    case 0x08010000:
        if (!raw && Lookup_140B373C0(vm->shared->delegates[11].ref, key, value))
            return true;
        break;
    case 0x00040000:
        if (!raw)
        {
            if (Lookup_140B373C0(vm->root, key, value))
                return true;
            return Lookup_140B373C0(vm->shared->delegates[12].ref, key, value);
        }
        break;
    case 0x08004000:
        if (Miles_GetClassMember_141061380(self.ref, key, value))
            return true;
        break;
    case 0x0a000080:
        if (RefCounted* delegate = static_cast<Table*>(self.ref)->delegate)
            if (Get_1410A1780(vm, ObjectPtr(delegate, 0x0a000020), key, value, raw, false))
                return true;
        break;
    case 0x08200000:
        SQVM_RaiseError(vm, "Cannot index structs at runtime; declare the type of this variable");
        return false;
    }
    if (fallback && vm->base->ref == self.ref && vm->base->type == self.type && vm->base->flags == self.flags)
        return Lookup_140B373C0(vm->root, key, value);
    return false;
}
