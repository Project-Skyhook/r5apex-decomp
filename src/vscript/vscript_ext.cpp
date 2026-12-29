// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>

// --- Merged from ps1_add_constant_large.cpp ---
namespace src_u0 {
// Source Engine vscript: AddConstant implementation.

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
    RefCounted* ref;

    FORCEINLINE bool operator==(const Object& other) const
    {
        return ref == other.ref && type == other.type && flags == other.flags;
    }

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Constant
{
    ObjectPtr name, value;
    void* type;
};

struct Local
{
    ObjectPtr name;
    void* type;
};

struct Compiler
{
    Local locals[256];
    int scopes[65];
    int depth;
    byte pad[0x3910 - 0x1908];
    Constant constants[32];
    int count;
};

extern "C" void Error_141084F60(Compiler*, const char*, ...);
extern "C" void NameError_141084F90(Compiler*, const Object&, const char*, ...);
}

// @decomp va=0x1410882c0 symbol=AddConstant_1410882C0 status=cleaned name=AddConstant subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void AddConstant_1410882C0(Compiler* state, const Object& name,
                                                   const Object& value, void* type)
{
    if (state->count >= 32)
        Error_141084F60(state, "Too many consts");

    for (int i = 0; i < state->count; ++i)
    {
        if (state->constants[i].name == name)
            NameError_141084F90(state, name, "Const \"%s\" already exists in this scope", name.Text());
    }
    for (int i = state->scopes[state->depth]; i < state->scopes[0]; ++i)
    {
        if (state->locals[i].name == name)
            NameError_141084F90(state, name, "Local \"%s\" already exists in this scope", name.Text());
    }

    state->constants[state->count].name = name;
    state->constants[state->count].value = value;
    state->constants[state->count].type = type;
    ++state->count;
}
} // namespace src_u0

// --- Merged from ps1_add_local_large.cpp ---
namespace src_u1 {
// Source Engine vscript: AddLocal implementation.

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
    RefCounted* ref;

    FORCEINLINE bool operator==(const Object& other) const
    {
        return ref == other.ref && type == other.type && flags == other.flags;
    }

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Constant
{
    ObjectPtr name, value;
    void* type;
};

struct Local
{
    ObjectPtr name;
    int slot;
};

struct Variable
{
    void* type;
    ObjectPtr name;
    int end;
};

struct Compiler
{
    Local locals[256];
    int scopes[65];
    int depth;
    int variableCount;
    Variable variables[256];
    Constant constants[32];
    int count;
};

extern "C" void Error_141084F60(Compiler*, const char*, ...);
extern "C" void NameError_141084F90(Compiler*, const Object&, const char*, ...);
}

// @decomp va=0x141088040 symbol=AddLocal_141088040 status=cleaned name=AddLocal subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int AddLocal_141088040(Compiler* state, const Object& name,
                                                void* type, bool allowShadow)
{
    if (state->scopes[0] >= 256)
        Error_141084F60(state, "Too many locals in this scope");

    for (int i = 0; i < state->count; ++i)
    {
        if (state->constants[i].name == name)
            NameError_141084F90(state, name, "Const \"%s\" already exists in this scope", name.Text());
    }
    if (!allowShadow)
    {
        for (int i = 0; i < state->scopes[0]; ++i)
        {
            if (state->locals[i].name == name)
                NameError_141084F90(state, name, "Local \"%s\" already exists in this scope", name.Text());
        }
    }
    if (state->variableCount >= 256)
        NameError_141084F90(state, name, "Too many locals in this function");

    state->locals[state->scopes[0]].name = name;
    state->locals[state->scopes[0]].slot = state->variableCount;
    ++state->scopes[0];
    state->variables[state->variableCount].name = name;
    state->variables[state->variableCount].end = -1;
    state->variables[state->variableCount].type = type;
    return state->variableCount++;
}
} // namespace src_u1

// --- Merged from ps1_add_parameter_large.cpp ---
namespace src_u2 {
// Source Engine vscript: AddParameter implementation.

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
    RefCounted* ref;


};
struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const Object& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};
struct State
{
    byte pad[0x1928];
    struct Local { int slot; byte data[28]; } locals[256];
    byte pad2[0x4330 - 0x3928];
    int stackSize;
    byte pad3[0x43c8 - 0x4334];
    int context;
    ObjectPtr* params;
    u32 count;
    u32 capacity;
};
extern "C" void PushLocal_141085F60(State*, const Object*, void*);
extern "C" ObjectPtr* Resize_14108D990(ObjectPtr*, u32, u32, int);
extern "C" int RecordLocal_141088040(State*, const Object*, void*, int);
}

// @decomp va=0x141086220 symbol=AddParameter_141086220 status=cleaned name=AddParameter subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void AddParameter_141086220(State* state, const Object* name, void* info)
{
    PushLocal_141085F60(state, name, info);
    {
        ObjectPtr value(*name);
        if (state->capacity <= state->count)
        {
            u32 size = state->count * 2;
            u32 requested = size ? size : 4;
            state->params = Resize_14108D990(state->params, state->capacity * sizeof(ObjectPtr),
                                             requested * sizeof(ObjectPtr), state->context);
            state->capacity = requested;
        }
        new (&state->params[state->count++]) ObjectPtr(value);
    }
    int index = RecordLocal_141088040(state, name, info, 0);
    state->locals[index].slot = state->stackSize - 1;
}
} // namespace src_u2

