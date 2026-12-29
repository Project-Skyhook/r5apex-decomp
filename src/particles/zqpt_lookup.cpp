// Looks up a named Squirrel script object by scope, falling back to the VM root table.
#include <intrin.h>
#include "tier0/platform.h"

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

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
struct Script
{
    byte pad[0xa10];
    VM* vm;
};
struct RefEntry
{
    Object object;
    int count;
};
extern "C" int Find_141063F90(VM*, const char*, Object*, const char*);
extern "C" void SQ_PushString(VM*, const char*, int);
extern "C" int Get_141064850(VM*, int);
extern "C" RefEntry* FindRef_140B34650(void*, Object*, void**, RefEntry**, bool);
}

// @decomp va=0x140b24f50 symbol=LookupScriptObject_140B24F50 status=cleaned name=LookupScriptObject subsys=particles
extern "C" DECOMP_NOINLINE bool LookupScriptObject_140B24F50(Script* self, const char* name, Object* out, const char* scope)
{
    if (Find_141063F90(self->vm, name, out, scope) < 0)
    {
        name = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(name))));
        self->vm->Push(self->vm->root);
        SQ_PushString(self->vm, name, -1);
        if (Get_141064850(self->vm, -2) < 0)
        {
            self->vm->Pop();
            return false;
        }
        *out = self->vm->stack[self->vm->top - 1];
        if (out->type & 0x08000000)
        {
            void* slot;
            RefEntry* previous;
            ++FindRef_140B34650(reinterpret_cast<byte*>(self->vm->shared) + 0x4050, out,
                                &slot, &previous, true)->count;
        }
        VM* vm = self->vm;
        for (size_t remaining = 2; remaining > 0; --remaining)
            vm->Pop();
    }
    return true;
}
