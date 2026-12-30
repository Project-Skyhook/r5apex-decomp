#include "tier0/platform.h"

namespace
{
struct Panel
{
    void** methods;
    byte reserved[0x3a0];
    bool dragging;
    int mode;
    byte pad[8];
    Panel* target;
    int startX, startY;
};

struct Interface { void** methods; };
extern "C" Interface* g_Manager_14D40B358;
extern "C" Interface* g_Input_14D40B3B8;
extern "C" Interface* g_Engine_14D415040;

template<int Offset, class Result, class T, class... Args>
static FORCEINLINE Result Call(T* self, Args... args)
{
    using Fn = Result (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
}

// @decomp va=0x140926620 symbol=BeginPanelDrag_140926620 status=cleaned name=BeginPanelDrag subsys=client_entities
extern "C" DECOMP_NOINLINE void BeginPanelDrag_140926620(Panel* self, int code, int action)
{
    self->dragging = true;
    Call<0x8c0, void>(self, self->mode, action, self->target);

    auto manager = g_Manager_14D40B358;
    using GetZ = int (*)(Interface*, void*);
    using SetZ = void (*)(Interface*, void*, int);
    auto methods = manager->methods;
    int z = reinterpret_cast<GetZ>(methods[0x90 / 8])(manager, Call<0, void*>(self));
    manager = g_Manager_14D40B358;
    methods = manager->methods;
    reinterpret_cast<SetZ>(methods[0x88 / 8])(manager, Call<0, void*>(self->target), z - 1);

    using SetInput = void (*)(Interface*, void*);
    auto input = g_Input_14D40B3B8;
    methods = input->methods;
    reinterpret_cast<SetInput>(methods[1])(input, Call<0, void*>(self->target));
    input = g_Input_14D40B3B8;
    methods = input->methods;
    reinterpret_cast<SetInput>(methods[2])(input, Call<0, void*>(self->target));
    Call<0x608, void>(g_Engine_14D415040);
    if (code)
    {
        Call<0x220, void>(self->target, code);
        Call<0x40, void>(g_Input_14D40B3B8, &self->startX, &self->startY);
    }
}
