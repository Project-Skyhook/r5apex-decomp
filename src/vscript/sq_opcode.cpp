// @decomp-ltcg
// @decomp-flags /fp:strict
#include "sq_opcode.h"

namespace SQOpcode
{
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


struct Table : RefCounted
{
    byte reserved[0x30];
    Table* delegate;

    FORCEINLINE void ClearDelegate()
    {
        if (delegate)
        {
            if (--delegate->refs == 0)
                delegate->Release();
            delegate = nullptr;
        }
        delegate = nullptr;
    }
};
extern "C" bool SetDelegate_140B2D760(Table*, RefCounted*);
extern "C" bool Lookup_140B373C0(void*, Object&, ObjectPtr&);
extern "C" bool Get_1410A1780(VM*, Object&, Object&, ObjectPtr&, bool, bool);
extern "C" void IndexError_1410834B0(VM*, Object&, Object&);

// @decomp va=0x14109cb20 symbol=Delegate_14109CB20 status=cleaned name=SQVM::DELEGATE_OP subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Delegate_14109CB20(VM* __restrict vm, ObjectPtr& result, const Object& self, const Object& delegate)
{
    if (self.type != 0x0a000020)
    {
        SQVM_RaiseError(vm, "delegating a '%s'", TypeName_140B2BD50(self.type));
        return false;
    }
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(vm), &address);
    vm = reinterpret_cast<VM*>(address);

    if (delegate.type != 0x01000001)
    {
        if (delegate.type != 0x0a000020)
        {
            SQVM_RaiseError(vm, "using '%s' as delegate", TypeName_140B2BD50(delegate.type));
            return false;
        }
        if (!SetDelegate_140B2D760(static_cast<Table*>(self.ref), delegate.ref))
        {
            SQVM_RaiseError(vm, "delegate cycle detected");
            return false;
        }
    }
    else
    {
        Table* table = static_cast<Table*>(self.ref);
        if (table)
            table->ClearDelegate();
    }
    result = self;
    return true;
}

// @decomp va=0x141099b90 symbol=PrepareCall_141099B90 status=cleaned name=sub_141099b90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool PrepareCall_141099B90(VM* vm, Instruction* op, Object& key)
{
    unsigned object = op->object;
    Object& self = vm->frame[object];
    ObjectPtr value;
    if (!Get_1410A1780(vm, self, key, value, false, true))
    {
        const __m128i instruction = _mm_cvtsi64_si128(reinterpret_cast<s64>(op));
        op = reinterpret_cast<Instruction*>(_mm_cvtsi128_si64(instruction));
        if (self.type == 0x08004000 && Lookup_140B373C0(vm->shared->delegate, key, value))
            SQValue_Assign(&vm->frame[op->receiver], &self);
        else
        {
            IndexError_1410834B0(vm, self, key);
            return false;
        }
    }
    else
        vm->frame[op->receiver] = self.type == 0x08004000 ? static_cast<Object&>(vm->frame[0]) : self;

    vm->frame[op->target] = static_cast<const Object&>(value);
    return true;
}

// @decomp va=0x14109cda0 symbol=GetVarArg_14109CDA0 status=cleaned name=SQVM::GETVARGV_OP subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool GetVarArg_14109CDA0(VM* vm, Object& result, const Object& key, const CallInfo* frame)
{
    if (!(key.type & 0x04000000))
    {
        SQVM_RaiseError(vm, "indexing 'vargv' with %s", TypeName_140B2BD50(key.type));
        return false;
    }

    const int index = key.type == 0x05000004 ? int(key.number) : key.integer;
    if (index >= 0 && index < frame->count)
    {
        SQValue_Assign(&result, &vm->varargs[unsigned(frame->base + index)]);
        return true;
    }
    SQVM_RaiseError(vm, "vargv index out of range");
    return false;
}

