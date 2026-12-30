// @decomp-ltcg
#include "tier0/memalloc.h"
#include "gameui/base_mod_hybrid_button.h"

using namespace HybridButtonUI;

static DECOMP_NOINLINE HybridButton* BaseModHybridButton_Init_140944860(HybridButton* self, Panel* parent, const char* name, const char* text, void* target, const char* command)
{
    return InitHybridButton(self, parent, name, text, target, command);
}

namespace HybridButtonUI
{
struct RuiButtonPanel : HybridButton
{
    u8 pad[0x6d0 - sizeof(HybridButton)];
    s32 field6d0;
    s32 field6d4;
    u64 field6d8;
    u8 pad6e0[0x750 - 0x6e0];
    u8 field750;
    u8 pad751[0x760 - 0x751];
    volatile u8 field760;
    byte tail[0x770 - 0x761];
};
static_assert(sizeof(RuiButtonPanel) == 0x770, "RuiButton size");

extern "C"
{
    extern Panel::Methods g_RuiButtonMethods_141485228;
    void* ClientEnt_lea_global_92e890();
}
extern "C" bool g_RBMsg_1696E9B86, g_RBAnim_1696E9B72, g_RBVar_1696E97ED;
}

// @decomp va=0x140938bd0 linkage=internal symbol=RuiButton_Create_140938BD0 status=cleaned name=RuiButtonInit subsys=client_entities
static DECOMP_NOINLINE RuiButtonPanel* RuiButton_Create_140938BD0(RuiButtonPanel* self, Panel* parent, const char* name, const char* text, void* target, const char* command)
{
    BaseModHybridButton_Init_140944860(self, parent, name, text, target, command);
    self->methods = &g_RuiButtonMethods_141485228;
    if (!g_RBMsg_1696E9B86)
    {
        g_RBMsg_1696E9B86 = true;
        Messages* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiButton");
        entry->factory = ClientEnt_lea_global_92e890;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "BaseModUI::BaseModHybridButton");
    }
    if (!g_RBAnim_1696E9B72)
    {
        g_RBAnim_1696E9B72 = true;
        Animations* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RuiButton");
        entry->factory = ClientEnt_lea_global_92e890;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "BaseModUI::BaseModHybridButton");
    }
    if (!g_RBVar_1696E97ED)
    {
        g_RBVar_1696E97ED = true;
        Variables* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "RuiButton");
        entry->factory = ClientEnt_lea_global_92e890;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "BaseModUI::BaseModHybridButton");
    }
    self->field6d0 = -1;
    self->field6d4 = 0;
    self->field6d8 = 0;
    self->field750 = 0;
    self->field760 = 0;
    return self;
}

// @decomp va=0x140937df0 symbol=AllocateRuiButton_140937DF0 status=cleaned name=AllocateRuiButton subsys=client_entities
extern "C" DECOMP_NOINLINE RuiButtonPanel* AllocateRuiButton_140937DF0()
{
    auto* panel = static_cast<RuiButtonPanel*>(MemAlloc_Get()->AllocImpl(sizeof(RuiButtonPanel)));
    if (panel)
        return RuiButton_Create_140938BD0(panel, nullptr, nullptr, "RuiButton", nullptr, nullptr);
    return nullptr;
}

// @decomp va=0x140944790 symbol=AllocateHybridButton_140944790 status=cleaned name=AllocateHybridButton subsys=hud_and_rui
extern "C" DECOMP_NOINLINE HybridButton* AllocateHybridButton_140944790()
{
    auto* panel = static_cast<HybridButton*>(MemAlloc_Get()->AllocImpl(sizeof(HybridButton)));
    if (panel)
        return BaseModHybridButton_Init_140944860(panel, nullptr, nullptr, "HybridButton", nullptr, nullptr);
    return nullptr;
}

namespace GridUI
{
namespace
{
using Factory = void* (*)();
extern "C" void* ClientEnt_lea_global_92e9f0();

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* event, void (*handler)())
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), "GridButton");
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = 0;
    message.type1 = 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct GridButton
{
    const void* methods;
    byte pad008[0x778 - 8];
    int index;
    bool placeholder;
};
extern "C" const char g_EmptyString_141324120[];
extern "C" const byte g_GridButtonMethods_141484800[];
extern "C" void OnSetFocus_1404D6260();
extern "C" void OnButtonSelected_140496BF4();
extern "C" bool g_MessagesRegistered_1696E98A2;
extern "C" bool g_AnimationsRegistered_1696E9B01;
extern "C" bool g_VariablesRegistered_1696E98CC;
extern "C" bool g_SetFocusRegistered_1696E9B29;
extern "C" bool g_ButtonSelectedRegistered_1696E98A3;
}

// @decomp va=0x14092ea00 symbol=GridButton_Create status=cleaned name=GridButton_Create subsys=client_entities
extern "C" DECOMP_NOINLINE GridButton* GridButton_Create(GridButton* button, void* parent, const char* name, int index, bool placeholder)
{
    RuiButton_Create_140938BD0(reinterpret_cast<RuiButtonPanel*>(button), static_cast<Panel*>(parent), name, g_EmptyString_141324120, nullptr, nullptr);
    button->methods = g_GridButtonMethods_141484800;
    const Factory factory = ClientEnt_lea_global_92e9f0;
    if (!g_MessagesRegistered_1696E98A2)
    {
        g_MessagesRegistered_1696E98A2 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GridButton");
        entry->factory = factory;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiButton");
    }
    if (!g_AnimationsRegistered_1696E9B01)
    {
        g_AnimationsRegistered_1696E9B01 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GridButton");
        entry->factory = factory;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "RuiButton");
    }
    if (!g_VariablesRegistered_1696E98CC)
    {
        g_VariablesRegistered_1696E98CC = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GridButton");
        entry->factory = factory;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "RuiButton");
    }
    Install(g_SetFocusRegistered_1696E9B29, "SetFocus", OnSetFocus_1404D6260);
    Install(g_ButtonSelectedRegistered_1696E98A3, "ButtonSelected", OnButtonSelected_140496BF4);
    button->placeholder = placeholder;
    button->index = index;
    return button;
}

}
