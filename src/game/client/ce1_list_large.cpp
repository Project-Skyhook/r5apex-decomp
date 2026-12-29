#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveEntry.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    unsigned handle;
    byte data[14];
    u16 next;
};
struct List
{
    Node* nodes;
    byte storage[20];
    u16 freeHead;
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
        void* slots[4];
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

// @decomp va=0x1405d6b40 symbol=RemoveEntry_1405D6B40 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveEntry_1405D6B40(Manager* mgr, u16 index)
{
    if (index == 0xffff)
        return;
    if (mgr->iterating)
    {
        int i = Append_1406987A0(&mgr->pending);
        mgr->pending[i].key = -1;
        mgr->pending[i].index = index;
        mgr->pending[i].time = -1.0f;
        return;
    }
    List& list = mgr->list;
    unsigned handle = list.nodes[index].handle;
    Entity* entity = g_Registry_1421B3FA8.methods->Find(&g_Registry_1421B3FA8, &handle);
    if (entity)
    {
        Target* target = entity->methods->GetTarget(entity);
        if (target)
            target->methods->SetIndex(target, 0xffff);
    }
    Unlink_1406B66E0(&list, index);
    list.nodes[index].next = list.freeHead;
    list.freeHead = index;
}
