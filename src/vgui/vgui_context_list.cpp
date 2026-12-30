// @decomp-ltcg
#include "vgui_context_list.h"

namespace
{
using VGuiContextList::UtlLL16_8;
struct Gui
{
    byte pad00[0x88];
    UtlLL16_8 contexts;
};
struct Input
{
    struct Methods
    {
        void* pad00[90];
        int (*CreateContext)(Input*);
    }* methods;
};

extern "C" Input g_Input_1641E58D0;
extern "C" u16 Allocate_14052ED70(UtlLL16_8*);

static DECOMP_NOINLINE void Unlink_14052ECE0(UtlLL16_8* list, u16 index)
{
    VGuiContextList::Unlink(list, index);
}

static FORCEINLINE u16 AddContext(Gui* self)
{
    auto& list = self->contexts;
    u16 index = Allocate_14052ED70(&list);
    if (index == 0xffff)
        return 0xffff;
    Unlink_14052ECE0(&list, index);
    auto& node = list.memory[index];
    node.next = 0xffff;
    u16 tail = list.tail;
    node.prev = tail;
    list.tail = index;
    if (tail == 0xffff)
        list.head = index;
    else
        list.memory[tail].next = index;
    ++list.elemCount;

    return index;
}
}

// @decomp va=0x140527fc0 symbol=VGui_CreateContext status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VGui_CreateContext(Gui* self)
{
    u16 index = AddContext(self);
    auto& context = self->contexts.memory[index];
    context.data = g_Input_1641E58D0.methods->CreateContext(&g_Input_1641E58D0);
    return index;
}
