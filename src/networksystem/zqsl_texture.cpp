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

extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

static FORCEINLINE int GetInt(KeyValues* settings, const char* key)
{
    KeyValues* value = FindKey_1404744E0(settings, key, false);
    return value ? ReadInt(value) : 0;
}

static FORCEINLINE void SetInt(KeyValues* settings, const char* key, int number)
{
    if (KeyValues* value = FindKey_1404744E0(settings, key, true))
    {
        value->value.integer = number;
        value->type = 2;
    }
}

static FORCEINLINE void CopyString(KeyValues* dest, KeyValues* source, const char* key)
{
    const char* text = GetString_140474AE0(source, key, "");
    if (KeyValues* value = FindKey_1404744E0(dest, key, true))
        SetString_140474FD0(value, text);
}
}

// @decomp va=0x1402cc810 symbol=UpdateTextureStats_1402CC810 status=cleaned name=UpdateTextureStats subsys=network
extern "C" DECOMP_NOINLINE bool UpdateTextureStats_1402CC810(void*, KeyValues* dest, KeyValues* source)
{
    bool changed = false;
    if (GetInt(dest, "BindsFrame") != GetInt(source, "BindsFrame"))
    {
        SetInt(dest, "BindsFrame", GetInt(source, "BindsFrame"));
        changed = true;
    }
    if (GetInt(dest, "BindsMax") != GetInt(source, "BindsMax"))
    {
        SetInt(dest, "BindsMax", GetInt(source, "BindsMax"));
        changed = true;
    }
    if (GetInt(dest, "Size") != GetInt(source, "Size") ||
        GetInt(dest, "Width") != GetInt(source, "Width") ||
        GetInt(dest, "Height") != GetInt(source, "Height") ||
        Compare_140466D30(GetString_140474AE0(dest, "Format", ""), GetString_140474AE0(source, "Format", "")) ||
        Compare_140466D30(GetString_140474AE0(dest, "Path", ""), GetString_140474AE0(source, "Path", "")) ||
        Compare_140466D30(GetString_140474AE0(dest, "TexGroup", ""), GetString_140474AE0(source, "TexGroup", "")))
    {
        SetInt(dest, "Size", GetInt(source, "Size"));
        SetInt(dest, "Width", GetInt(source, "Width"));
        SetInt(dest, "Height", GetInt(source, "Height"));
        CopyString(dest, source, "Format");
        CopyString(dest, source, "Path");
        CopyString(dest, source, "TexGroup");
        changed = true;
    }
    return changed;
}
