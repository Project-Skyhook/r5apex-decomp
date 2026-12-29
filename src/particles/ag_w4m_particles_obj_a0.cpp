// Particle script object allocation helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4mPartObjA0
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct SQObjA0;
struct SQStateA0
{
    byte pad00[0x4010];
    void* obj4010;
    byte pad4018[0x270];
    SQObjA0* head;
    byte pad4290[0x1a0];
    int context;
};
struct SQObjA0
{
    void* methods;
    u32 refs;
    u32 pad0c;
    void* weakRef;
    int context;
    u32 pad1c;
    u64 pad20;
    SQObjA0* next;
    SQObjA0* previous;
    SQStateA0* state;
    byte flag40;
    byte pad41[7];
    int ctx48;
    u32 pad4c;
    u64 p50;
    u64 p58;
    int ctx60;
    u32 pad64;
    u64 p68;
    u64 p70;
    void* arg78;
    u64 tag80;
    u64 val88;
    void* ref90;
    u64 z98;
};
static_assert(sizeof(SQObjA0) == 0xa0, "SQObjA0 size");

extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* ObjA0Methods_1414D6160[];
} // namespace AgW4mPartObjA0

using namespace AgW4mPartObjA0;

// @decomp va=0x140b2eb20 symbol=SQ_NewObjA0_140B2EB20 status=cleaned name=sub_140b2eb20 subsys=particles
extern "C" DECOMP_NOINLINE SQObjA0* SQ_NewObjA0_140B2EB20(SQStateA0* state, void* arg)
{
    Bytes_14D4F3900[state->context] += sizeof(SQObjA0);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    SQObjA0* obj = static_cast<SQObjA0*>(g_Allocator_14D40B538->Alloc(sizeof(SQObjA0)));
    int context = state->context;
    Total_14D4F38F8 += sizeof(SQObjA0);
    obj->refs = 0;
    obj->weakRef = nullptr;
    obj->context = context;
    obj->methods = ObjA0Methods_1414D6160;
    obj->ctx48 = context;
    obj->p50 = 0;
    obj->p58 = 0;
    obj->ctx60 = context;
    obj->p68 = 0;
    obj->p70 = 0;
    obj->tag80 = 0x1000001;
    obj->val88 = 0;
    static_cast<volatile SQObjA0*>(obj)->next = nullptr;
    obj->arg78 = arg;
    obj->previous = nullptr;
    obj->state = state;
    obj->next = state->head;
    if (state->head)
        state->head->previous = obj;
    state->head = obj;
    _ReadWriteBarrier();
    obj->ref90 = state->obj4010;
    obj->flag40 = 1;
    obj->z98 = 0;
    return obj;
}
