// Miles audio: decrements script instance refcount, invokes release hook, and frees storage at zero.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct State
{
    byte pad[0x4430];
    int context;
};
struct Heap;
struct Methods
{
    void* unused[5];
    void (*free)(Heap*, void*);
};
struct Heap { Methods* methods; };
static Heap* Heap_14D40B538;
extern "C" Heap* CreateGlobalMemAlloc();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
using ReleaseHook = void (*)(void*, unsigned, int);
struct Object
{
    virtual void Destroy(unsigned flags) = 0;
    unsigned refs;
    void* weakRef;
    int context;
    byte pad[28];
    State* state;
    void* delegate;
};
struct UserData : Object
{
    unsigned size;
    ReleaseHook hook;
    void* typeTag;
};
struct Instance : Object
{
    void* cls;
    void* user;
    ReleaseHook hook;
    unsigned size;
};
}

// @decomp va=0x1410679f0 symbol=Miles_ReleaseInstance_1410679F0 status=cleaned name=SQInstance::Release subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ReleaseInstance_1410679F0(Instance* self)
{
    ++self->refs;
    if (self->hook)
        self->hook(self->user, 0, self->context);
    if (--self->refs == 0)
    {
        unsigned size = self->size;
        self->Destroy(0);
        State* state = self->state;
        u64& bytes = Bytes_14D4F3900[state->context];
        Total_14D4F38F8 -= size;
        bytes -= size;
        if (!Heap_14D40B538)
            Heap_14D40B538 = CreateGlobalMemAlloc();
        Heap_14D40B538->methods->free(Heap_14D40B538, self);
    }
}

