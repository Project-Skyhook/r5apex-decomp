// Source Engine vscript (codecs/miles): Miles_WaitEndFrame implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct State
{
    char pad[0x4430];
    int context;
};

struct Thread
{
    char pad[0x60];
    State* state;
    char gap[0xc8];
    int nativeDepth;
    char reserved[0x18];
    int suspended;
    Value suspension;
};

struct Job
{
    Thread* thread;
    char pad[0x48];
    Job* prev;
    Job* next;
};

struct Queue
{
    char pad[8];
    Job sentinel;
};

struct Scheduler
{
    Job* current;
    char pad[0x268];
    Queue* waiting;
};

extern "C" Scheduler* g_Schedulers_14131FFD0[];
extern "C" int RaiseError_141048F20(Thread*, const char*);
}

// @decomp va=0x14104cd40 symbol=Miles_WaitEndFrame_14104CD40 status=cleaned name=Miles_WaitEndFrame subsys=audio_and_miles
extern "C" __declspec(noinline) int Miles_WaitEndFrame_14104CD40(Thread* vm)
{
    Scheduler* scheduler = g_Schedulers_14131FFD0[vm->state->context];
    Job* current = scheduler->current;
    if (!current || current->thread != vm)
        return RaiseError_141048F20(vm, "Called WaitEndFrame() from script that was not started with SpinOff()");

    Queue* queue = scheduler->waiting;
    current->next = &queue->sentinel;
    current->prev = queue->sentinel.prev;
    queue->sentinel.prev = current;
    current->prev->next = current;

    Job* job = scheduler->current;
    int result;
    if (vm->nativeDepth > 2)
        result = RaiseError_141048F20(vm, "Cannot suspend thread from within code function calls");
    else
    {
        result = 0;
        if (!job->thread->suspended)
        {
            job->thread->suspended = 1;
            Value& slot = job->thread->suspension;
            u32 ref;
            _addcarry_u32(0, slot.type & 0x08000000, 0, &ref);
            slot.tag = 0x05000002;
            if (ref)
            {
                RefCounted* old = slot.object;
                slot.object = nullptr;
                slot.integer = 1;
                if (--old->refs == 0)
                    old->Release();
            }
            else
            {
                slot.object = nullptr;
                slot.integer = 1;
            }
        }
    }
    return result;
}
