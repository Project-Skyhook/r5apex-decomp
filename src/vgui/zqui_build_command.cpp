// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
namespace
{
static FORCEINLINE int CompareAscii(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return CompareAscii(left, right);
}
}
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void (*Enable)(Panel*, bool);
        void* slots2[3];
        bool (*Save)(Panel*);
        void* slots6[9];
        void (*Exit)(Panel*);
        void* slot16;
        bool (*Active)(Panel*);
        void* slots18[36];
        void (*Target)(Panel*, Panel*);
        void* slots55[7];
        void (*Enabled)(Panel*, bool);
        void* slots63[244];
        void (*Modal)(Panel*, bool);
        void* slots308[4];
        void (*Apply)(Panel*);
        void* slot313;
        void (*DeletePanel)(Panel*);
    }* methods;
    byte pad[0x3c8];
    Panel* group;
    byte pad2[0x20];
    Panel* save;
};
struct Surface {
    struct Methods {
        void* slots[58];
        void (*Restrict)(Surface*, void*, bool);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
extern "C" void Revert_14048EDC0(Panel*);
extern "C" Panel* Init_1404BDD30(void*, const char*, const char*, Panel*);
extern "C" void Base_1404A70D0(Panel*, const char*);
}

// @decomp va=0x1404949c0 symbol=Build_Command_1404949C0 status=cleaned name=vgui::BuildModeDialog::OnCommand subsys=vgui_and_input
extern "C" void Build_Command_1404949C0(Panel* self, const char* command)
{
    if (!Compare_140466D30(command, "Save"))
    {
        self->methods->Apply(self);
        if (self->group->methods->Save(self->group))
            self->save->methods->Enabled(self->save, false);
    }
    else if (!Compare_140466D30(command, "Exit"))
    {
        if (self->group->methods->Active(self->group))
            self->group->methods->Exit(self->group);
        self->group->methods->Enable(self->group, false);
    }
    else if (!Compare_140466D30(command, "Apply"))
        self->methods->Apply(self);
    else if (!Compare_140466D30(command, "DeletePanel"))
        self->methods->DeletePanel(self);
    else if (!Compare_140466D30(command, "RevertToSaved"))
    {
        auto surface = surface_14D40B3B0;
        surface->methods->Restrict(surface, self->methods->Handle(self), false);
        Revert_14048EDC0(self->group);
    }
    else if (!Compare_140466D30(command, "ShowHelp"))
    {
        char help[] = "In the Build Mode Dialog Window:\n"
            "Delete button - deletes the currently selected panel if it is deletable.\n"
            "Apply button - applies changes to the Context Panel.\n"
            "Save button - saves all settings to file. \n"
            "Revert to saved- reloads the last saved file.\n"
            "Auto Update - any changes apply instantly.\n"
            "Typing Enter in any text field applies changes.\n"
            "New Control menu - creates a new panel in the upper left corner.\n"
            "\n"
            "In the Context Panel:\n"
            "After selecting and moving a panel Ctrl-z will undo the move.\n"
            "Shift clicking panels allows multiple panels to be selected into a group.\n"
            "Ctrl-c copies the settings of the last selected panel.\n"
            "Ctrl-v creates a new panel with the copied settings at the location of the mouse pointer.\n"
            "Arrow keys slowly move panels, holding shift + arrow will slowly resize it.\n"
            "Holding right mouse button down opens a dropdown panel creation menu.\n"
            "  Panel will be created where the menu was opened.\n"
            "Delete key deletes the currently selected panel if it is deletable.\n"
            "  Does nothing to multiple selections.";
        auto mem = Memory()->Allocate(0x3f8);
        auto box = mem ? Init_1404BDD30(mem, "Build Mode Help", help, self) : nullptr;
        box->methods->Target(box, self);
        box->methods->Modal(box, false);
    }
    else
        Base_1404A70D0(self, command);
}
