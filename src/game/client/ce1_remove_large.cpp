// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveThinkable.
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

extern "C" void RemoveEntry_1405D6B40(Manager*, u16);
extern "C" u16 AllocateNode_1406B6780(List*);
struct Globals
{
    byte reserved[16];
    int curtime;
};
extern "C" Globals* g_Globals_14171F448;

static FORCEINLINE Target* GetThinkable(unsigned handle)
{
    Entity* entity = g_Registry_1421B3FA8.methods->Find(&g_Registry_1421B3FA8, &handle);
    return entity ? entity->methods->GetTarget(entity) : nullptr;
}

// @decomp va=0x1405d6c30 symbol=RemoveThinkable_1405D6C30 status=cleaned name=RemoveThinkable subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveThinkable_1405D6C30(Manager* mgr, unsigned* handle)
{
    Target* target = GetThinkable(*handle);
    if (target)
    {
        u16 index = target->methods->GetIndex(target);
        if (index != 0xffff)
            RemoveEntry_1405D6B40(mgr, index);
    }
}
