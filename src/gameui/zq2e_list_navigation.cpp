#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(reinterpret_cast<void**>(self->methods)[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" int Normalize_1402298B0(int);
extern "C" int Navigation_14D410874;
struct List
{
    void** methods;
    byte pad[0x2e8 - 8];
    void** items;
    byte gap[16];
    int count;
    byte data[0x8c];
    void* selected;
    byte reserved[0x24];
    unsigned flags;
    byte spare[3];
    bool wrap;

    FORCEINLINE bool Select(u16 index, int direction)
    {
        return Call<0x868, bool>(this, index, direction, true, true, false);
    }
    FORCEINLINE u16 CurrentIndex()
    {
        u16 index = 0;
        for (int i = 0; i < count; ++i)
        {
            if (selected == items[i])
            {
                index = u16(i);
                break;
            }
        }
        return index;
    }
};
extern "C" List* Next_1404D3A90(List*);
extern "C" List* Previous_1404D3930(List*);
extern "C" void BaseKey_1404C72B0(List*, int);
extern "C" int FirstVisible_140943590(List*, bool);
extern "C" int LastVisible_140943710(List*, bool);
}

// @decomp va=0x140941360 symbol=ListNavigation_140941360 status=cleaned name=PanelList::OnKeyCodePressed subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ListNavigation_140941360(List* self, int key)
{
    bool handled = false;
    switch (Normalize_1402298B0(_mm_cvtsi128_si32(_mm_cvtsi32_si128(key))))
    {
    case 90: case 245: case 261: case 267:
        if (Navigation_14D410874)
            return;
        if (self->flags & 1)
        {
            if (!self->selected)
            {
                if (self->count > 0)
                {
                    handled = self->Select(0, 1);
                    Navigation_14D410874 = 1;
                }
            }
            else
            {
                if (self->selected == self->items[self->count - 1])
                {
                    if (Next_1404D3A90(self))
                        BaseKey_1404C72B0(self, key);
                    else if (self->wrap)
                    {
                        self->Select(0, 1);
                        Navigation_14D410874 = 1;
                    }
                }
                else
                {
                    handled = self->Select(self->CurrentIndex() + 1, 1);
                    Navigation_14D410874 = 1;
                }
                Call<0x8d8, void>(self);
            }
        }
        else
        {
            if (self->flags & 2)
            {
                int index = LastVisible_140943710(self, true);
                if (u16(self->count) - 1 > index)
                {
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Focus");
                    Call<0x878, void>(self, index + 1);
                    Call<0x8d0, void>(self);
                    Call<0x8d8, void>(self);
                }
                else
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Deny");
            }
            return;
        }
        if (!handled)
            BaseKey_1404C72B0(self, key);
        return;
    case 88: case 243: case 262: case 268:
        if (Navigation_14D410874)
            return;
        if (self->flags & 1)
        {
            if (!self->selected)
            {
                if (self->count > 0)
                {
                    handled = self->Select(self->count - 1, 0);
                    Navigation_14D410874 = 1;
                }
            }
            else
            {
                if (self->selected == self->items[0])
                {
                    if (Previous_1404D3930(self))
                        BaseKey_1404C72B0(self, key);
                    else if (self->wrap)
                    {
                        self->Select(self->count - 1, 0);
                        Navigation_14D410874 = 1;
                    }
                }
                else
                {
                    handled = self->Select(self->CurrentIndex() - 1, 0);
                    Navigation_14D410874 = 1;
                }
                Call<0x8d8, void>(self);
            }
        }
        else
        {
            if (self->flags & 2)
            {
                int index = FirstVisible_140943590(self, true);
                if (index != 0)
                {
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Focus");
                    Call<0x878, void>(self, index - 1);
                    Call<0x8d0, void>(self);
                    Call<0x8d8, void>(self);
                }
                else
                    Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Deny");
            }
            return;
        }
        if (!handled)
            BaseKey_1404C72B0(self, key);
        return;
    }
    if (!handled)
        BaseKey_1404C72B0(self, key);
}
