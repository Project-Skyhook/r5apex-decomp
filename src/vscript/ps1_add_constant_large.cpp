// Source Engine vscript: AddConstant implementation.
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