// --- Merged from ps1_append_outer_large.cpp ---
namespace src_u3 {
// Source Engine vscript: AppendOuter implementation.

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
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Outer
{
    u32 type;
    ObjectPtr source, name;
    u64 index;
};
struct OuterList
{
    u32 context;
    Outer* entries;
    u32 count, capacity;
};
extern "C" Outer* Reallocate_14108D990(Outer*, u32, u32, u32);
}

// @decomp va=0x141088500 symbol=AppendOuter_141088500 status=cleaned name=AppendOuter subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Outer* AppendOuter_141088500(OuterList* list, const Outer& value)
{
    if (list->capacity <= list->count)
    {
        u32 n = list->count * 2;
        u32 size = n ? n : 4;
        list->entries = Reallocate_14108D990(list->entries, list->capacity * sizeof(Outer), size * sizeof(Outer), list->context);
        list->capacity = size;
    }

    Outer* item = new (&list->entries[list->count++]) Outer;
    item->type = value.type;
    item->name = static_cast<const Object&>(value.name);
    item->source = static_cast<const Object&>(value.source);
    item->index = value.index;
    return item;
}
} // namespace src_u3

// --- Merged from ps1_bitwise_large.cpp ---
namespace src_u4 {
// Source Engine vscript: SQVM::BW_OP and SQVM::NEG_OP implementations.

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
    union
    {
        struct { u32 type; float x, y, z; };
        struct
        {
            u32 tag, flags;
            union
            {
                RefCounted* ref;
                int integer;
                float number;
            };
        };
    };

    FORCEINLINE void SetVectorType()
    {
        u32 old = type;
        type = 0x40000;
        if ((old & 0x08000000) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM;
extern "C" void SetInt_140B1D230(Object&, int);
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
}

// @decomp va=0x141098df0 symbol=Bitwise_141098DF0 status=cleaned name=SQVM::BW_OP subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Bitwise_141098DF0(VM* vm, u32 op, Object& result, const Object& a, const Object& b)
{
    int left = a.integer;
    int right = b.integer;
    if (a.type == 0x05000002 && b.type == 0x05000002)
    {
        switch (op)
        {
        case 0: SetInt_140B1D230(result, left & right); break;
        case 2: SetInt_140B1D230(result, left | right); break;
        case 3: SetInt_140B1D230(result, left ^ right); break;
        case 4: SetInt_140B1D230(result, left << right); break;
        case 5: SetInt_140B1D230(result, left >> right); break;
        case 6: SetInt_140B1D230(result, static_cast<u32>(left) >> right); break;
        default:
            Raise_1410833A0(vm, "internal vm error bitwise op failed");
            return false;
        }
        return true;
    }
    Raise_1410833A0(vm, "bitwise op between '%s' and '%s'", TypeName_140B2BD50(a.type), TypeName_140B2BD50(b.type));
    return false;
}

// @decomp va=0x14109a9f0 symbol=Negate_14109A9F0 status=cleaned name=SQVM::NEG_OP subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Negate_14109A9F0(VM* vm, Object& result, const Object& a)
{
    switch (static_cast<int>(a.type))
    {
    case 0x05000002:
        SetInt_140B1D230(result, -a.integer);
        return true;
    case 0x05000004:
        SetFloat_140B1D280(result, -a.number);
        return true;
    case 0x40000:
        result.SetVectorType();
        result.x = -a.x;
        result.y = -a.y;
        result.z = -a.z;
        return true;
    default:
        Raise_1410833A0(vm, "attempt to negate a %s", TypeName_140B2BD50(a.type));
        return false;
    }
}
} // namespace src_u4

// --- Merged from ps1_clear_buckets_large.cpp ---
namespace src_u5 {
// Source Engine vscript: ClearBuckets implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}


struct Storage
{
    void* data;
    s64 capacity;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (void* allocation = data)
        {
            auto mem = Memory();
            mem->methods->Free(mem, allocation);
            data = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE ~Storage() { Purge(); }
};
struct Bucket : Storage
{
    int count;
    FORCEINLINE ~Bucket()
    {
        count = 0;
        Purge();
    }
};
extern "C" Bucket* g_Buckets_1660AB280;
extern "C" int g_Count_1660AB298;
}

// @decomp va=0x1410989f0 symbol=ClearBuckets_1410989F0 status=cleaned name=ClearBuckets subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ClearBuckets_1410989F0()
{
    for (int i = g_Count_1660AB298 - 1; i >= 0; --i)
        g_Buckets_1660AB280[i].~Bucket();
    g_Count_1660AB298 = 0;
}
} // namespace src_u5

// --- Merged from ps1_create_instance_large.cpp ---
namespace src_u6 {
// Source Engine vscript: CreateInstance implementation.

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
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct Class;
extern "C" RefCounted* Create_141067840(void*, Class*);

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(void* shared, Class* type) : Object{0x0a008000, 0, nullptr}
    {
        ref = Create_141067840(shared, type);
        ++ref->refs;
    }

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) : Object{tag, 0, value}
    {
        ++value->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Class : RefCounted
{
    byte state[0x28];
    void* shared;
    void* members;
    Class* base;
    byte fields[0x78];
    bool locked;
};
struct SharedState
{
    byte state[0x4088];
    Object constructor;
};
struct VM
{
    byte state[0x60];
    SharedState* shared;
};
static DECOMP_NOINLINE void Lock_141067710(Class* type)
{
    if (!type->locked)
    {
        type->locked = true;
        if (type->base)
            Lock_141067710(type->base);
    }
}
extern "C" bool Lookup_141061380(Class*, const Object&, Object&);
}

// @decomp va=0x1410a0bd0 symbol=CreateInstance_1410A0BD0 status=cleaned name=CreateInstance subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool CreateInstance_1410A0BD0(VM* vm, Class* type, ObjectPtr& result, Object& constructor)
{
    if (!type->locked)
    {
        type->locked = true;
        if (type->base)
            Lock_141067710(type->base);
    }
    result = static_cast<const Object&>(ObjectPtr(type->shared, type));
    if (!Lookup_141061380(type, vm->shared->constructor, constructor))
        constructor.Null();
    return true;
}
} // namespace src_u6

