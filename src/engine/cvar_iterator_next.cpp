#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ConCommandBase
{
    u8 pad00[0x18];
    ConCommandBase* next;
};

struct CVarHash
{
    ConCommandBase** buckets;
    u8 pad08[0x10];
    s32 count;
};

struct IterState
{
    s32 bucket;
    ConCommandBase* cmd;
};

struct CCVarIterator
{
    void* vtable;
    u64 pad08;
    CVarHash* pHash;
    IterState current;
};
}

// @decomp va=0x140597b30 symbol=CCVarIteratorInternal_Next status=cleaned name=CCvar::CCVarIteratorInternal::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CCVarIteratorInternal_Next(CCVarIterator* self)
{
    CVarHash* pHash = self->pHash;
    ConCommandBase* next = self->current.cmd->next;
    s32 bucketInput = self->current.bucket;
    unsigned bucketBits;
    _addcarry_u32(0, static_cast<unsigned>(bucketInput), 0, &bucketBits);
    s32 bucket = static_cast<s32>(bucketBits);
    IterState state;

    if (next)
    {
        state.bucket = bucket;
        state.cmd = next;
    }
    else
    {
        ++bucket;
        s32 count = pHash->count;
        for (; bucket < count; ++bucket)
        {
            ConCommandBase* head = pHash->buckets[bucket];
            if (head)
            {
                state.bucket = bucket;
                state.cmd = head;
                goto done;
            }
        }
        state.bucket = -1;
        state.cmd = nullptr;
    }
done:
    self->current = state;
}
