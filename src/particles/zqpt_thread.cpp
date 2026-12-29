// Squirrel thread_getstatus binding returning idle, running, suspended, or error.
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
    FORCEINLINE ObjectPtr(RefCounted* obj, u32 tag)
    {
        type = tag;
        flags = 0;
        ref = obj;
        ++ref->refs;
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

extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
struct SharedState
{
    byte pad[0x4048];
    void* strings;

    FORCEINLINE RefCounted* Intern(const char* name)
    {
        RefCounted* text = Intern_140B34C60(strings, name, -1);
        text->owner = this;
        return text;
    }
};

struct Thread
{
    byte pad[0x50];
    int calls;
    byte pad54[0x134 - 0x54];
    int suspended;
    int reserved;
    int error;
};
struct VM
{
    byte pad[0x58];
    Object* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    FORCEINLINE void Push(const char* text)
    {
        ObjectPtr value(shared->Intern(text), 0x08000010);
        u32 i = top++;
        stack[i] = value;
    }
};
extern "C" int Throw_1410651E0(VM*, const char*);
}

// @decomp va=0x140b23c90 symbol=ThreadStatus_140B23C90 status=cleaned name=thread_getstatus subsys=particles
extern "C" DECOMP_NOINLINE int ThreadStatus_140B23C90(VM* vm)
{
    Thread* thread = reinterpret_cast<Thread*>(vm->base->ref);
    int state = thread->suspended ? 2 : thread->calls ? 1 : thread->error ? 3 : 0;
    switch (state)
    {
    case 0: vm->Push("idle"); break;
    case 1: vm->Push("running"); break;
    case 2: vm->Push("suspended"); break;
    case 3: vm->Push("error"); break;
    default: return Throw_1410651E0(vm, "internal VM error");
    }
    return 1;
}
