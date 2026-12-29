// Source Engine inputsystem: IsPanelInModalSubtree implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* reserved[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
};

struct ModalState
{
    byte fields[0x530];
    Panel* modalPanel;
    byte state[0x22];
    bool restrictToSubtree;
    byte padding[5];
    Panel* modalSubtree;

};


struct Input
{
    byte reserved[0x368];
    ModalState defaultContext;
    byte state[0x70];
    int currentContext;
    struct Context
    {
        ModalState modal;
        byte tail[0x78];
    }* contexts;

    FORCEINLINE ModalState* Current()
    {
        return currentContext == -1 ? &defaultContext : &contexts[currentContext].modal;
    }
};
}

// @decomp va=0x14051d8a0 symbol=IsPanelInModalSubtree_14051D8A0 status=cleaned name=IsPanelInModalSubtree subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool IsPanelInModalSubtree_14051D8A0(Input* input, Panel* panel)
{
    if (!panel)
        return true;
    ModalState* context = input->Current();
    if (context->modalSubtree)
    {
        const bool hasParent = panel->methods->HasParent(panel, context->modalSubtree);
        const bool restrictToSubtree = context->restrictToSubtree;
        if (hasParent)
            return restrictToSubtree;
        return !restrictToSubtree;
    }
    return true;
}