// --- Merged from ps1_delete_slot_large.cpp ---
namespace src_u7 {
// Source Engine vscript: SQVM::DeleteSlot implementation.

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
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) : Object{tag, 0, value}
    {
        ++value->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};
struct VM;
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

extern "C" __declspec(noalias) bool Lookup_140B373C0(RefCounted*, const Object&, ObjectPtr&);
extern "C" void Remove_140B36B60(RefCounted*, const Object&);
extern "C" void IndexError_1410834B0(VM*, const Object&, const Object&);
}

// @decomp va=0x1410a2380 symbol=DeleteSlot_1410A2380 status=cleaned name=SQVM::DeleteSlot subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool DeleteSlot_1410A2380(VM* vm, ObjectPtr self, ObjectPtr key, ObjectPtr& result)
{
    switch (static_cast<int>(self.type))
    {
    case 0x0a000020:
    case 0x0a000080:
    case 0x0a008000:
    case 0x0a400000:
    {
        ObjectPtr value;
        if (self.type == 0x0a000020)
        {
            if (Lookup_140B373C0(self.ref, key, value))
            {
                Remove_140B36B60(self.ref, key);
                result = static_cast<const Object&>(value);
                return true;
            }
            IndexError_1410834B0(vm, self, key);
            return false;
        }
        Raise_1410833A0(vm, "cannot delete a slot from %s", TypeName_140B2BD50(self.type));
        return false;
    }
    default:
        Raise_1410833A0(vm, "attempt to delete a slot from a %s", TypeName_140B2BD50(self.type));
        return false;
    }
}
} // namespace src_u7

// --- Merged from ps1_finalize_proto_large.cpp ---
namespace src_u8 {
// Source Engine vscript: SQFunctionProto::Finalize implementation.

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
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct Local
{
    byte info[24];
    Object name;
    byte reserved[8];
};
struct Proto
{
    byte reserved[0xa8];
    int literalCount;
    Object* literals;
    byte pad[16];
    int functionCount;
    Object* functions;
    byte code[16];
    int localCount;
    Local* locals;
    int defaultCount;
    Object* defaults;
};
}

// @decomp va=0x141083fe0 symbol=FinalizeProto_141083FE0 status=cleaned name=SQFunctionProto::Finalize subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void FinalizeProto_141083FE0(Proto* proto)
{
    for (int i = 0; i < proto->functionCount; ++i)
        proto->functions[i].Null();
    for (int i = 0; i < proto->literalCount; ++i)
        proto->literals[i].Null();
    for (int i = 0; i < proto->localCount; ++i)
        proto->locals[i].name.Null();
    for (int i = 0; i < proto->defaultCount; ++i)
        proto->defaults[i].Null();
    proto->defaultCount = 0;
}
} // namespace src_u8

// --- Merged from ps1_finalize_vm_large.cpp ---
namespace src_u9 {
// Source Engine vscript: SQVM::Finalize implementation.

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
    RefCounted* ref;

    FORCEINLINE Object() : type(0x01000001), flags(0), ref(nullptr) {}

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct CallInfo
{
    void* ip;
    void* literals;
    Object closure;
    Object generator;
    u64 stack;
    u64 base;
    unsigned state;
    unsigned flags;
};
struct VM
{
    byte reserved[0x68];
    void* debugHook;
    void* hookContext;
    byte pad[16];
    Object* stack;
    int count;
    byte storage[0x1c];
    Object root;
    void* user;
    byte frames[0x18];
    Object lastError;
    Object errorHandler;
    Object debugHookClosure;
};
extern "C" void Resize_1410A2820(void*, unsigned, const CallInfo&);
}

// @decomp va=0x14109a420 symbol=FinalizeVM_14109A420 status=cleaned name=SQVM::Finalize subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void FinalizeVM_14109A420(VM* vm)
{
    vm->lastError.Null();
    vm->errorHandler.Null();
    vm->debugHookClosure.Null();
    vm->debugHook = nullptr;
    vm->hookContext = nullptr;
    vm->root.Null();
    CallInfo info = CallInfo();
    info.flags = 0;
    Resize_1410A2820(vm->frames, 0, info);
    int count = vm->count;
    if (count > 0)
    {
        for (unsigned i = 0; i < unsigned(count); ++i)
            vm->stack[i].Null();
    }
}
} // namespace src_u9

// --- Merged from ps1_func_state_large.cpp ---
namespace src_u10 {
// Source Engine vscript: InitFuncState implementation.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr()
    {
        type = 0x01000001;
        flags = 0;
        ref = nullptr;
    }
    FORCEINLINE ObjectPtr(SharedState* ss);
    FORCEINLINE ObjectPtr(RefCounted* obj, u32 tag)
    {
        type = tag;
        flags = 0;
        ref = obj;
        ++obj->refs;
    }

