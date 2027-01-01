// @decomp-ltcg
#include "tier1/material_list.h"
#include "tier0/pointer_bits.h"

using namespace MaterialList;

namespace
{
struct Targets
{
    byte pad[0x20];
    List targets;
};
struct Target
{
    struct Methods
    {
        void* pad[0x6e0 / 8];
        bool (*Eligible)(Target*);
    }* methods;
};

extern "C" u16 TreeNewNode_1406B63C0(List*);
static DECOMP_NOINLINE void UnlinkMaterial_1402ACA30(List* list, u16 index)
{
    Unlink(list, index);
}
}

// @decomp va=0x1405ad6a0 symbol=RegisterAimAssistTarget_1405AD6A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterAimAssistTarget_1405AD6A0(Targets* self, Target* target)
{
    if (!target->methods->Eligible(target))
        return;
    List* list = &self->targets;
    const u16 index = TreeNewNode_1406B63C0(list);
    const u16 invalid = 0xffff;
    if (index == invalid)
        return;

    UnlinkMaterial_1402ACA30(list, index);
    Node* nodes = PointerOps::ThroughSimd(list->nodes);
    nodes[index].next = invalid;
    const u16 tail = list->tail;
    nodes[index].prev = tail;
    list->tail = index;
    if (tail == invalid)
        list->head = index;
    else
        list->nodes[tail].next = index;
    Node* entries = list->nodes;
    ++list->count;
    entries[index].item = target;
}
