#include "tier0/platform.h"
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* obj, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Slider
{
    void** methods;
    byte pad[0x310 - 8];
    bool inverted;
    byte gap[15];
    float value, step;
};
struct User { byte pad[0x34c]; int active; };
extern "C" Object* Surface_14D40B3B0;
extern "C" Object* System_14D40B350;
extern "C" void* Context_14D4108C0;
extern "C" bool Pending_14D410873;
extern "C" User* g_User_14D4DCFE8;
extern "C" void PanelKey_1404C72B0(Slider*, int);
extern "C" void SetSliderValue_14094DD90(Slider*, float, bool);

static FORCEINLINE int Controller(int key, int offset)
{
    if (unsigned(offset) <= 193)
    {
        if (unsigned(offset) <= 127) return offset / 32;
        if (key >= 243 && key <= 258) return (key - 243) / 4;
        if (key >= 259 && key <= 306) return (key - 259) / 12;
    }
    return 0;
}
static FORCEINLINE int Normalize(int key, int offset)
{
    if (unsigned(offset) <= 127) return offset % 32 + 115;
    if (key >= 243 && key <= 258) return (key - 243) % 4 + 243;
    if (key >= 259 && key <= 306) return (key - 259) % 12 + 259;
    return key;
}
static FORCEINLINE void BeginNavigation(int offset)
{
    if (unsigned(offset) > 193 && !Context_14D4108C0)
    {
        Context_14D4108C0 = Call<0x40, void*>(System_14D40B350);
        Call<0x58, void>(System_14D40B350, Context_14D4108C0, nullptr);
        Call<0x228, void>(Surface_14D40B3B0, true);
    }
}
}

// @decomp va=0x14094f160 symbol=SliderKey_14094F160 status=cleaned name=HudSlider::OnKeyCodePressed subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderKey_14094F160(Slider* self, int key)
{
    int offset = key - 115;
    int index = Controller(key, offset);
    int code = Normalize(key, offset);
    if (index != g_User_14D4DCFE8->active || index < 0)
        return;
    switch (code)
    {
    case 88: case 243:
        Call<0x5b8, void>(self);
        BeginNavigation(offset);
        Pending_14D410873 = true;
        Call<0x338, void>(Surface_14D40B3B0, "Menu.Focus");
        break;
    case 90: case 245:
        Call<0x5c0, void>(self);
        BeginNavigation(offset);
        Pending_14D410873 = true;
        Call<0x338, void>(Surface_14D40B3B0, "Menu.Focus");
        break;
    case 91: case 244: case 265:
        BeginNavigation(offset);
        {
            auto methods = self->methods;
            Pending_14D410873 = true;
            if (reinterpret_cast<bool (*)(Slider*)>(methods[0x1f8 / 8])(self))
            {
                if (!self->inverted)
                    SetSliderValue_14094DD90(self, self->value + self->step, false);
                else
                    SetSliderValue_14094DD90(self, self->value - self->step, false);
            }
        }
        break;
    case 89: case 246: case 266:
        BeginNavigation(offset);
        {
            auto methods = self->methods;
            Pending_14D410873 = true;
            if (reinterpret_cast<bool (*)(Slider*)>(methods[0x1f8 / 8])(self))
            {
                if (!self->inverted)
                    SetSliderValue_14094DD90(self, self->value - self->step, false);
                else
                    SetSliderValue_14094DD90(self, self->value + self->step, false);
            }
        }
        break;
    default:
        PanelKey_1404C72B0(self, key);
        break;
    }
}
