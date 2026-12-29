// Server world: parses KeyValues properties (such as color/color2) for CGameText.
// @decomp-ltcg
#include "tier0/platform.h"

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" int ToInt_1411ADD80(const char*);

static DECOMP_NOINLINE void StringToInt4_14047D7F0(int* values, int, const char* input)
{
    char text[128];
    CopyText_1411BD6D0(text, input, sizeof(text));
    text[127] = 0;
    char* cursor = text;
    char* start = text;
    ptrdiff_t i;
    for (i = 0; i < 4; ++i)
    {
        values[i] = ToInt_1411ADD80(start);
        while (*cursor && *cursor != ' ')
            ++cursor;
        if (!*cursor)
            break;
        start = ++cursor;
    }
    for (++i; i < 4; ++i)
        values[i] = 0;
}
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" bool BaseKey_140B5B2E0(byte*, const char*, const char*);

// @decomp va=0x140d69690 symbol=GameTextKey_140D69690 status=cleaned name=CGameText::vfunc_27 subsys=server_and_world
extern "C" bool GameTextKey_140D69690(byte* self, const char* key, const char* value)
{
    int rgba[4];
    if (!Compare_140466D30(key, "color"))
    {
        StringToInt4_14047D7F0(rgba, 4, value);
        for (int i = 0; i < 4; ++i)
            self[0xb44 + i] = byte(rgba[i]);
        return true;
    }
    if (!Compare_140466D30(key, "color2"))
    {
        StringToInt4_14047D7F0(rgba, 4, value);
        for (int i = 0; i < 4; ++i)
            self[0xb48 + i] = byte(rgba[i]);
        return true;
    }
    return BaseKey_140B5B2E0(self, key, value);
}
