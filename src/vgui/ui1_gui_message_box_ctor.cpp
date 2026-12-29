// Source Engine vgui: MessageBox_Init implementation.
#include "tier0/platform.h"

namespace
{
struct MessageBox
{
    const void* methods;
    byte reserved[0x3c0];
    void* label;
};
extern "C" char g_GuiMessageBoxMethods_141380AF8[];
extern "C" void* CreateGuiMessageBox_1404BDCC0();
extern "C" void Frame_Init_1404A3B70(MessageBox*, void*, const char*, bool, bool);
extern "C" void Frame_SetTitle_1404A5E40(MessageBox*, const char*, bool);
extern "C" u8* Construct_1404AAA00(u8*, void*, const char*, const char*);
extern "C" void MessageBox_Setup_1404BDFA0(MessageBox*);

struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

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
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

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
};
extern "C" void OnShutdownRequest_140496C84();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
static bool messageMapRegistered;
static bool animationMapRegistered;
static bool variableMapRegistered;
static bool shutdownRegistered;
}

// @decomp va=0x1404bdd30 symbol=MessageBox_Init_1404BDD30 status=cleaned name=MessageBox_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MessageBox* MessageBox_Init_1404BDD30(MessageBox* self, const char* title, const char* text, void* parent)
{
    Frame_Init_1404A3B70(self, parent, nullptr, false, true);
    self->methods = g_GuiMessageBoxMethods_141380AF8;
    if (!messageMapRegistered)
    {
        messageMapRegistered = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GuiMessageBox");
        entry->factory = CreateGuiMessageBox_1404BDCC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Frame");
    }
    if (!animationMapRegistered)
    {
        animationMapRegistered = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GuiMessageBox");
        entry->factory = CreateGuiMessageBox_1404BDCC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Frame");
    }
    if (!variableMapRegistered)
    {
        variableMapRegistered = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GuiMessageBox");
        entry->factory = CreateGuiMessageBox_1404BDCC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Frame");
    }
    if (!shutdownRegistered)
    {
        shutdownRegistered = true;
        Handler handler = { OnShutdownRequest_140496C84, 0, 0, 0 };
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GuiMessageBox");
        alignas(16) Message message;
        message.name = "ShutdownRequest";
        message.handler = handler;
        message.count = 0;
        message.type = 0;
        message.argument = nullptr;
        message.argumentSymbol = 0;
        message.argument2 = nullptr;
        message.argumentSymbol2 = 0;
        message.type2 = 0;
        RegisterMessage_1402227B0(entry, message);
    }
    Frame_SetTitle_1404A5E40(self, title, true);
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto storage = static_cast<u8*>(allocator->methods->Allocate(allocator, 0x318));
    self->label = storage ? Construct_1404AAA00(storage, self, nullptr, text) : nullptr;
    MessageBox_Setup_1404BDFA0(self);
    return self;
}
