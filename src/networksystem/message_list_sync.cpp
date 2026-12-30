#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"
#include <intrin.h>

namespace
{
struct MsgListEntry
{
    char name[0x104]; // +0x000
    char val[0x104];  // +0x104
};
struct MsgListVec
{
    MsgListEntry* items; // +0x00
    u8 pad08[0x10];
    s32 count;           // +0x18
};
struct MsgListOwner
{
    u8 pad00[0x360];
    void* pTable; // +0x360
    u8 bDirty;    // +0x368
};

extern "C" void __fastcall SetString_140474FD0(void* entry, const char* val); // 0x140474fd0
}

// @decomp va=0x140306620 symbol=MsgList_SyncTable status=cleaned name=MsgList_SyncTable subsys=network
extern "C" DECOMP_NOINLINE void MsgList_SyncTable(MsgListOwner* self, MsgListVec* vec)
{
    auto* list = vec;
    auto* owner = self;
    for (s32 i = 0; i < vec->count; ++i)
    {
        MsgListEntry* e = reinterpret_cast<MsgListEntry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&list->items[i]))));
        void* row = ::KeyValueTree::FindKey(owner->pTable, e->name, true);
        if (row)
            SetString_140474FD0(row, e->val);
    }
    self->bDirty = 1;
}
