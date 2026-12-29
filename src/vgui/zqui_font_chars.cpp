#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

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

static FORCEINLINE int Get(KeyValues* keys, const char* name, int fallback = 0)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : fallback;
}


struct Text
{
    char* data;
    s64 capacity, grow, length;
};
struct Font
{
    byte flags;
    bool common, upper, lower, numbers, punctuation, extended, asian, skipAsian, russian;
    Text name;
    Text explicitChars;
};
struct List
{
    Font* entries;
    s64 capacity, grow;
    int count;
};
struct Scheme
{
    byte pad[0x100];
    List fonts;
};
extern "C" int Append_14052D170(List*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Grow_1401C8320(Text*, s64);
extern "C" void Assign_14047FA30(Text*, const char*, size_t);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
static FORCEINLINE void Set(Text& text, const char* name)
{
    Assign_14047FA30(&text, name, name ? strlen(name) + 1 : 0);
}
}

// @decomp va=0x140527310 symbol=Scheme_FontChars_140527310 status=cleaned name=vgui::Scheme::LoadFontCharacters subsys=vgui_and_input
extern "C" void Scheme_FontChars_140527310(Scheme* self, const char* name, KeyValues* keys)
{
    int i;
    for (i = self->fonts.count - 1; i >= 0; --i)
    {
        auto& field = self->fonts.entries[i].name;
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
        if (!Compare_140466D30(field.data, name))
            break;
    }
    if (i == -1)
        i = Append_14052D170(&self->fonts);
    Set(self->fonts.entries[i].name, name);
    self->fonts.entries[i].common = Get(keys, "commonchars") != 0;
    self->fonts.entries[i].upper = Get(keys, "uppercase") != 0;
    self->fonts.entries[i].lower = Get(keys, "lowercase") != 0;
    self->fonts.entries[i].numbers = Get(keys, "numbers") != 0;
    self->fonts.entries[i].punctuation = Get(keys, "punctuation") != 0;
    self->fonts.entries[i].extended = Get(keys, "extendedchars") != 0;
    self->fonts.entries[i].asian = Get(keys, "asianchars") != 0;
    self->fonts.entries[i].skipAsian = Get(keys, "skipifasian", 1) != 0;
    auto& chars = self->fonts.entries[i].explicitChars;
    auto text = GetString_140474AE0(keys, "explicit", "");
    auto output = reinterpret_cast<Text*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)&chars)));
    Set(*output, text);
    self->fonts.entries[i].russian = Get(keys, "russianchars") != 0;
}
