// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: PerformThinkFunction.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    unsigned handle;
    float nextTime;
    int lastTime;
    int iteration;
    u16 prev;
    u16 next;
};
struct List
{
    Node* nodes;
    byte storage[16];
    u16 head, tail;
    u16 freeHead, count;
};
struct Request
{
    int key;
    u16 index;
    float time;
};
struct Manager
{
    void* vtable;
    List list;
    byte reserved[16];
    Request* pending;
    byte padding[28];
    bool iterating;
};
struct Target
{
    struct Methods
    {
        void* slots[2];
        void (*ClientThink)(Target*);
        u16 (*GetIndex)(Target*);
        void (*SetIndex)(Target*, u16);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[7];
        Target* (*GetTarget)(Entity*);
    }* methods;
};
struct Registry
{
    struct Methods
    {
        void* slots[3];
        Entity* (*Find)(Registry*, const unsigned*);
    }* methods;
};
extern "C" Registry g_Registry_1421B3FA8;
extern "C" int Append_1406987A0(Request**);
extern "C" void Unlink_1406B66E0(List*, u16);
}

extern "C" void RemoveThinkable_1405D6C30(Manager*, unsigned*);
extern "C" u16 AllocateNode_1406B6780(List*);
struct Globals
{
    byte reserved[16];
    int curtime;
};
extern "C" Globals* g_Globals_14171F448;

static FORCEINLINE Target* GetThinkable(unsigned& handle)
{
    Entity* entity = g_Registry_1421B3FA8.methods->Find(&g_Registry_1421B3FA8, &handle);
    return entity ? entity->methods->GetTarget(entity) : nullptr;
}

// @decomp va=0x1405d6ca0 symbol=PerformThinkFunction_1405D6CA0 status=cleaned name=PerformThinkFunction subsys=client_entities
extern "C" DECOMP_NOINLINE void PerformThinkFunction_1405D6CA0(Manager* mgr, Node* entry)
{
    unsigned handle = entry->handle;
    Target* target = GetThinkable(handle);
    if (!target)
    {
        handle = entry->handle;
        RemoveThinkable_1405D6C30(mgr, &handle);
        return;
    }
    if (entry->nextTime == -1293.0f)
        target->methods->ClientThink(target);
    else if (entry->nextTime == 3.402823466e+38F)
    {
        handle = entry->handle;
        RemoveThinkable_1405D6C30(mgr, &handle);
    }
    else
    {
        entry->nextTime = 3.402823466e+38F;
        target->methods->ClientThink(target);
    }
    entry->lastTime = g_Globals_14171F448->curtime;
}