    FORCEINLINE explicit ObjectPtr(int n)
    {
        raw = 0;
        integer = n;
        type = 0x5000002;
        flags = 0;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct SharedState
{
    byte reserved[0x4430];
    int context;
};
extern "C" RefCounted* CreateTable_140B1D370(SharedState*, int, int);

FORCEINLINE ObjectPtr::ObjectPtr(SharedState* ss)
{
    type = 0x0a000020;
    flags = 0;
    ref = CreateTable_140B1D370(ss, 0, ss->context);
    ++ref->refs;
}

struct Local
{
    ObjectPtr name;
    u64 location;
};
struct UniqueLocal
{
    u64 index;
    ObjectPtr name;
    u64 location;
};
struct LocalValue
{
    ObjectPtr name;
    ObjectPtr value;
    u64 info;
};

struct Vector
{
    int context;
    void* storage;
    unsigned count, capacity;
    FORCEINLINE explicit Vector(int c) : context(c), storage(nullptr), count(0), capacity(0) {}
};

struct FuncState
{
    Local locals[256];
    int localCount;
    int scopeIndex[64];
    int scopeDepth, uniqueIndex;
    UniqueLocal uniqueLocals[256];
    LocalValue constants[32];
    int constantCount;
    LocalValue variables[32];
    int variableCount, returnExpression;
    Vector localVars, targets, unusedLocals;
    int stackSize;
    bool varargs;
    Vector breaks, continues;
    ObjectPtr functions;
    Vector types, parameters, outerValues, instructions, pointers;
    int firstOptimizable;
    Vector localInfo;
    ObjectPtr literals, strings, name, source;
    int line, literalCount, functionCount;
    Vector lines;
    FuncState* parent;
    Vector breakTargets, continueTargets, defaults;
    int lastLine, traps;
    bool optimize;
    SharedState* shared;
    Vector children;
    byte* expressionStart;
    int expressionSize;
    void* lexer;
    void* knownType;
    void* error;
    void* errorTarget;

    FORCEINLINE FuncState(SharedState* ss, FuncState* outer, void* handler, void* target, void* lex, int c)
        : localVars(c), targets(c), unusedLocals(c), breaks(c), continues(c),
          types(c), parameters(c), outerValues(c), instructions(c), pointers(c),
          localInfo(c), lines(c), breakTargets(c), continueTargets(c), defaults(c), children(c)
    {
        literalCount = functionCount = 0;
        literals = ObjectPtr(ss);
        strings = ObjectPtr(ss);
        functions = ObjectPtr(ss);
        shared = ss;
        error = handler;
        errorTarget = target;
        lexer = lex;
        lastLine = traps = 0;
        optimize = true;
        firstOptimizable = 0;
        parent = outer;
        stackSize = 0;
        variableCount = returnExpression = 0;
        varargs = false;
        expressionStart = nullptr;
        localCount = 0;
        constantCount = 0;
        scopeDepth = uniqueIndex = 0;
    }
};
static_assert(sizeof(FuncState) == 0x4560, "Compiler state");
}

// @decomp va=0x141084270 symbol=InitFuncState_141084270 status=cleaned name=InitFuncState subsys=squirrel_vm
extern "C" DECOMP_NOINLINE FuncState* InitFuncState_141084270(FuncState* self, SharedState* shared,
    FuncState* parent, void* error, void* target, void* lexer, int context)
{
    return new (self) FuncState(shared, parent, error, target, lexer, context);
}
} // namespace src_u10

// --- Merged from ps1_increments_large.cpp ---
namespace src_u11 {
// Source Engine vscript: PreIncrement, PostIncrement, PreIncrementMember, and PostIncrementMember implementations.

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
} // namespace src_u11

// --- Merged from ps1_index_lookup_large.cpp ---
namespace src_u12 {
// Source Engine vscript: GetLiteralIndex and GetSymbolIndex implementations.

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
    };


    FORCEINLINE void Set(int value)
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

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() { type = 0x01000001; flags = 0; ref = nullptr; }
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};
struct State
{
    byte pad[0x43a8];
    void* symbols;
    byte pad2[0xa0];
    void* literals;
    byte pad3[0x34];
    int literalCount;
    int symbolCount;
};
extern "C" bool Lookup_140B373C0(void*, const Object*, Object*);
extern "C" void Insert_140B37490(void*, const Object*, const Object*);
}

// @decomp va=0x141084fe0 symbol=GetLiteralIndex_141084FE0 status=cleaned name=GetLiteralIndex subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int GetLiteralIndex_141084FE0(State* state, const Object* key)
{
    ObjectPtr index;
    if (!Lookup_140B373C0(state->literals, key, &index))
    {
        index.Set(state->literalCount);
        Insert_140B37490(state->literals, key, &index);
        ++state->literalCount;
    }
    return index.integer;
}

// @decomp va=0x1410850b0 symbol=GetSymbolIndex_1410850B0 status=cleaned name=GetSymbolIndex subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int GetSymbolIndex_1410850B0(State* state, const Object* key)
{
    ObjectPtr index;
    if (!Lookup_140B373C0(state->symbols, key, &index))
    {
        index.Set(state->symbolCount);
        Insert_140B37490(state->symbols, key, &index);
        ++state->symbolCount;
    }
    return index.integer;
}
} // namespace src_u12

// --- Merged from ps1_init_vm_large.cpp ---
namespace src_u13 {
// Source Engine vscript: InitVM implementation.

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
    RefCounted* ref;

