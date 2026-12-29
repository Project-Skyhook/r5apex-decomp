// Source Engine gameui: CClientScriptHudElement::GetListItem implementation.
#include "tier0/platform.h"

namespace
{
struct ListPanel
{
    struct Methods
    {
        void* slots0[24];
        const char* (*GetName)(ListPanel*);
        void* slots1[174];
        bool (*IsList)(ListPanel*);
    }* methods;
    byte reserved[0x2e0];
    void** items;
    byte reserved2[0x10];
    int count;
};
struct HudElement
{
    byte reserved[0x28];
    ListPanel* panel;
    void* scriptObject;
    void* hud;
};
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" HudElement* FindHudElement_14098E380(void*, void*);
}

// @decomp va=0x140984920 symbol=HudElement_GetListItem_140984920 status=cleaned name=CClientScriptHudElement::GetListItem subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudElement_GetListItem_140984920(HudElement* element, int index)
{
    bool isList = element->panel->methods->IsList(element->panel);
    auto list = element->panel;
    if (!isList)
    {
        Report_1408DDB70("Hud element is not a list. (%s)", list->methods->GetName(list));
        return nullptr;
    }
    if (index < 0 || index >= static_cast<u16>(list->count))
    {
        Report_1408DDB70("Index %i is invalid (max %i)", index, static_cast<u16>(list->count));
        return nullptr;
    }
    auto row = static_cast<u16>(index) < list->count ? list->items[static_cast<u16>(index)] : nullptr;
    auto child = FindHudElement_14098E380(element->hud, row);
    return child ? child->scriptObject : nullptr;
}
