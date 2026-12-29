// Source Engine vscript: InitVM implementation.
#include <new>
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
