// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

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

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    alignas(16) PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = 1;
    message.type1 = 7;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Panels
{
    struct Table
    {
        void* slots[2];
        void (*Pos)(Panels*, void*, int, int);
    }* methods;
};
extern "C" const char* ClassName_1405049C0();
static bool g_MessagesRegistered_1696CCC18;
static bool g_AnimationsRegistered_1696CCC1F;
static bool g_VariablesRegistered_1696CCC19;
extern "C" const char* ClassName_140504850();
static bool g_MessagesRegistered_1696CCC09;
static bool g_AnimationsRegistered_1696CCC10;
static bool g_VariablesRegistered_1696CCC20;

struct TreeView { byte reserved[0x27c]; signed char flags; };
struct TreeNode;
struct Input { byte reserved[0x78]; bool enabled; };
struct Control
{
    struct Table
    {
        void* (*Handle)(Control*);
        void (*Position)(Control*, int, int);
        void* reserved[52];
        void (*SetTarget)(Control*, TreeNode*);
        void* reserved2[104];
        void (*Drop)(Control*, bool, float);
        void* reserved3[125];
        void (*Editable)(Control*, bool);
        void* reserved4[4];
        void (*Multiline)(Control*, bool);
    }* methods;
    byte pad[0x28];
    Input* input;
};
struct DropPanel : Control
{
    byte reserved[0x244];
    int id;
    TreeView* tree;
};
struct TreeNode
{
    void* methods;
    byte reserved[0x274];
    int id;
    byte gap[8];
    void* data;
    void* children;
    s64 capacity, grow;
    int count;
    int pad;
    bool expanded;
    int imageIndex, selectedIndex;
    Control* text;
    Control* plus;
    Control* image;
    DropPanel* drop;
    TreeView* tree;
    int depth;
    byte flags;
};
extern "C" void Panel_Init_1404C1920(void*, void*, const char*);
extern "C" byte methods_141390908;
extern "C" Control::Table image_1413910B0, drop_141391858;
extern "C" Panels* g_Panels_14D40B358;
extern "C" Control* InitPlus_1404FE4C0(void*, const char*);
extern "C" void InitImage_1404A9110(Control*, TreeNode*, const char*);
static bool g_LabelChanged_1696CCC1D;
extern "C" void LabelChanged_1404BB48C();

static FORCEINLINE void SetPos(Control* control, int x, int y)
{
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->Pos(panels, control->methods->Handle(control), x, y);
}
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
    bool selecting;
    bool cancelSelection;
    bool editPending;
    int line;
    int itemId;
    void* tree;
};

extern "C" void HandleTextChanged_1402CF9E8();
extern "C" void TextEntry_Construct_1404EF2C0(NodeText*, void*, const char*);
extern "C" void AddActionSignalTarget_1404C8680(NodeText*, NodeText*);
extern "C" const char* CreateTreeNodeText_140503930();
extern "C" NodeText::Methods g_TreeNodeTextMethods_141392758;
static bool g_MessagesRegistered_1696CCC1A;
static bool g_AnimationsRegistered_1696CCC21;
static bool g_VariablesRegistered_1696CCC11;
static bool g_TextChangedRegistered_1696CCC1E;
}

