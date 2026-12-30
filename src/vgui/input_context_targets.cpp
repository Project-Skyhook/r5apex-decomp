#include "tier0/platform.h"
#include "vgui/panel_vector_remove.h"

namespace
{
struct Context
{
    void* focus;
    byte reserved[0x568];
    CUtlVector<void*> targets;
    byte pad590[0x48];
};
struct Slot
{
    Context context;
    int prev;
    int next;
};
static_assert(sizeof(Slot) == 0x5e0, "Context slot stride");
struct Input
{
    byte pad00[0x368];
    Context fallback;
    int active;
    Slot* slots;
};
static_assert(offsetof(Input, slots) == 0x948, "Context array offset");

static FORCEINLINE Context* GetContext(Input* self, int id)
{
    return id == -1 ? &self->fallback : &self->slots[id].context;
}
}

// @decomp va=0x140521840 symbol=Win32Input_RemoveTarget status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Win32Input_RemoveTarget(Input* self, void* target)
{
    if (!target)
        return;
    auto context = GetContext(self, self->active);
    if (context)
        FindAndRemove(context->targets, target);
}
