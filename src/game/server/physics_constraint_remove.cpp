#include "entity_slot_handle.h"

namespace
{
using namespace ServerHandles;
struct Controller
{
    u8 reserved[0xb20];
    SlotHandle first;
    SlotHandle second;
    void* constraint;
    u8 pad[8];
    bool managed;
};

struct Solver
{
    void** methods;
};
extern "C" Solver* g_Solver_14D4EA6B0;
extern "C" void DestroyConstraint_140F63C90(void*);
extern "C" void UpdateOnRemove_140CF7B80(Controller*);
}

// @decomp va=0x140d89ba0 size=264 symbol=RemovePhysicsConstraint_140D89BA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemovePhysicsConstraint_140D89BA0(Controller* self)
{
    if (self->managed)
    {
        DestroyConstraint_140F63C90(self->constraint);
        self->constraint = nullptr;
        u8* second = self->second.Resolve<false>();
        u8* first = self->first.Resolve<false>();
        if (first && second)
        {
            using Remove = void (*)(Solver*, u8*, u8*);
            reinterpret_cast<Remove>(g_Solver_14D4EA6B0->methods[2])(g_Solver_14D4EA6B0, first, second);
        }
    }
    else
    {
        const SlotHandle& handle = self->second;
        if (handle.IsValid())
        {
            u8* entity = handle.GetAssigned();
            *reinterpret_cast<u32*>(entity + 0x3c0) = 0;
        }
    }
    UpdateOnRemove_140CF7B80(self);
}
