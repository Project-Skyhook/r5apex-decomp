// VGUI: adds a section with a wide-string title to vgui::SectionedListPanel.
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

struct CSectionHeader;
struct Methods
{
    void* (*Handle)(CSectionHeader*);
    void* slots[277];
    void (*Ensure)(CSectionHeader*, int);
};
struct ImageSlot
{
    void* image;
    int spacing;
};
struct CSectionHeader
{
    Methods* methods;
    byte pad[0x90];
    unsigned flags;
    byte pad2[0x1f4];
    ImageSlot* images;
    byte pad3[0x10];
    int count;
    byte pad4[0x18];
    int textIndex;
    byte pad5[0x54];
    int id, color;
    void* owner;
};
struct Surface
{
    struct Table
    {
        void* slots[112];
        void (*Register)(Surface*, void*, bool);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* slots[30];
        void (*Visible)(Panels*, void*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void Panel_UpdateSibling_1404C9710(CSectionHeader*);
extern "C" void Label_Init_1404AAA00(CSectionHeader*, void*, const char*, const char*);
extern "C" void SetText_1404AB7F0(CSectionHeader*, const wchar_t*, bool);
extern "C" void AddSection_1404E99B0(void*, int, CSectionHeader*, void*);
struct Allocator
{
    struct Table
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
    FORCEINLINE void* Allocate(size_t size) { return methods->Allocate(this, size); }
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
extern "C" Methods g_Methods_14138BC78;
extern "C" const char* ClassName_1404E62A0();
static bool g_MessagesRegistered_1696CCB6B;
static bool g_AnimationsRegistered_1696CCB69;
static bool g_VariablesRegistered_1696CCB80;
}

// @decomp va=0x1404e9760 symbol=SectionedList_AddSection_1404E9760 status=cleaned name=vgui::SectionedListPanel::AddSection subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedList_AddSection_1404E9760(void* owner, int id, const wchar_t* name, void* sort)
{
    auto self = static_cast<CSectionHeader*>(Memory()->Allocate(sizeof(CSectionHeader)));
    if (self)
    {
        Label_Init_1404AAA00(self, owner, "SectionHeader", "");
        self->methods = &g_Methods_14138BC78;
        if (!g_MessagesRegistered_1696CCB6B)
        {
            g_MessagesRegistered_1696CCB6B = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
        }
    
        if (!g_AnimationsRegistered_1696CCB69)
        {
            g_AnimationsRegistered_1696CCB69 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
        }
    
        if (!g_VariablesRegistered_1696CCB80)
        {
            g_VariablesRegistered_1696CCB80 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
        }
    
        self->color = 0;
        SetText_1404AB7F0(self, name, false);
        auto panels = g_Panels_14D40B358;
        auto table = panels->methods;
        table->Visible(panels, self->methods->Handle(self), false);
        self->owner = owner;
        self->id = id;
        if (self->textIndex != -1)
        {
            self->methods->Ensure(self, -1);
            if (self->textIndex >= 0)
                self->images[self->textIndex].image = nullptr;
            self->textIndex = -1;
        }
        self->count = 0;
        self->textIndex = -1;
    }
    else
        self = nullptr;
    Panel_UpdateSibling_1404C9710(self);
    auto surface = g_Surface_14D40B3B0;
    auto methods = surface->methods;
    methods->Register(surface, self->methods->Handle(self), true);
    AddSection_1404E99B0(owner, id, self, sort);
}
