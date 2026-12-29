// Prop animation synchronization removal helper
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct CycleSync
{
    unsigned handle;
    char name[64];
    int sequence;
    float start, end;
};
struct Entity
{
    struct Methods
    {
        void* slots[34];
        Entity* (*GetAnimating)(Entity*);
    }* methods;
    unsigned handle;
    byte pad[0x8e6 - 12];
    u16 index;
    byte pad1[0xf2c - 0x8e8];
    int sequence;
    byte pad2[0x1148 - 0xf30];
    int eventCount;
    byte pad3[0x12a8 - 0x114c];
    CycleSync* sync[8];
    int syncCount;
};
struct List
{
    byte pad[0x1c003c];
    long removed;
    Entity* entries[1];
};
extern "C" byte g_EntityUpdateLists_167F60940[];
extern "C" void Free_14117FCF0(void*, size_t);
}

// @decomp va=0x1407ce100 symbol=RemovePropAnimSync_1407CE100 status=cleaned name=RemovePropAnimSync subsys=animation
extern "C" DECOMP_NOINLINE void RemovePropAnimSync_1407CE100(Entity* self, int index)
{
    Free_14117FCF0(self->sync[index], sizeof(CycleSync));
    self->sync[index] = self->sync[--self->syncCount];
    self->sync[self->syncCount] = nullptr;
    if (self->syncCount <= 0 && self->eventCount <= 0 && self->index != 0xffff)
    {
        auto& lists = *reinterpret_cast<List*>(g_EntityUpdateLists_167F60940);
        lists.entries[self->index] = nullptr;
        _InterlockedIncrement(&lists.removed);
        self->index = 0xffff;
    }
}