struct Outer
{
    int type;
    byte name[0x1c];
    int source;
    byte info[12];
};
struct Proto : RefCounted
{
    byte reserved[0xd8];
    int count;
    Outer* outers;
};
struct ObjectList
{
    u32 context;
    Object* values;
    u32 count, capacity;
};
struct Closure : RefCounted
{
    byte reserved[0x50];
    ObjectList outers;
};
extern "C" Closure* CreateClosure_140B2B9F0(void*, const Object&);
extern "C" Object* Realloc_14108D990(Object*, u32, u32, u32);
extern "C" void Append_140B2EA90(ObjectList&, const Object&);

// @decomp va=0x14109cc60 symbol=NewClosure_14109CC60 status=cleaned name=SQVM::NewClosure subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool NewClosure_14109CC60(VM* vm, ObjectPtr& result, const Object& function)
{
    Closure* closure = CreateClosure_140B2B9F0(vm->shared, function);
    Proto* proto = static_cast<Proto*>(function.ref);
    int count = proto->count;
    if (proto->count != 0)
    {
        ObjectList& list = closure->outers;
        const u32 requested = static_cast<u32>(count);
        const u32 capacity = requested ? requested : 4;
        list.values = Realloc_14108D990(list.values, list.capacity * sizeof(Object), capacity * sizeof(Object), list.context);
        list.capacity = capacity;
        for (s64 i = 0; i < count; ++i)
        {
            Outer& outer = proto->outers[i];
            switch (outer.type)
            {
            case 0:
                Append_140B2EA90(list, vm->frame[outer.source]);
                break;
            case 1:
                Append_140B2EA90(list, vm->current->closure->outers.values[static_cast<u32>(outer.source)]);
                break;
            }
        }
    }
    result = static_cast<const Object&>(ObjectPtr(closure, 0x08000100));
    return true;
}

struct Class : RefCounted
{
    byte reserved[0x38];
    RefCounted* base;
    byte state[0x48];
    ObjectPtr attributes;
};
extern "C" Class* CreateClass_1410611A0(void*, RefCounted*);

// @decomp va=0x14109ce30 symbol=NewClass_14109CE30 status=cleaned name=SQVM::NewClass subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool NewClass_14109CE30(VM* vm, ObjectPtr& result, int base, int attributes)
{
    RefCounted* parent = nullptr;
    ObjectPtr attrs;
    if (base != 0xff)
    {
        if (vm->frame[base].type != 0x08004000)
        {
            SQVM_RaiseError(vm, "trying to inherit from a %s", TypeName_140B2BD50(vm->frame[base].type));
            return false;
        }
        parent = vm->frame[base].ref;
    }
    if (attributes != 0xff)
        attrs = vm->frame[attributes];
    {
        ObjectPtr created;
        created.type = 0x08004000;
        created.ref = CreateClass_1410611A0(vm->shared, parent);
        ++created.ref->refs;
        result = static_cast<const Object&>(created);
    }
    static_cast<Class*>(result.ref)->attributes = static_cast<const Object&>(attrs);
    return true;
}

extern "C" ObjectPtr g_sqNullValue_142348B20;
static DECOMP_NOINLINE ObjectPtr& Assign_140B1D2D0(ObjectPtr& to, const Object& from)
{
    return to = from;
}

// @decomp va=0x14109d280 symbol=GetParent_14109D280 status=cleaned name=SQVM::GetParent subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool GetParent_14109D280(VM* vm, const Object& self, ObjectPtr& result)
{
    switch (self.type)
    {
    case 0x0a000020:
    {
        RefCounted* table = static_cast<Table*>(self.ref)->delegate;
        Assign_140B1D2D0(result, table ? ObjectPtr(table, 0x0a000020) : ObjectPtr(g_sqNullValue_142348B20));
        break;
    }
    case 0x08004000:
    {
        RefCounted* base = static_cast<Class*>(self.ref)->base;
        result = static_cast<const Object&>(base ? ObjectPtr(base, 0x08004000) : ObjectPtr(g_sqNullValue_142348B20));
        break;
    }
    default:
        SQVM_RaiseError(vm, "the %s type doesn't have a parent slot", TypeName_140B2BD50(self.type));
        return false;
    }
    return true;
}
}
