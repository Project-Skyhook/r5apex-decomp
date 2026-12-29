// Source Engine vscript: SQVM::Finalize implementation.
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
