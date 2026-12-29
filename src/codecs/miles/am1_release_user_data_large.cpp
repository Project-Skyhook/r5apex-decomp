// Source Engine codecs/miles: SQUserData::vfunc_1 (Miles_ReleaseUserData) implementation.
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
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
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
static FORCEINLINE void Free(Object* self)
{
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Heap_14D40B538->methods->free(Heap_14D40B538, self);
}
}

// @decomp va=0x141060f90 symbol=Miles_ReleaseUserData_141060F90 status=cleaned name=SQUserData::vfunc_1 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ReleaseUserData_141060F90(UserData* self)
{
    if (self->hook)
        self->hook(self + 1, self->size, self->context);
    unsigned size = self->size;
    self->Destroy(0);
    size += 7 + sizeof(UserData);
    Bytes_14D4F3900[self->state->context] -= size;
    Total_14D4F38F8 -= size;
    Free(self);
}
