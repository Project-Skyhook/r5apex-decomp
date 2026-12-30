#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utlvector.h"
#include <string.h>

namespace
{
using Panels = CUtlVector<void*>;
struct Surface
{
    byte reserved[0xd0];
    Panels panels;
};
extern "C" void Grow_14029F440(Panels*);

static FORCEINLINE int Find(const Panels& list, void* panel)
{
    for (int index = 0; index < list.Count(); ++index)
        if (list[index] == panel)
            return index;
    return -1;
}
}

// @decomp va=0x140548780 symbol=MatSystemSurface_MoveToFront status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSystemSurface_MoveToFront(Surface* self, void* panel)
{
    self = reinterpret_cast<Surface*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));

    auto& list = self->panels;
    int index = Find(list, panel);
    if (index == -1)
        return;
    ptrdiff_t tail = list.Count() - index - 1;
    if (tail > 0)
        memmove(&list[index], &list[index + 1], size_t(tail) * sizeof(void*));
    self->panels.m_Size = list.Count() - 1;

    Grow_14029F440(&list);
    tail = list.Count() - 1;
    if (tail > 0)
        memmove(list.Base() + 1, list.Base(), size_t(tail) * sizeof(void*));
    list[0] = panel;
}
