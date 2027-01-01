// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct SQObject { u32 type, flags; u64 value; };
struct SharedState
{
    u8 reserved[0x4428];
    void* handler;
    u8 pad[8];
    s32 error;
};
struct SQVM
{
    u8 reserved[0x58];
    SQObject* stackBase;
    SharedState* state;
};
struct EntitySlot
{
    void* entity;
    u32 serial;
    u8 reserved[0x14];
};
struct Entry { u32 handle; u8 reserved[16]; };
struct List
{
    Entry* items;
    u8 reserved[16];
    s32 count;
};
struct Manager { u8 reserved[0x2f0]; List list; };

extern "C" EntitySlot g_EntityList_141F33F58[];
extern "C" void* g_EntityType_141F30CF0;
extern "C" Manager* g_ListManager_1693C2A48;
extern "C" void* GetInstance_141056980(SQVM*, const SQObject*, void*);
extern "C" void RemoveIndex_1409B0DB0(List*, s32);
extern "C" void SQ_HandleError_141055B50(void*, SQVM*);

static FORCEINLINE void* LookupEntity(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        u64 index = static_cast<u16>(handle);
        if (g_EntityList_141F33F58[index].serial == (handle >> 16))
            return g_EntityList_141F33F58[index].entity;
    }
    return nullptr;
}
}

// @decomp va=0x1409c3c70 size=286 status=cleaned symbol=SQ_RemoveEntityFromList name=SQ_RemoveEntityFromList subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_RemoveEntityFromList(SQVM* vm)
{
    SQObject arg = vm->stackBase[1];
    void* target = GetInstance_141056980(vm, &arg, &g_EntityType_141F30CF0);
    if (target)
    {
        union { Manager* manager; u64 addressBits; };
        manager = g_ListManager_1693C2A48;
        if (manager)
        {
            for (s32 i = 0; i < manager->list.count; ++i)
            {
                Entry* entries = manager->list.items;
                if (LookupEntity(entries[i].handle) == target)
                {
                    RemoveIndex_1409B0DB0(&manager->list, i);
                    --i;
                }
            }
        }
    }
    SharedState* state = vm->state;
    if (!state->error)
        return 0;
    SQ_HandleError_141055B50(state->handler, vm);
    return -1;
}
