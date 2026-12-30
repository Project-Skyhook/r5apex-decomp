#include "tier0/platform.h"

namespace
{
struct MenuItem
{
    struct Methods
    {
        void* pad00[63];
        bool (*Enabled)(MenuItem*);
        void* pad200[183];
        u32* (*DisabledLight)(MenuItem*, u32*);
        u32* (*DisabledDark)(MenuItem*, u32*);
        void* pad7C8[61];
        u32* (*Foreground)(MenuItem*, u32*);
    }* methods;
    byte pad08[0xdc];
    u32 color;
    byte padE8[0x391];
    bool checked;
};
struct CheckImage
{
    struct Methods
    {
        void* pad00[23];
        void (*SetBackground)(CheckImage*, u32);
        void* padC0[2];
        void (*SetColor)(CheckImage*, u32);
        void* padD8[3];
        void (*DrawChar)(CheckImage*, int, int, int);
        void* padF8[8];
        u32 (*Background)(CheckImage*);
    }* methods;
    byte pad08[0x3b8];
    MenuItem* owner;
};
}

// @decomp va=0x1404bc410 symbol=MenuItemCheckImage_Paint status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItemCheckImage_Paint(CheckImage* self)
{
    auto methods = self->methods;
    methods->SetBackground(self, methods->Background(self));
    self->methods->SetColor(self, self->owner->color);
    self->methods->DrawChar(self, 0, 0, 'g');
    auto owner = self->owner;
    if (!owner->checked)
        return;
    u32 color;
    if (owner->methods->Enabled(owner))
    {
        owner = self->owner;
        methods = self->methods;
        methods->SetColor(self, *owner->methods->Foreground(owner, &color));
        self->methods->DrawChar(self, 0, 2, 'a');
    }
    else if (!self->owner->methods->Enabled(self->owner))
    {
        owner = self->owner;
        methods = self->methods;
        methods->SetColor(self, *owner->methods->DisabledLight(owner, &color));
        self->methods->DrawChar(self, 1, 3, 'a');
        owner = self->owner;
        methods = self->methods;
        methods->SetColor(self, *owner->methods->DisabledDark(owner, &color));
        self->methods->DrawChar(self, 0, 2, 'a');
    }
}