    Object() : type(0x1000001), flags(0), ref(nullptr) {}

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct Vector
{
    int context;
    void* data;
    unsigned count, capacity;
    Vector(int c) : context(c), data(nullptr), count(0), capacity(0) {}
};

struct VM;
struct SharedState
{
    byte reserved[0x4288];
    VM* head;
};

extern "C" void* VMTable_1415BA308[];
struct VM
{
    void** methods;
    u32 refs;
    void* weak;
    int context;
    void* user;
    VM* next;
    VM* prev;
    SharedState* owner;
    void* current;
    byte reserved[0x18];
    SharedState* shared;
    void* debugHook;
    void* errorHook;
    int top;
    Vector stack, varargs;
    Object temp;
    int stackGuard, capacity;
    Vector callData;
    Object root, lastError, handler;
    Vector traps;
    u64 nativeState;
    int callDepth;
    int target;
    int trapCount;
    int args;
    u64 status;
    int depth;
    int suspended;
    Object result;

    FORCEINLINE VM(SharedState* ss, int c) :
        methods(VMTable_1415BA308), refs(0), weak(nullptr), context(c),
        stack(c), varargs(c), callData(c), traps(c), depth(0)
    {
        shared = ss;
        target = trapCount = 0;
        status = ~u64(0);
        args = 0;
        nativeState = 0;
        callDepth = 0;
        lastError.Null();
        handler.Null();
        next = nullptr;
        debugHook = nullptr;
        errorHook = nullptr;
        current = nullptr;
        prev = nullptr;
        owner = ss;
        SharedState* state = shared;
        next = state->head;
        if (state->head)
            state->head->prev = this;
        state->head = this;
        suspended = 0;
        result.Null();
    }
};
static_assert(sizeof(VM) == 0x160, "VM layout");
}

// @decomp va=0x14109a200 symbol=InitVM_14109A200 status=cleaned name=InitVM subsys=squirrel_vm
extern "C" DECOMP_NOINLINE VM* InitVM_14109A200(VM* vm, SharedState* shared, int context)
{
    return new (vm) VM(shared, context);
}
} // namespace src_u13

// --- Merged from ps1_new_slot_large.cpp ---
namespace src_u14 {
// Source Engine vscript: SQVM::NewSlot implementation.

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
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) : Object{tag, 0, value}
    {
        ++value->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};
struct VM;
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

struct VM
{
    byte state[0x60];
    void* shared;
};
struct Class : RefCounted
{
    byte state[0xb8];
    bool locked;
};
extern "C" bool AddMember_141068110(Class*, void*, const Object&, const Object&, bool);
extern "C" void ToString_14109AED0(VM*, const Object&, ObjectPtr&);
extern "C" void Insert_140B37490(RefCounted*, const Object&, const Object&);
}

// @decomp va=0x1410a21c0 symbol=NewSlot_1410A21C0 status=cleaned name=SQVM::NewSlot subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool NewSlot_1410A21C0(VM* vm, Object& self, const Object& key, const Object& value, bool isStatic)
{
    if (key.type == 0x01000001)
    {
        Raise_1410833A0(vm, "null cannot be used as index");
        return false;
    }
    switch (static_cast<int>(self.type))
    {
    case 0x0a000020:
        Insert_140B37490(self.ref, key, value);
        break;
    case 0x08004000:
        if (!AddMember_141068110(static_cast<Class*>(self.ref), vm->shared, key, value, isStatic))
        {
            if (static_cast<Class*>(self.ref)->locked)
            {
                Raise_1410833A0(vm, "trying to modify a class that has already been instantiated");
                return false;
            }
            ObjectPtr name;
            ToString_14109AED0(vm, key, name);
            Raise_1410833A0(vm, "the property '%s' already exists", reinterpret_cast<const char*>(name.ref) + 0x40);
            return false;
        }
        break;
    case 0x0a008000:
    case 0x0a400000:
        Raise_1410833A0(vm, "class instances do not support the new slot operator");
        return false;
    case 0x08200000:
        Raise_1410833A0(vm, "Cannot create new slots on structs at runtime; use '=', or use a table if you need to dynamically add properties");
        return false;
    case 0x08000040:
        Raise_1410833A0(vm, "cannot create new slots in arrays; use = instead of <-", TypeName_140B2BD50(self.type));
        return false;
    default:
        Raise_1410833A0(vm, "cannot create new slots in type %s", TypeName_140B2BD50(self.type));
        return false;
    }
    return true;
}
} // namespace src_u14

// --- Merged from ps1_post_inc_large.cpp ---
namespace src_u15 {
// Source Engine vscript: PostInc implementation.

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

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM;
extern "C" bool Get_1410A1780(VM*, Object&, Object&, ObjectPtr&, bool, bool);
extern "C" void IndexError_1410834B0(VM*, Object&, Object&);
extern "C" const char* TypeName_140B2BD50(u32);
extern "C" void Raise_1410833A0(VM*, const char*, ...);
extern "C" void Set_1410A1C90(VM*, Object&, Object&, const Object&, bool);
}

// @decomp va=0x14109c500 symbol=PostInc_14109C500 status=cleaned name=PostInc subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool PostInc_14109C500(VM* vm, ObjectPtr& original, Object& self, Object& key, int step)
{
    ObjectPtr value;
    if (!Get_1410A1780(vm, self, key, original, false, true))
    {
        IndexError_1410834B0(vm, self, key);
        return false;
    }
    if (original.type == 0x05000002)
    {
        value.flags = 0;
        value.type = 0x05000002;
        value.integer = original.integer + step;
    }
    else if (original.type == 0x05000004)
    {
        value.flags = 0;
        value.type = 0x05000004;
        value.number = original.number + step;
    }
    else
    {
        Raise_1410833A0(vm, "Cannot increment or decrement %s", TypeName_140B2BD50(original.type));
        return false;
    }
    Set_1410A1C90(vm, self, key, value, true);
    return true;
}
} // namespace src_u15

