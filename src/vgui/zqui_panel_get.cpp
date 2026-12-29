// @decomp-ltcg
#include "tier0/platform.h"

#include <string.h>
#include <intrin.h>

namespace
{

struct Color { byte r,g,b,a; };
struct KeyValues
{
    byte pad[24];
    union
    {
        int value;
        Color color;
    };
    byte gap[12];
    byte type;
};
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void SetBool(KeyValues* keys, const char* name, bool number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number ? 1 : 0;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, int number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, const char* text)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
        SetString_140474FD0(key, text);
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, Color color)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->type = 6;
        reinterpret_cast<byte*>(&key->value)[0] = reinterpret_cast<byte*>(&color)[0];
        reinterpret_cast<byte*>(&key->value)[1] = reinterpret_cast<byte*>(&color)[1];
        reinterpret_cast<byte*>(&key->value)[2] = reinterpret_cast<byte*>(&color)[2];
        reinterpret_cast<byte*>(&key->value)[3] = reinterpret_cast<byte*>(&color)[3];
    }
}
struct Screen
{
    struct Table
    {
        void* slots[53];
        void (*Size)(Screen*, int&, int&);
    }* methods;
};
extern "C" Screen* screen_14D40B3B0;
struct Panels
{
    struct Table
    {
        void* pad[3];
        void (*Pos)(Panels*, void*, int&, int&);
        void* gap[8];
        void (*Size)(Panels*, void*, int&, int&);
        void* pad2[5];
        int (*Z)(Panels*, void*);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* pad[15];
        void* slot;
        int (*Scale)(Manager*, int, int);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Manager* manager_14D40B3A8;

struct Tip
{
    struct Table
    {
        void* slots[2];
        const char* (*Get)(Tip*);
    }* methods;
};
struct Symbol
{
    byte pad[8];
    u16 pool, offset;
};
extern "C" Symbol* symbols_141F0A878;
extern "C" char** pools_141F0A8B0;
struct Override
{
    const char* name;
    void* data;
    Color color;
    u16 symbol;
    bool active;
};
struct Text
{
    char* data;
    s64 capacity, grow, length;
};
extern "C" void Grow_1401C8320(Text*, s64);
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* gap[21];
        int (*Tab)(Panel*);
        void* gap2[2];
        const char* (*Name)(Panel*);
        int (*Scheme)(Panel*);
        bool (*Proportional)(Panel*);
        void* gap3[11];
        bool (*Visible)(Panel*);
        void* gap4[23];
        bool (*Enabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Tip* tooltip;
    byte gap[0x28];
    Text field;
    byte gap2[0x30];
    Override* overrides;
    size_t capacity, grow;
    int count;
    byte gap3[0x1c];
    u16 flags;
    byte corner : 4;
    byte gap4[5];
    byte resize : 4;
    byte gap5[15];
    const char* sibling;
    byte siblingCorner, pinCorner;
    byte gap6[0x116];
    byte rounded;
    FORCEINLINE void Scale(int& value)
    {
        auto manager = manager_14D40B3A8;
        value = manager->methods->Scale(manager, methods->Scheme(this), value);
    }
};
}

// @decomp va=0x1404CBD80 symbol=Panel_GetSettings_1404CBD80 status=cleaned name=vgui::Panel::GetSettings subsys=vgui_and_input
extern "C" void Panel_GetSettings_1404CBD80(Panel* self, KeyValues* keys)
{
    Set(keys, "ControlName", self->methods->Name(self));
    auto& field = self->field;
    if (!field.length)
    {
        field.length = 1;
        _ReadWriteBarrier();
        if (field.capacity < 1)
        {
            Grow_1401C8320(&field, 1 - field.capacity);
            if (field.capacity < 1)
                field.length = field.capacity;
        }
        *field.data = 0;
    }
    Set(keys, "fieldName", field.data);
    int sw, sh, x, y, w, h;
    screen_14D40B3B0->methods->Size(screen_14D40B3B0, sw, sh);
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, self->methods->Handle(self), x, y);
    if (self->methods->Proportional(self))
    {
        self->Scale(x);
        self->Scale(y);
    }
    if (self->flags & 4)
    {
        char buffer[32];
        x = sw - x;
        Format_14047CBE0(buffer, sizeof(buffer), "r%d", x);
        Set(keys, "xpos", buffer);
    }
    else if (self->flags & 8)
    {
        char buffer[32];
        x = x + sw / 2;
        Format_14047CBE0(buffer, sizeof(buffer), "c%d", x);
        Set(keys, "xpos", buffer);
    }
    else if (self->flags & 512)
    {
        char buffer[32];
        x = x / sw;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", x);
        Set(keys, "xpos", buffer);
    }
    else
        Set(keys, "xpos", x);
    if (self->flags & 16)
    {
        char buffer[32];
        y = sh - y;
        Format_14047CBE0(buffer, sizeof(buffer), "r%d", y);
        Set(keys, "ypos", buffer);
    }
    else if (self->flags & 32)
    {
        char buffer[32];
        y = y + sh / 2;
        Format_14047CBE0(buffer, sizeof(buffer), "c%d", y);
        Set(keys, "ypos", buffer);
    }
    else if (self->flags & 1024)
    {
        char buffer[32];
        y = y / sh;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", y);
        Set(keys, "ypos", buffer);
    }
    else
        Set(keys, "ypos", y);
    if (self->tooltip && strlen(self->tooltip->methods->Get(self->tooltip)))
        Set(keys, "tooltiptext", self->tooltip->methods->Get(self->tooltip));
    panels = panels_14D40B358;
    panels->methods->Size(panels, self->methods->Handle(self), w, h);
    if (self->methods->Proportional(self))
    {
        self->Scale(w);
        self->Scale(h);
    }
    panels = panels_14D40B358;
    int z = panels->methods->Z(panels, self->methods->Handle(self));
    if (z)
        Set(keys, "zpos", z);
    if (self->flags & 64)
    {
        char buffer[32];
        w = sw - w;
        Format_14047CBE0(buffer, sizeof(buffer), "f%d", w);
        Set(keys, "wide", buffer);
    }
    else if (self->flags & 2048)
    {
        char buffer[32];
        w = w / sw;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", w);
        Set(keys, "wide", buffer);
    }
    else
        Set(keys, "wide", w);
    if (self->flags & 4096)
    {
        char buffer[32];
        h = h / sh;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", h);
        Set(keys, "tall", buffer);
    }
    else
        Set(keys, "tall", h);
    Set(keys, "AutoResize", self->resize);
    Set(keys, "PinCorner", self->corner);
    Set(keys, "RoundedCorners", self->rounded);
    Set(keys, "pin_to_sibling", self->sibling);
    Set(keys, "pin_corner_to_sibling", self->pinCorner);
    Set(keys, "pin_to_sibling_corner", self->siblingCorner);
    SetBool(keys, "visible", self->methods->Visible(self));
    SetBool(keys, "enabled", self->methods->Enabled(self));
    Set(keys, "tabPosition", self->methods->Tab(self));
    for (int i = 0; i < self->count; ++i)
    {
        auto& item = self->overrides[i];
        if (!item.active)
            continue;
        if (item.symbol != 0xffff)
        {
            auto& sym = symbols_141F0A878[item.symbol];
            Set(keys, item.name, pools_141F0A8B0[sym.pool] + sym.offset + 18);
        }
        else
            Set(keys, item.name, item.color);
    }
}
