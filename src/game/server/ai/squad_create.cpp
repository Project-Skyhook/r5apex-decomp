#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"

namespace
{
struct AISquad
{
    AISquad* next;       // +0x00
    u8 pad08[0x48];
    u64 f50;               // +0x50
    u8 pad58[0x40];
    u64 f98;               // +0x98
    u8 padA0[0x20];
    u64 fC0;               // +0xc0
    u8 padC8[0x50];
    u8 lock[0x30];         // +0x118
    u64 f148;              // +0x148
    u64 f150;              // +0x150
    u64 f158;              // +0x158
    u32 f160;              // +0x160
    u8 pad164[0x0c];
    u64 f170;              // +0x170
    u8 pad178[0x10];
};
static_assert(sizeof(AISquad) == 0x188, "AISquad size");

struct SquadList
{
    s32 count;
    u32 pad04;
    AISquad* head;
};
extern "C" u32 (*__imp_InitCritSecSpin_1412969B8)(void* cs, u32 spinCount);
extern "C" void InitSquad_140CA3B60(AISquad*, const char*);
struct SquadName { const char* text; };
}

// @decomp va=0x140ca35c0 symbol=CreateAISquad_140CA35C0 status=cleaned name=CreateAISquad subsys=server_and_world
extern "C" DECOMP_NOINLINE AISquad* CreateAISquad_140CA35C0(SquadList* list, SquadName key)
{
    const char* name = key.text;
    auto* node = PointerOps::ThroughCarry(static_cast<AISquad*>(MemAlloc_Get()->AllocImpl(sizeof(AISquad))));
    if (node)
    {
        node->f50 = 0;
        PointerOps::ThroughCarry(node)->f98 = 0;
        node->fC0 = 0xffffffffffffffffull;
        __imp_InitCritSecSpin_1412969B8(node->lock, 0xfa0);
        node->f148 = 0;
        node->f150 = 0;
        PointerOps::ThroughCarry(node)->f158 = 0;
        node->f160 = 0;
        node->f170 = 0;
        InitSquad_140CA3B60(node, name);
    }
    else
    {
        node = nullptr;
    }

    list->count++;
    if (name)
    {
        node->next = list->head;
        list->head = node;
    }
    else
    {
        node->next = nullptr;
    }
    return node;
}