// --- Merged from ps1_preprocessor_large.cpp ---
namespace src_u16 {
// Source Engine vscript: SQLexer::ReadPreprocessorKeyword implementation.

namespace
{
struct Lexer
{
    byte reserved[0x1c];
    int column;
    byte buffer[0x18];
    int (*read)(void*);
    byte source[0x10];
    void* user;
    byte state[8];
    byte current;
};

extern "C" void Next_14108B3F0(Lexer*);
extern "C" void Error_14108B3C0(Lexer*, const char*, ...);

static FORCEINLINE byte ReadFirst(Lexer* lexer)
{
    int c = lexer->read(lexer->user);
    if (c > 255)
        Error_14108B3C0(lexer, "Invalid character");
    byte current = lexer->current = c ? byte(c) : 0;
    _ReadWriteBarrier();
    ++lexer->column;
    return current;
}

static FORCEINLINE void Advance(Lexer* lexer)
{
    Next_14108B3F0(lexer);
    ++lexer->column;
}

static FORCEINLINE bool Consume(Lexer* lexer, char c)
{
    if (lexer->current != c)
        return false;
    Advance(lexer);
    return true;
}
}

// @decomp va=0x14108d780 symbol=ReadKeyword_14108D780 status=cleaned name=SQLexer::ReadPreprocessorKeyword subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int ReadKeyword_14108D780(Lexer* lexer)
{
    if (lexer->current == 'i')
    {
        if (ReadFirst(lexer) != 'f')
            goto invalid;
        Advance(lexer);
        return 0x160;
    }
    if (lexer->current == 'e')
    {
        Advance(lexer);
        if (lexer->current == 'l')
        {
            Advance(lexer);
            if (!Consume(lexer, 's') || !Consume(lexer, 'e'))
                goto invalid;
            if (lexer->current != 'i')
                return 0x162;
            Advance(lexer);
            if (!Consume(lexer, 'f'))
                goto invalid;
            return 0x161;
        }
        if (!Consume(lexer, 'n') || !Consume(lexer, 'd') || !Consume(lexer, 'i') || !Consume(lexer, 'f'))
            goto invalid;
        return 0x163;
    }
    if (lexer->current == 'd')
    {
        Advance(lexer);
        if (!Consume(lexer, 'o') || !Consume(lexer, 'c') || !Consume(lexer, 'u') || !Consume(lexer, 'm') ||
            !Consume(lexer, 'e') || !Consume(lexer, 'n') || !Consume(lexer, 't'))
            goto invalid;
        return 0x164;
    }
    return '#';

invalid:
    Error_14108B3C0(lexer, "unknown preprocessor keyword");
    return 0;
}
} // namespace src_u16

// --- Merged from ps1_report_error_large.cpp ---
namespace src_u17 {
// Source Engine vscript: ReportError implementation.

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
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM;
struct Handler
{
    void* owner;
    void* user;
    void (*callback)(void*, VM*, const char*);
};
struct VM
{
    byte reserved[0x70];
    Handler* handler;
    u32 top;
    byte stackInfo[12];
    ObjectPtr* stack;
};
extern "C" void TypeOf_14109AED0(VM*, Object&, ObjectPtr&);
extern "C" void Raise_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* StringData(const Object& object)
{
    return reinterpret_cast<const char*>(object.ref) + 0x40;
}

static FORCEINLINE void GetString(VM* vm, const char*& message)
{
    Object& value = vm->stack[vm->top - 1];
    if (value.type != 0x08000010)
    {
        ObjectPtr type;
        TypeOf_14109AED0(vm, value, type);
        Raise_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", StringData(type));
        return;
    }
    message = StringData(value);
}
}

// @decomp va=0x1410a0cd0 symbol=ReportError_1410A0CD0 status=cleaned name=ReportError subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ReportError_1410A0CD0(VM* vm, const Object& error)
{
    const char* message = nullptr;
    const unsigned pos = vm->top++;
    vm->stack[pos] = error;
    GetString(vm, message);
    --vm->top;
    vm->stack[vm->top].Null();
    vm->handler->callback(vm->handler->user, vm, message);
}
} // namespace src_u17

// --- Merged from ps1_resize_frames_large.cpp ---
namespace src_u18 {
// Source Engine vscript: ResizeFrames implementation.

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
    RefCounted* ref;


};
struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const Object& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Frame
{
    void* function;
    void* instruction;
    ObjectPtr closure;
    ObjectPtr generator;
    int base;
    int top;
    int target;
    int calls;
    int traps;
    int flags;
};
struct Stack
{
    int context;
    Frame* data;
    u32 size;
    u32 capacity;
};
extern "C" Frame* Resize_14108D990(Frame*, u32, u32, int);
}

// @decomp va=0x1410a2820 symbol=ResizeFrames_1410A2820 status=cleaned name=ResizeFrames subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ResizeFrames_1410A2820(Stack* stack, u32 size, const Frame& value)
{
    if (size > stack->capacity)
    {
        u32 capacity = size ? size : 4;
        stack->data = Resize_14108D990(stack->data, stack->capacity * sizeof(Frame),
                                        capacity * sizeof(Frame), stack->context);
        stack->capacity = capacity;
    }
    if (size > stack->size)
    {
        while (stack->size < size)
        {
            new (&stack->data[stack->size]) Frame(value);
            ++stack->size;
        }
    }
    else
    {
        for (u32 i = size; i < stack->size; ++i)
            stack->data[i].~Frame();
        stack->size = size;
    }
}
} // namespace src_u18

