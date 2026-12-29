// vgui::TextTooltip text assignment, show, update, and positioning helpers
#include "tier0/platform.h"

namespace TooltipControl
{
struct Object
{
    void** methods;
};
struct Tooltip
{
    void** methods;
    void* owner;
    const char* text;
    byte state[24];
    int deadline;
    int delay;
    byte flags;
    byte pad[7];
};
extern Object* handles_14D40B3C0;
extern Object* panels_14D40B358;
extern s64 handle_1417387A8;
extern const char module_167F4FAF0[];
extern Object* input_14D40B3B8;
extern Object* surface_14D40B3B0;
extern Object* system_14D40B370;
extern void SetText_140501EE0(Tooltip*, const char*);
extern void Configure_1404C82D0(Object*, bool, bool);
extern void Position_1404C37E0(Object*, int, int);

template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}

static FORCEINLINE Object* GetTooltip()
{
    using Resolve = void* (*)(Object*, s64);
    using Find = Object* (*)(Object*, void*, const char*);
    if (handle_1417387A8 != -1)
    {
        auto id = reinterpret_cast<Resolve>(handles_14D40B3C0->methods[19])(handles_14D40B3C0, handle_1417387A8);
        if (id)
            return reinterpret_cast<Find>(panels_14D40B358->methods[78])(panels_14D40B358, id, module_167F4FAF0);
    }
    return nullptr;
}
}
using namespace TooltipControl;

// @decomp va=0x140502b10 symbol=TextTooltip_SetText status=cleaned name=vgui::TextTooltip::vfunc_1 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextTooltip_SetText(Tooltip* self, const char* text)
{
    SetText_140501EE0(self, text);
    if (GetTooltip() && self->owner == Call<46, void*>(GetTooltip()))
        Call<239, void>(GetTooltip(), self->text);
}

// @decomp va=0x140502c30 symbol=TextTooltip_Show status=cleaned name=vgui::TextTooltip::vfunc_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextTooltip_Show(Tooltip* self, Object* owner)
{
    if (GetTooltip())
    {
        void* oldOwner = Call<46, void*>(GetTooltip());
        self->flags = (self->flags & ~4) | (((self->flags & 4) || oldOwner != owner) ? 4 : 0);
        Call<239, void>(GetTooltip(), self->text);
        Call<49, void>(GetTooltip(), owner);
        if (Call<243, int>(GetTooltip()) <= 0)
        {
            self->flags &= ~1;
            return;
        }
    }
    self->flags |= 1;
    reinterpret_cast<void (*)(Tooltip*)>(self->methods[5])(self);
}

// @decomp va=0x140502e20 symbol=TextTooltip_Update status=cleaned name=vgui::TextTooltip::vfunc_5 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextTooltip_Update(Tooltip* self)
{
    if (!(self->flags & 1) || self->deadline > Call<6, int>(system_14D40B370) ||
        !(self->flags & 4) || !GetTooltip())
        return;
    self->flags &= ~4;
    Call<38, void>(GetTooltip(), true);
    Configure_1404C82D0(GetTooltip(), false, true);
    Call<143, void>(GetTooltip(), false);
    Call<142, void>(GetTooltip(), false);
    Object* window = GetTooltip();
    Object* surface = surface_14D40B3B0;
    using Popup = void (*)(Object*, void*, bool);
    auto methods = surface->methods;
    reinterpret_cast<Popup>(methods[112])(surface, Call<0, void*>(window), true);
    int x, y;
    Call<8, void>(input_14D40B3B8, &x, &y);
    reinterpret_cast<void (*)(Tooltip*)>(self->methods[7])(self);
    Object* tip = GetTooltip();
    reinterpret_cast<void (*)(Tooltip*, Object*)>(self->methods[6])(self, tip);
}

// @decomp va=0x140501fa0 symbol=TextTooltip_Position status=cleaned name=vgui::TextTooltip::vfunc_6 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextTooltip_Position(Tooltip*, Object* tip)
{
    int height, y, screenHeight;
    struct { int screenWidth, width, x; } horizontal;
    Object* panels = panels_14D40B358;
    void** methods = panels->methods;
    using Size = void (*)(Object*, void*, int*, int*);
    reinterpret_cast<Size>(methods[12])(panels, Call<0, void*>(tip), &horizontal.width, &height);
    Call<8, void>(input_14D40B3B8, &horizontal.x, &y);
    Call<53, void>(surface_14D40B3B0, &horizontal.screenWidth, &screenHeight);
    int targetX = horizontal.x, targetY = y;
    if (horizontal.screenWidth - horizontal.width > horizontal.x)
    {
        y += 20;
        targetY = y;
        if (screenHeight - height <= y)
        {
            Position_1404C37E0(tip, horizontal.x, y - height - 20);
            return;
        }
    }
    else
    {
        if (screenHeight - height <= y)
            targetY = y - height - 20;
        targetX = horizontal.x - horizontal.width;
    }
    Position_1404C37E0(tip, targetX, targetY);
}
