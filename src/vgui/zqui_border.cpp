// Source Engine vgui: vgui::Border::ApplySchemeSettings implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};


struct Scheme;
struct Border
{
    struct Methods
    {
        void* slots[4];
        void (*SetInset)(Border*, int, int, int, int);
        void (*GetInset)(Border*, int&, int&, int&, int&);
    }* methods;
    byte reserved[0x58];
    int backgroundType;
};
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void SetSide_14051A920(Border*, int, KeyValues*, Scheme*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}



// @decomp va=0x14051a740 symbol=Border_ApplyScheme_14051A740 status=cleaned name=vgui::Border::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Border_ApplyScheme_14051A740(Border* self, Scheme* scheme, KeyValues* settings)
{
    const char* inset = GetString_140474AE0(settings, "inset", "0 0 0 0");
    int left, top, right, bottom;
    self->methods->GetInset(self, left, top, right, bottom);
    Scan_1401DBD60(inset, "%d %d %d %d", &left, &top, &right, &bottom);
    self->methods->SetInset(self, left, top, right, bottom);
    SetSide_14051A920(self, 0, FindKey_1404744E0(settings, "Left", false), scheme);
    SetSide_14051A920(self, 1, FindKey_1404744E0(settings, "Top", false), scheme);
    SetSide_14051A920(self, 2, FindKey_1404744E0(settings, "Right", false), scheme);
    SetSide_14051A920(self, 3, FindKey_1404744E0(settings, "Bottom", false), scheme);
    KeyValues* value = FindKey_1404744E0(settings, "backgroundtype", false);
    self->backgroundType = value ? ReadInt(value) : 0;
}