// --- Merged from ps1_restore_table_large.cpp ---
namespace src_u19 {
// Source Engine vscript: RestoreTable implementation.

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
    RefCounted* ref;

};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Table;
struct State
{
    byte pad[0x4288];
    Table* first;
};
struct Table
{
    void* methods;
    u32 refs;
    byte info[28];
    Table* next;
    Table* prev;
    State* owner;
    byte state[16];
    int capacity;
    int count;
    int reserved;
    int firstFree;
    int lastFree;
};
extern "C" State* g_State_1660AB2E8;
extern "C" void* g_TableMethods_14241D348;
extern "C" void RestoreBase_141094230(Table*, const Table*, const Object**, int);
extern "C" void Init_140B36DB0(Table*, int);
extern "C" void RestoreObject_141097690(Object*, const Object*, const Object**, int);
extern "C" void Insert_140B37490(Table*, const Object*, const Object*);
}

// @decomp va=0x1410943c0 symbol=RestoreTable_1410943C0 status=cleaned name=RestoreTable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreTable_1410943C0(Table* table, const Table* source,
                                                         const Object** cursor, int context)
{
    RestoreBase_141094230(table, source, cursor, context);
    table->methods = g_TableMethods_14241D348;
    table->next = nullptr;
    table->prev = nullptr;
    table->owner = g_State_1660AB2E8;
    State* state = g_State_1660AB2E8;
    table->next = state->first;
    if (state->first)
        state->first->prev = table;
    state->first = table;
    int count = source->count;
    table->count = 0;
    table->firstFree = table->lastFree = -1;
    Init_140B36DB0(table, source->capacity);
    for (int i = 0; i < count; ++i)
    {
        ObjectPtr key, value;
        const Object* entry = *cursor;
        *cursor += 2;
        memcpy(&key, entry, sizeof(Object));
        memcpy(&value, entry + 1, sizeof(Object));
        RestoreObject_141097690(&key, entry, cursor, context);
        RestoreObject_141097690(&value, entry + 1, cursor, context);
        Insert_140B37490(table, &key, &value);
    }
    --table->refs;
}
} // namespace src_u19

// --- Merged from ps1_script_print_large.cpp ---
namespace src_u20 {
// Source Engine vscript: Script_PrintFunc implementation.

namespace
{
struct State
{
    byte reserved[0x4430];
    int context;
};
struct VM
{
    byte info[0x60];
    State* shared;
};
struct Output
{
    char text[4096];
    bool active;
    bool reserved;
};
extern "C" Output g_Output_14D4F08F0[];
}

// @decomp va=0x141057fd0 symbol=Script_PrintFunc_141057FD0 status=cleaned name=Script_PrintFunc subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Script_PrintFunc_141057FD0(VM* vm, const char* format, ...)
{
    char text[2048];
    va_list args;
    va_start(args, format);
    int length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;

    int context = vm->shared->context;
    if (g_Output_14D4F08F0[context].active)
    {
        char* output = g_Output_14D4F08F0[context].text;
        if (strlen(output) + strlen(text) <= 4095)
            strcat(output, text);
    }
}
} // namespace src_u20

// --- Merged from ps1_session_create_large.cpp ---
namespace src_u21 {
// Source Engine vscript: CreateSession implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void* Allocate(size_t size)
{
    Memory();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}


struct List
{
    void* head;
    size_t count;
};
struct String
{
    char text[16];
    size_t size, capacity;
    FORCEINLINE String() : size(0), capacity(15) { text[0] = 0; }
};
struct Object
{
    u32 type;
    u32 flags;
    void* ref;
};
struct Session
{
    byte buffers[0xa10];
    void* vm;
    Object root;
    int status;
    s64 connection;
    List commands, events, files, sources;
    byte flags[5];
    byte reserved[19];
    void* first;
    void* last;
    void* end;
    Object handler;
    byte extra[8];
    String name, file;
    List pending;
    byte input[0x400];
    int inputSize;
    byte output[0x400];
    int outputSize;
};
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short, void*);
extern "C" void* MakeNode_140B2A430();
extern "C" void* MakeNode_140B2A380();
extern "C" void* MakeNode_140B2A2E0();
extern "C" void* MakeNode_140B2A2A0();
extern "C" bool Init_140B24A10(Session*, void*, int);
extern "C" void Destroy_140B24710(Session*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE Session* Create(void* vm)
{
    auto session = static_cast<Session*>(Allocate(sizeof(Session)));
    if (session)
    {
        session->commands.head = nullptr;
        session->commands.count = 0;
        session->commands.head = MakeNode_140B2A430();
        session->events.head = nullptr;
        session->events.count = 0;
        session->events.head = MakeNode_140B2A430();
        session->files.head = nullptr;
        session->files.count = 0;
        session->files.head = MakeNode_140B2A380();
        session->sources.head = nullptr;
        session->sources.count = 0;
        session->sources.head = MakeNode_140B2A2E0();
        session->first = nullptr;
        session->last = nullptr;
        session->end = nullptr;
        new (&session->name) String;
        new (&session->file) String;
        session->pending.head = nullptr;
        session->pending.count = 0;
        session->pending.head = MakeNode_140B2A2A0();
        session->flags[0] = session->flags[1] = 0;
        session->flags[3] = session->flags[4] = 0;
        session->flags[2] = 0;
        session->vm = vm;
        session->status = 0;
        session->connection = -1;
        session->inputSize = 0;
        session->outputSize = 0;
        session->root.ref = nullptr;
        session->root.type = 0x1000001;
        session->handler.ref = nullptr;
        session->handler.type = 0x1000001;
    }
    else
        session = nullptr;
    return session;
}
}

