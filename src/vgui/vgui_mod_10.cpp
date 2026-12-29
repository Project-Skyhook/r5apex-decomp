// @decomp-flags /favor:AMD64
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct NodeText;

struct InputState
{
    bool enabled;
    byte mode;
    bool restricted;
    byte attributes[0x55];
    bool active;
    int offset;
};

struct NodeText
{
    struct Methods
    {
        void* reserved[208];
        void (*UpdateText)(NodeText*, int, int, int);
    }* methods;
    byte base[0x28];
    InputState* input;
    byte panel[0x60];
    unsigned flags;
    byte entryData[0x6d0];
    bool readOnly;
    byte storage[3];
    u64 ranges[4];
    bool state;
    byte selection[2];
    bool editPending;
    int line;
    int itemId;
    void* tree;
};

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

struct Handler
{
    void (*invoke)();
    int offset, index, delta;
};
struct Message
{
    const char* name;
    int symbol;
    Handler handler;
    int count;
    int type;
    const char* argument;
    int argumentSymbol;
    int padding;
    const char* argument2;
    size_t argumentSymbol2;
    int type2;
    byte reserved[12];
};
extern "C" void HandleTextChanged_1402CF9E8();
extern "C" int UtlVec96_AddToTail(Messages*, const Message&);
extern "C" void TextEntry_Construct_4EF2C0(NodeText*, void*, const char*);
extern "C" void AddActionSignalTarget_1404C8680(NodeText*, NodeText*);
extern "C" void* CreateTreeNodeText_140503930();
extern "C" NodeText::Methods g_TreeNodeTextMethods_141392758;
static bool g_MessagesRegistered_1696CCC1A;
static bool g_AnimationsRegistered_1696CCC21;
static bool g_VariablesRegistered_1696CCC11;
static bool g_TextChangedRegistered_1696CCC1E;
}

// @decomp va=0x140503940 symbol=InitTreeNodeText_140503940 status=cleaned name=TreeNodeText::TreeNodeText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE NodeText* InitTreeNodeText_140503940(NodeText* self, void* parent, const char*, int itemId, void* tree)
{
    TextEntry_Construct_4EF2C0(self, parent, "TreeNodeText");
    self->methods = &g_TreeNodeTextMethods_141392758;

    if (!g_MessagesRegistered_1696CCC1A)
    {
        g_MessagesRegistered_1696CCC1A = true;
        auto map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "TreeNodeText");
        map->factory = CreateTreeNodeText_140503930;
        map->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "TextEntry");
    }

    if (!g_AnimationsRegistered_1696CCC21)
    {
        g_AnimationsRegistered_1696CCC21 = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeNodeText");
        map->factory = CreateTreeNodeText_140503930;
        map->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "TextEntry");
    }

    if (!g_VariablesRegistered_1696CCC11)
    {
        g_VariablesRegistered_1696CCC11 = true;
        auto map = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "TreeNodeText");
        map->factory = CreateTreeNodeText_140503930;
        map->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "TextEntry");
    }

    if (!g_TextChangedRegistered_1696CCC1E)
    {
        g_TextChangedRegistered_1696CCC1E = true;
        Handler handler = { HandleTextChanged_1402CF9E8, 0, 0, 0 };
        auto map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "TreeNodeText");
        alignas(16) Message message;
        message.name = "TextChanged";
        message.handler = handler;
        message.count = 0;
        message.type = 0;
        message.argument = nullptr;
        message.argumentSymbol = 0;
        message.argument2 = nullptr;
        message.argumentSymbol2 = 0;
        message.type2 = 0;
        UtlVec96_AddToTail(map, message);
    }

    self->ranges[0] = 0;
    self->ranges[1] = 0;
    self->ranges[2] = 0;
    self->ranges[3] = 0;
    self->tree = tree;
    self->itemId = itemId;
    self->readOnly = false;
    self->state = false;
    if (self->input->restricted)
        self->methods->UpdateText(self, 0, -1, 0);
    self->input->enabled = false;
    self->input->active = false;
    self->input->offset = 0;
    AddActionSignalTarget_1404C8680(self, self);
    static_cast<volatile NodeText*>(self)->editPending = false;
    self->line = 0;
    self->selection[0] = 1;
    self->selection[1] = 0;
    self->flags |= 0x400;
    return self;
}
