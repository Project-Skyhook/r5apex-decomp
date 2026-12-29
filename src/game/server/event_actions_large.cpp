// Server CEventsSaveDataOps action parsing helper.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Action
{
    u8 reserved[0x48];
    Action* next;
};

struct Output
{
    u8 pad[0x20];
    Action* actions;
};

struct FieldInfo
{
    Output* output;
};

struct Block
{
    Block* next;
};

struct Pool
{
    int blockSize;
    int capacity;
    int grow;
    int used;
    int peak;
    u16 alignment;
    u16 blobs;
    u8 reserved[8];
    Block* free;
};

extern "C" Pool g_Pool_1423A43F0;
extern "C" void AddBlob_1404795B0(Pool*);

extern "C" Action* InitAction_140D0CD40(Action*, const char*);

static FORCEINLINE Action* NewAction(const char* text)
{
    Pool& pool = g_Pool_1423A43F0;
    Block* block;
    if (sizeof(Action) > size_t(pool.blockSize))
        goto failed;
    if (!pool.free)
    {
        if (!pool.grow && pool.blobs > 0)
            goto failed;
        AddBlob_1404795B0(&pool);
        if (!pool.free)
            goto failed;
    }
    ++pool.used;
    pool.peak = pool.peak <= pool.used ? pool.used : pool.peak;
    block = pool.free;
    pool.free = block->next;
    return InitAction_140D0CD40(reinterpret_cast<Action*>(block), text);
failed:
    return nullptr;
}
}

// @decomp va=0x140d0da10 symbol=EventsSaveDataOps_Parse_140D0DA10 status=cleaned name=CEventsSaveDataOps::Parse subsys=server_and_world
extern "C" DECOMP_NOINLINE bool EventsSaveDataOps_Parse_140D0DA10(void*, const FieldInfo& info, const char* text)
{
    Output* output = info.output;
    Action* action = NewAction(text);
    action->next = output->actions;
    output->actions = action;
    return true;
}
