#pragma once

#include "tier0/platform.h"

namespace
{
struct Input
{
    struct Methods
    {
        void* pad00[2];
        void (*SetMouseCapture)(Input*, void*);
        void* pad18[5];
        void (*GetCursorPos)(Input*, int*, int*);
        void* pad48[2];
        bool (*WasMousePressed)(Input*, int);
        void* pad60[1];
        bool (*WasMouseDoublePressed)(Input*, int);
        void* pad70[2];
        bool (*IsMouseDown)(Input*, int);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* pad00[12];
        void (*GetSize)(Panel*, void*, int*, int*);
        void* pad68[6];
        void (*GetAbsPos)(Panel*, void*, int*, int*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad00[53];
        void (*GetScreenSize)(Surface*, int*, int*);
        void* pad1B0[34];
        int (*GetFontTall)(Surface*, int);
    }* methods;
};
struct Menu
{
    struct Methods
    {
        void* (*GetVPanel)(Menu*);
        void* pad08[14];
        void (*RequestFocus)(Menu*, int);
        void* pad80[22];
        void (*SetVisible)(Menu*, bool);
        void* pad138[33];
        void (*MakePopup)(Menu*, bool, int);
        void* pad248[197];
        void (*SetItemEnabled)(Menu*, const char*, bool);
    }* methods;
};
struct RichTextMouse
{
    struct Methods
    {
        void* (*GetVPanel)(RichTextMouse*);
        void* pad08[4];
        void (*InvalidateLayout)(RichTextMouse*);
        void* pad30[9];
        void (*RequestFocus)(RichTextMouse*, int);
        void* pad80[237];
        void (*ResetSelection)(RichTextMouse*);
        void* pad7F0[33];
        bool (*GetSelectionRange)(RichTextMouse*, int*, int*);
        void (*GetCharPos)(RichTextMouse*, int, int*, int*);
        int (*CursorAt)(RichTextMouse*, int, int);
        void* pad910[3];
        void (*ShowMenu)(RichTextMouse*);
        void* pad930[4];
        void (*PrepareMenu)(RichTextMouse*);
    }* methods;
    byte pad08[0x281];
    bool selectable;
    bool contextMenuEnabled;
    byte pad28B[0x71];
    int cursor;
    bool dragging;
    byte pad301[0x3];
    int start;
    int end;
    byte pad30C[0x8];
    int font;
    byte pad318[0x78];
    Menu* menu;
};
extern "C" Input* g_pIInput_14d40b3b8;
extern "C" Panel* g_pIPanel_14d40b358;
extern "C" Surface* g_pISurface_14d40b3b0;
}
