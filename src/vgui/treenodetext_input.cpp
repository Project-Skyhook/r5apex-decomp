// vgui::TreeNodeText keyboard and mouse input handlers
#include "tier0/platform.h"

namespace NodeEditing
{
struct Object { void** methods; };
struct Text : Object
{
    byte panel[0x764];
    bool editing;
    byte data[35];
    bool editable;
    bool selected;
    bool pending;
    bool pressed;
    int timestamp;
    int index;
    Object* tree;
};
extern Object pool_141F105C0;
extern Object* __restrict handles_14D40B3C0;
extern Object* system_14D40B370;
extern Object* input_14D40B3B8;
extern void* NewMessage_140472FB0(void*, const char*, const char*, int);
extern void Send_1404C4FB0(Text*, void*);
extern void EndEdit_140504310(Text*, bool);
extern void BeginEdit_140504240(Text*);
extern void OnKey_1404F6560(Text*, int);
extern void OnRelease_1404F6310(Text*, int);
extern void OnPress_1404F6120(Text*, int);
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}

static FORCEINLINE void Forward(Text* self, const char* name, int code)
{
    auto mem = Call<1, void*>(&pool_141F105C0, 0x50);
    void* message = mem ? NewMessage_140472FB0(mem, name, "code", code) : nullptr;
    Send_1404C4FB0(self, message);
}
}
using namespace NodeEditing;

// @decomp va=0x140503dd0 symbol=TreeNodeText_KeyTyped status=cleaned name=vgui::TreeNodeText::vfunc_129 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNodeText_KeyTyped(Text* self, int code)
{
    if (self->editing)
    {
        if (code == 64)
            return EndEdit_140504310(self, false);
        if (code == 70)
            return EndEdit_140504310(self, true);
        return OnKey_1404F6560(self, code);
    }
    if (code == 64 && self->editable)
        return BeginEdit_140504240(self);
    Forward(self, "KeyCodeTyped", code);
}

// @decomp va=0x140503f30 symbol=TreeNodeText_MouseReleased status=cleaned name=vgui::TreeNodeText::vfunc_112 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNodeText_MouseReleased(Text* self, int code)
{
    if (self->editing)
        return OnRelease_1404F6310(self, code);
    if (self->pressed && !Call<175, bool>(self))
    {
        auto system = system_14D40B370;
        self->pending = true;
        self->pressed = false;
        int timestamp = Call<6, int>(system);
        auto handles = handles_14D40B3C0;
        auto methods = handles->methods;
        self->timestamp = timestamp;
        using Register = void (*)(Object*, void*, int);
        reinterpret_cast<Register>(methods[21])(handles, Call<0, void*>(self), 0);
    }
    else
        self->pressed = false;
    Forward(self, "MouseReleased", code);
}

// @decomp va=0x140504010 symbol=TreeNodeText_MousePressed status=cleaned name=vgui::TreeNodeText::vfunc_110 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNodeText_MousePressed(Text* self, int code)
{
    if (self->editing)
        return OnPress_1404F6120(self, code);
    bool shift = Call<18, bool>(input_14D40B3B8, 79) || Call<18, bool>(input_14D40B3B8, 80);
    bool ctrl = Call<18, bool>(input_14D40B3B8, 83) || Call<18, bool>(input_14D40B3B8, 84);
    bool active = Call<282, bool>(self->tree, self->index);
    if (code == 108 && !shift && !ctrl && !self->selected && !self->pending &&
        self->editable && active && Call<244, bool>(self) && !Call<175, bool>(self))
        self->pressed = true;
    self->selected = false;
    Forward(self, "MousePressed", code);
}
