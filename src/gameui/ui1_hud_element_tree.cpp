// Source Engine gameui: RemoveHudElement and RemoveAllHudElements implementations.
#include "tier0/platform.h"

namespace
{
struct HudElement;
struct ScriptHud
{
    byte reserved[0x18];
    HudElement* elements[8000];
    int count;
    void* vm;
    int index;
};
struct HudElement
{
    virtual ~HudElement() = 0;
    byte reserved[0x18];
    int index;
    byte reserved2[0xc];
    s64 scriptHandle;
    ScriptHud* hud;
    HudElement* parent;
    HudElement* firstChild;
    HudElement* previous;
    HudElement* next;
};
extern "C" void ReleaseScriptInstance_1410567B0(void*, s64);
}

extern "C" void RemoveHudElement_14098E480(ScriptHud*, HudElement*);

namespace
{
static FORCEINLINE int DeleteElement(ScriptHud* hud, HudElement* element)
{
    while (element->firstChild)
        RemoveHudElement_14098E480(hud, element->firstChild);

    if (element->previous)
        element->previous->next = element->next;
    if (element->next)
        element->next->previous = element->previous;
    if (element->parent && element->parent->firstChild == element)
        element->parent->firstChild = element->next;

    s64 handle = element->scriptHandle;
    int index = element->index;
    element->index = -1;
    if (handle != -1)
        ReleaseScriptInstance_1410567B0(hud->vm, handle);
    element->scriptHandle = -1;
    delete element;
    return index;
}
}

// @decomp va=0x14098e480 symbol=RemoveHudElement_14098E480 status=cleaned name=RemoveHudElement subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RemoveHudElement_14098E480(ScriptHud* hud, HudElement* element)
{
    int index = DeleteElement(hud, element);
    if (index < --hud->count)
    {
        auto last = hud->elements[hud->count];
        hud->elements[index] = last;
        last->index = index;
    }
}

// @decomp va=0x14098e560 symbol=RemoveAllHudElements_14098E560 status=cleaned name=RemoveAllHudElements subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RemoveAllHudElements_14098E560(ScriptHud* hud)
{
    while (hud->count)
    {
        auto element = hud->elements[hud->count - 1];
        int index = DeleteElement(hud, element);
        --hud->count;
        if (index < hud->count)
        {
            auto last = hud->elements[hud->count];
            hud->elements[index] = last;
            last->index = index;
        }
    }
}
