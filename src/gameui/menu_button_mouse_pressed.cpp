#include "tier0/platform.h"

namespace {
struct Button {
    struct Methods {
        void* (*Handle)(Button*);
        void* slots1[14];
        void (*Focus)(Button*, int);
        void* slots16[23];
        bool (*Visible)(Button*);
        void* slots40[6];
        void* (*Parent)(Button*);
        void* slots47[16];
        bool (*Enabled)(Button*);
        void* slots64[6];
        bool (*Active)(Button*);
    }* methods;
    byte pad[0x458];
    unsigned flags;
    byte pad2[12];
    bool busy;
    byte pad3[0x17];
    bool bind;
    byte pad4[11];
    int mode;
    byte pad5[0x210];
    void* menu;
};
struct Input {
    struct Methods {
        void* slots[8];
        void (*Cursor)(Input*, int&, int&);
    }* methods;
};
struct Panels {
    struct Methods {
        void* slots[19];
        void (*Absolute)(Panels*, void*, int&, int&);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Input* input_14D40B3B8;
extern "C" Button* popup_14D4DCFD8;
extern "C" void CloseFlyout_14093BD40(Button*, Button*);
extern "C" void* Cast_14119FA5C(void*, int, void*, void*, int);
extern "C" byte type_1428825B0;
extern "C" byte type_14288DDB8;
extern "C" void Disabled_14093DAB0(Button*);
extern "C" bool GetSelectionPos_1409454E0(Button*, int&, int&);
extern "C" void Select_140948D70(Button*, int);
extern "C" void Press_1409499F0(Button*, int);
extern "C" int ButtonCode_RemapJoystick(int);
extern "C" bool Dispatch_140926900(Button*, int, bool);
extern "C" void Base_140499B10(Button*, int);
}

// @decomp va=0x140945050 symbol=Button_Press_140945050 status=cleaned name=MenuButton::OnMousePressed subsys=hud_and_rui
extern "C" void Button_Press_140945050(Button* self, int code)
{
    if (code == 109)
    {
        if (popup_14D4DCFD8 && popup_14D4DCFD8->methods->Visible(popup_14D4DCFD8))
        {
            auto popup = popup_14D4DCFD8;
            popup_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(popup, self);
        }
    }
    else
    {
        if (code == 108 && !self->methods->Enabled(self) &&
            !Cast_14119FA5C(self->methods->Parent(self), 0, &type_1428825B0, &type_14288DDB8, 0))
            Disabled_14093DAB0(self);
        if (self->methods->Enabled(self))
        {
            if (code == 108 && self->mode == 3)
            {
                if (!self->menu)
                {
                    int side = 2;
                    int split, height;
                    if (GetSelectionPos_1409454E0(self, split, height))
                    {
                        int& x = height;
                        int y, dx, dy;
                        input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
                        auto panels = panels_14D40B358;
                        panels->methods->Absolute(panels, self->methods->Handle(self), dx, dy);
                        if (x - dx < split)
                            side = 1;
                    }
                    if (static_cast<byte>(self->flags >> 5) & 1)
                    {
                        if (!self->busy)
                            Press_1409499F0(self, 6);
                    }
                    else
                        Select_140948D70(self, side);
                }
            }
            else if (!self->busy)
            {
                if (static_cast<byte>(self->flags >> 5) & 1)
                    Press_1409499F0(self, 6);
                else
                    Press_1409499F0(self, 1);
            }
            self->methods->Focus(self, 0);
        }
    }
    if (self->methods->Active(self) && self->bind && Dispatch_140926900(self, ButtonCode_RemapJoystick(code), true))
        return;
    Base_140499B10(self, code);
}