static DECOMP_NOINLINE NodeText* InitTreeNodeText_140503940(NodeText* self, void* parent, const char*, int itemId, void* tree)
{
    TextEntry_Construct_1404EF2C0(self, parent, "TreeNodeText");
    self->methods = &g_TreeNodeTextMethods_141392758;

    if (!g_MessagesRegistered_1696CCC1A)
    {
        g_MessagesRegistered_1696CCC1A = true;
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNodeText");
        map->className = CreateTreeNodeText_140503930;
        map->base = FindMessages_1404D4190(GetMessages_1404D4770(), "TextEntry");
    }

    if (!g_AnimationsRegistered_1696CCC21)
    {
        g_AnimationsRegistered_1696CCC21 = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeNodeText");
        map->className = CreateTreeNodeText_140503930;
        map->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "TextEntry");
    }

    if (!g_VariablesRegistered_1696CCC11)
    {
        g_VariablesRegistered_1696CCC11 = true;
        auto map = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeNodeText");
        map->className = CreateTreeNodeText_140503930;
        map->base = FindVariables_1404D4540(GetVariables_1404D4800(), "TextEntry");
    }

    if (!g_TextChangedRegistered_1696CCC1E)
    {
        g_TextChangedRegistered_1696CCC1E = true;
        PanelMethod handler = { HandleTextChanged_1402CF9E8, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNodeText");
        alignas(16) PanelMessage message;
        message.name = "TextChanged";
        message.method = handler;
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
    self->flags |= 0x400;
    self->line = 0;
    self->selecting = true;
    self->cancelSelection = false;
    self->editPending = false;
    return self;
}

// @decomp va=0x1405049D0 symbol=TreeNode_Init_1405049D0 status=cleaned name=vgui::TreeNode::TreeNode subsys=vgui_and_input
extern "C" TreeNode* TreeNode_Init_1405049D0(TreeNode* self, void* parent, int id, TreeView* tree)
{
    Panel_Init_1404C1920(self, parent, "TreeNode");
    self->methods = &methods_141390908;
    if (!g_MessagesRegistered_1696CCC18)
    {
        g_MessagesRegistered_1696CCC18 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNode");
        entry->className = ClassName_1405049C0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCC1F)
    {
        g_AnimationsRegistered_1696CCC1F = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeNode");
        entry->className = ClassName_1405049C0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCC19)
    {
        g_VariablesRegistered_1696CCC19 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeNode");
        entry->className = ClassName_1405049C0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_LabelChanged_1696CCC1D, "TreeNode", "LabelChanged", LabelChanged_1404BB48C);
    auto allocator = g_MemAlloc_14D40B538;
    self->id = id;
    self->children = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    _WriteBarrier();
    self->flags &= ~2;
    self->drop = nullptr;
    self->depth = 0;
    self->data = nullptr;
    self->tree = tree;
    self->imageIndex = 0;
    self->selectedIndex = 0;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    auto memory = allocator->Allocate(0x3c0);
    auto plus = memory ? InitPlus_1404FE4C0(memory, "+") : nullptr;
    self->plus = plus;
    plus->methods->Position(plus, 3, 1);

    auto image = static_cast<Control*>(Memory()->Allocate(0x2d8));
    if (image)
    {
        InitImage_1404A9110(image, self, "TreeImage");
        image->methods = &image_1413910B0;
        _ReadWriteBarrier();
        auto input = reinterpret_cast<Input*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)image->input)));
        input->enabled = true;
    }
    else
        image = nullptr;
    self->image = image;
    SetPos(image, 20, 3);
    memory = Memory()->Allocate(0x7a8);
    auto text = memory ? reinterpret_cast<Control*>(InitTreeNodeText_140503940(static_cast<NodeText*>(memory), self, "TreeNodeText", self->id, tree)) : nullptr;
    self->text = text;
    text->methods->Multiline(text, false);
    self->text->methods->Editable(self->text, false);
    SetPos(self->text, 40, 0);
    self->text->methods->SetTarget(self->text, self);
    if (tree->flags < 0)
    {
        auto drop = static_cast<DropPanel*>(Memory()->Allocate(0x288));
        if (drop)
        {
            Panel_Init_1404C1920(drop, self, "TreeNodeDropPanel");
            drop->methods = &drop_141391858;
            if (!g_MessagesRegistered_1696CCC09)
            {
                g_MessagesRegistered_1696CCC09 = true;
                auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeNodeDropPanel");
                entry->className = ClassName_140504850;
                entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
            }

            if (!g_AnimationsRegistered_1696CCC10)
            {
                g_AnimationsRegistered_1696CCC10 = true;
                auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeNodeDropPanel");
                entry->className = ClassName_140504850;
                entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
            }

            if (!g_VariablesRegistered_1696CCC20)
            {
                g_VariablesRegistered_1696CCC20 = true;
                auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeNodeDropPanel");
                entry->className = ClassName_140504850;
                entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
            }

            drop->id = id;
            drop->tree = tree;
        }
        else
            drop = nullptr;
        self->drop = drop;
        SetPos(drop, 0, 0);
        self->drop->methods->Drop(self->drop, true, 0.0f);
    }
    self->flags &= ~1;
    self->expanded = false;
    return self;
}
