#include <string.h>
#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[23];
        const char* (*Name)(Panel*);
    }* methods;
};
struct VGui {
    struct Methods {
        void* slots[19];
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct Command {
    int type;
    u16 event;
    byte pad[10];
    s64 target;
};
struct Animation {
    s64 target;
    u16 event;
    byte pad[62];
};
template<class T> struct Vector {
    T* data;
    byte pad[16];
    int count;
    FORCEINLINE void Remove(int index)
    {
        ptrdiff_t remaining = count - index - 1;
        if (remaining > 0)
            memmove(&data[index], &data[index + 1], remaining * sizeof(T));
        --count;
    }
};
struct Controller {
    byte pad[0x2a0];
    Vector<Animation> animations;
    Vector<Command> commands;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" Panel* FindChild_1404C4D30(Panel*, const char*, bool);
struct PanelSystem {
    struct Methods {
        void* slots[33];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE Panel* Find(Panel* menu, const char* name)
{
    for (int i = 0; i < Count(menu); ++i)
    {
        Panel* child = Child(menu, i);
        if (child)
        {
            if (!Compare_140466D30(child->methods->Name(child), name))
                return child;
            if (auto nested = FindChild_1404C4D30(child, name, true))
                return nested;
        }
    }
    return nullptr;
}
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

// @decomp va=0x1404879a0 symbol=Animation_Cancel_1404879A0 status=cleaned name=vgui::AnimationController::StopAnimationSequence subsys=vgui_and_input
extern "C" void Animation_Cancel_1404879A0(Controller* self, u16 event, Panel* owner)
{
    for (int i = 0; i < self->commands.count; ++i)
    {
        auto& command = self->commands.data[i];
        if (command.event == event && (!owner || Resolve(command.target) == owner))
        {
            self->commands.Remove(i);
            --i;
        }
    }
    for (int i = 0; i < self->animations.count; ++i)
    {
        auto& animation = self->animations.data[i];
        if (animation.event != event)
            continue;
        if (owner)
        {
            auto panel = Resolve(animation.target);
            if (!panel || Find(owner, panel->methods->Name(panel)) != panel)
                continue;
        }
        self->animations.Remove(i);
        --i;
    }
}
