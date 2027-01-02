#include "tier0/platform.h"
namespace {
struct Item {
    virtual void Slot0() = 0;
    virtual void Release() = 0;
    virtual void Slot2() = 0;
    virtual void Process() = 0;
};
struct Node {
    Node* next;
    Item* item;
};
struct Queue;
struct Pool;
extern "C" Queue g_CollList_165C55A90;
extern "C" Pool g_CollPool_165C55AC0;
extern "C" volatile s32 g_CollCount_165C55AB0;
extern "C" void CollPre_140D7A150(void*);
extern "C" void CollPost_140D79DC0(void*);
extern "C" void EngineQueue_Push(Queue*, void* const*);
extern "C" Node* CollListPop_1402691E0(Queue*);
extern "C" __declspec(dllimport) void ListFree_141296490(Pool*, Node*);

static FORCEINLINE Item* PopItem()
{
    Node* node = CollListPop_1402691E0(&g_CollList_165C55A90);
    if (!node)
        return nullptr;
    Item* item = node->item;
    ListFree_141296490(&g_CollPool_165C55AC0, node);
    return item;
}
}
// @decomp va=0x140d79fe0 symbol=CServerCollisionEvent_Update_140D79FE0 status=cleaned name=CServerCollisionEvent::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerCollisionEvent_Update_140D79FE0(void* self)
{
    CollPre_140D7A150(self);
    if (g_CollCount_165C55AB0)
    {
        // Queue a null sentinel so items added during processing wait for the next update.
        void* end = nullptr;
        EngineQueue_Push(&g_CollList_165C55A90, &end);
        while (Item* item = PopItem())
        {
            item->Process();
            item->Release();
        }
    }
    CollPost_140D79DC0(self);
}