// @decomp va=0x14108da00 symbol=CreateSession_14108DA00 status=cleaned name=CreateSession subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Session* CreateSession_14108DA00(void* vm, int, void* address, int flags)
{
    alignas(8) byte socketData[408];
    if (WSAStartup(0x202, socketData))
        return nullptr;
    Session* session = Create(vm);
    session->flags[3] = 1;
    if (Init_140B24A10(session, address, flags))
        return session;
    Destroy_140B24710(session);
    Delete_14117FCF0(session, sizeof(Session));
    return nullptr;
}
} // namespace src_u21

// --- Merged from ps1_setup_stack_large.cpp ---
namespace src_u22 {
// Source Engine vscript: SetupStack implementation.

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
    RefCounted* ref;

    FORCEINLINE Object() : type(0x01000001), flags(0), ref(nullptr) {}
    FORCEINLINE Object(u32 tag, u32 info, RefCounted* value) : type(tag), flags(info), ref(value) {}

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct SharedState;
extern "C" RefCounted* CreateTable_140B1D370(SharedState*, int, int);

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{} {}

    FORCEINLINE ObjectPtr(SharedState* shared, int context) : Object{0x0a000020, 0, nullptr}
    {
        ref = CreateTable_140B1D370(shared, 0, context);
        ++ref->refs;
    }

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) : Object{tag, 0, value}
    {
        ++value->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct CallInfo
{
    void* ip;
    void* literals;
    Object closure;
    Object generator;
    u64 stack;
    u64 base;
    unsigned state;
    unsigned flags;
};
struct SharedState
{
    byte reserved[0x4430];
    int context;
};
struct VM
{
    byte reserved[0x48];
    CallInfo* calls;
    int depth;
    unsigned base;
    Object* frame;
    SharedState* shared;
    void* debugHook;
    void* errorHook;
    unsigned top;
    int extra;
    u64 context;
    Object* stack;
    byte state[0x30];
    int callCapacity;
    int pad;
    u64 callContext;
    CallInfo* callData;
    u64 callSize;
    ObjectPtr root;
    ObjectPtr error;
    ObjectPtr handler;
};
extern "C" void ResizeStack_140B241F0(void*, unsigned, const Object&);
extern "C" void ResizeCalls_1410A2820(void*, unsigned, const CallInfo&);
extern "C" void Register_140B1EE40(VM*);
}

// @decomp va=0x14109b6c0 symbol=SetupStack_14109B6C0 status=cleaned name=SetupStack subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SetupStack_14109B6C0(VM* vm, VM* parent, unsigned count)
{
    ResizeStack_140B241F0(&vm->context, count, Object{});
    vm->frame = vm->stack + vm->base;
    vm->callCapacity = 16;
    CallInfo info = CallInfo();
    info.flags = 0;
    ResizeCalls_1410A2820(&vm->callContext, vm->callCapacity, info);
    vm->calls = vm->callData;
    vm->frame = vm->stack;
    vm->top = vm->base = vm->depth = 0;
    if (!parent)
    {
        vm->root = static_cast<const Object&>(ObjectPtr(vm->shared, vm->shared->context));
        Register_140B1EE40(vm);
    }
    else
    {
        vm->root = static_cast<const Object&>(parent->root);
        vm->handler = static_cast<const Object&>(parent->handler);
        vm->debugHook = parent->debugHook;
        vm->errorHook = parent->errorHook;
    }
    return true;
}
} // namespace src_u22

// --- Merged from ps1_stack_infos_large.cpp ---
namespace src_u23 {
// Source Engine vscript: sq_stackinfos implementation.

namespace
{
struct Object
{
    u32 type;
    u32 flags;
    void* ptr;

    FORCEINLINE const char* String() const
    {
        return static_cast<const char*>(ptr) + 0x40;
    }
};
struct Line
{
    int line, op;
};
struct Instruction
{
    byte data[16];
};
struct Proto
{
    byte state[0x48];
    Object source;
    Object name;
    byte info[0x30];
    int lineCount;
    Line* lines;
    byte data[0x78];
    Instruction instructions[1];
};
struct Native
{
    byte data[0x80];
    Object name;
};
struct Frame
{
    Instruction* ip;
    void* reserved;
    Object closure;
    Object function;
    byte state[24];
};
struct VM
{
    byte reserved[0x48];
    Frame* frames;
};
struct StackInfos
{
    const char* name;
    const char* source;
    int line;
};
}

// @decomp va=0x1410832c0 symbol=StackInfos_1410832C0 status=cleaned name=sq_stackinfos subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int StackInfos_1410832C0(VM* vm, int level, StackInfos* info, int depth)
{
    memset(info, 0, sizeof(*info));
    Frame& frame = vm->frames[depth - level - 1];
    if (frame.function.type == 0x08002000)
    {
        auto proto = static_cast<Proto*>(frame.function.ptr);
        if (proto->name.type == 0x08000010)
            info->name = proto->name.String();
        if (proto->source.type == 0x08000010)
            info->source = proto->source.String();
        int offset = int(frame.ip - proto->instructions);
        int line = proto->lines[0].line;
        for (int i = 1; i < proto->lineCount; ++i)
        {
            if (proto->lines[i].op > offset)
                break;
            line = proto->lines[i].line;
        }
        info->line = line;
    }
    else
    {
        info->source = "NATIVE";
        info->name = "unknown";
        auto closure = static_cast<Native*>(frame.closure.ptr);
        if (closure->name.type == 0x08000010)
            info->name = closure->name.String();
        info->line = -1;
    }
    return 0;
}
} // namespace src_u23
