// Preserves the active Squirrel VM error, unwinds call frames, and dispatches error handling.
#include <intrin.h>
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
    byte reserved[8];
    Object closure, generator;
    int traps, previousBase, previousTop, target, root;
    s16 varargs, first;
};
struct Trap
{
    unsigned base;
    int top;
    void* ip;
    int target;
};

struct VM
{
    byte reserved[0x40];
    CallInfo* current;
    CallInfo* calls;
    int depth;
    unsigned base;
    Object* frame;
    byte state[24];
    int top;
    byte stackInfo[12];
    Object* stack;
    byte storage[16];
    Object* vargs;
    unsigned count;
    byte gap[0x40];
    Object lastError;
    byte data[24];
    Trap* traps;
    unsigned trapCount;

    FORCEINLINE void Pop()
    {
        --depth;
        current->closure.Null();
        current->generator.Null();
        current = depth ? &calls[depth - 1] : nullptr;
    }
};

extern "C" void SQVM_PopCallArgs(VM*, const s16*);
extern "C" void SQVM_PopToTop(VM*, int);
extern "C" void CallErrorHandler_1410A0E20(VM*, const Object&);

struct Holder
{
    u32 type;
    RefCounted* ref;
    FORCEINLINE ~Holder()
    {
        if ((type & 0x08000000) && --ref->refs == 0)
            ref->Release();
    }
};

static FORCEINLINE void Assign(Object& dest, const Object& source, const Holder& holder)
{
    if (holder.type & 0x08000000)
        ++holder.ref->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.ref;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
}
}

// @decomp va=0x1410a0830 symbol=HandleError_1410A0830 status=cleaned name=SQVM::HandleError subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HandleError_1410A0830(VM* vm, int* active, int raise)
{
    // Keep the original error alive while the VM unwinds frames.
    __m128 value = _mm_loadu_ps(reinterpret_cast<const float*>(&vm->lastError));
    Object saved;
    _mm_storeu_ps(reinterpret_cast<float*>(&saved), value);
    _WriteBarrier();
    Object error;
    _mm_storeu_ps(reinterpret_cast<float*>(&error), value);
    Holder holder{u32(_mm_cvtsi128_si32(_mm_castps_si128(value))), static_cast<volatile Object&>(error).ref};
    if (holder.type & 0x08000000)
        ++holder.ref->refs;
    u32 tag;
    _addcarry_u32(0, holder.type, 0, &tag);
    holder.type = tag;

    int top = vm->top;
    int popped = 0;
    if (vm->current)
    {
        if (*active)
        {
            do
            {
                _ReadBarrier();
                CallInfo* call = vm->current;
                if (call->traps > 0)
                {
                    Trap& trap = vm->traps[vm->trapCount - 1];
                    call->ip = trap.ip;
                    vm->top = trap.top;
                    vm->base = trap.base;
                    vm->frame = vm->stack + vm->base;
                    Assign(vm->frame[trap.target], saved, holder);
                    --vm->trapCount;
                    CallInfo* ci = vm->current;
                    --*active;
                    --ci->traps;
                    if (top >= vm->top)
                        SQVM_PopToTop(vm, top);
                    return true;
                }
                if (call->closure.type == 0x08000200 && popped)
                    break;
                for (int i = 0; i < call->varargs; ++i)
                {
                    Object& arg = vm->vargs[--vm->count];
                    if ((arg.type & 0x08000000) && --arg.ref->refs == 0)
                        arg.ref->Release();
                }
                --vm->depth;
                vm->current->closure.Null();
                vm->current->generator.Null();
                CallInfo* next = vm->depth ? &vm->calls[vm->depth - 1] : nullptr;
                ++popped;
                vm->current = next;
            } while ((_ReadBarrier(), vm->depth));
        }
        else if (raise)
            CallErrorHandler_1410A0E20(vm, error);

        CallInfo* current = vm->current;
        if (current)
        {
            do
            {
                int root = current->root;
                vm->base -= current->previousBase;
                vm->frame = vm->stack + vm->base;
                vm->top = vm->base + current->previousTop;
                SQVM_PopCallArgs(vm, &current->varargs);
                vm->Pop();
                current = vm->current;
                if (current && current->closure.type == 0x08000200)
                    break;
                if (root)
                    break;
            } while ((_ReadBarrier(), vm->depth));
        }
        if (top >= vm->top)
            SQVM_PopToTop(vm, top);
        value = _mm_loadu_ps(reinterpret_cast<const float*>(&saved));
    }
    Assign(vm->lastError, *reinterpret_cast<const Object*>(&value), holder);
    return false;
}
