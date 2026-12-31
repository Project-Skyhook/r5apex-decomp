#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct Label
{
    struct Methods
    {
        void* (*Handle)(Label*);
        void* slots0[4];
        void (*OnTextChanged)(Label*);
        void* slots1[66];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots2[168];
        void (*ContentSize)(Label*, int*, int*);
        void* slots3[14];
        void (*SetTextIndex)(Label*, u16);
        void* slots4[15];
        u16 (*SetWideText)(Label*, const wchar_t*);
        u16 (*SetNarrowText)(Label*, const char*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte reserved2[0x69];
    bool initialX, currentX, initialY, currentY;
};
struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetTextImage_1404FEE10(void*, const char*, const char**, int);
struct ClientNotice
{
    byte pad00[0x3c0];
    Label* label;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
}

static FORCEINLINE void SetSize(Label* label, int width, int height)
{
    auto* manager = g_PanelManager_14D40B358;
    manager->methods->SetSize(manager, label->methods->Handle(label), width, height);
}

// @decomp va=0x140927810 symbol=ClientNotice_SetText_140927810 status=cleaned name=ClientNotice_SetText subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientNotice_SetText_140927810(ClientNotice* __restrict element, const char* __restrict text)
{
    auto label = element->label;
    SetTextImage_1404FEE10(label->image, text, nullptr, 0);
    auto methods = PointerOps::ThroughCarry(label->methods);
    u16 index;
    if (*text == '#')
    {
        auto translated = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text);
        index = methods->SetWideText(label, translated);
    }
    else
        index = methods->SetNarrowText(label, text);
    methods->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
    int width, height;
    element->label->methods->ContentSize(element->label, &width, &height);
    SetSize(element->label, width, height);
}
