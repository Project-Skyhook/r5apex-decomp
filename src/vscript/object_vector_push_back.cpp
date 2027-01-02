#include "tier0/platform.h"

namespace
{
struct SQRefObj
{
    void** vtbl;
    u32    refCount;
    void*  weakRef;
};

struct SQObject
{
    u32 type;
    u32 pad04;
    union
    {
        SQRefObj* ref;
        s32       n;
        f32       f;
        u64       raw;
        void*     ptr;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQObjectPtrVec
{
    s32       context;
    u32       pad04;
    SQObject* vals;
    u32       size;
    u32       allocated;
};

}

extern "C" void* __fastcall Resize_14108D990(void* ptr, u32 oldBytes, u32 newBytes, s32 context);
// @decomp va=0x140b2ea90 symbol=SQObjectPtrVec_PushBack_140B2EA90 status=cleaned name=sub_140b2ea90 subsys=particles
extern "C" DECOMP_NOINLINE SQObject* SQObjectPtrVec_PushBack_140B2EA90(SQObjectPtrVec* vec, const SQObject* val)
{
    // The source must remain valid if growth moves the backing store.
    if (vec->allocated <= vec->size)
    {
        u32 newAlloc = (vec->size * 2) ? (vec->size * 2) : 4;
        vec->vals = static_cast<SQObject*>(Resize_14108D990(vec->vals, vec->allocated * 16u, newAlloc * 16u, vec->context));
        vec->allocated = newAlloc;
    }
    SQObject* dst = &vec->vals[vec->size++];

    *dst = *val;
    if (dst->type & 0x08000000u)
        ++dst->ref->refCount;
    return dst;
}
