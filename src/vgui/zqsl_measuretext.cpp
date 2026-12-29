#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}

struct Range { int first, last; void* font; };
struct Font
{
    Range* ranges;
    s64 capacity, grow;
    int count;
    int reserved;
    int width;
    int height;
    int handle;

    FORCEINLINE void* Find(int c)
    {
        for (int i = 0; i < count; ++i)
            if (c >= ranges[i].first && c <= ranges[i].last)
                return ranges[i].font;
        return nullptr;
    }
};
static_assert(sizeof(Font) == 48, "");
extern "C" Font* g_Fonts_1641E62C0;
extern "C" __declspec(noalias) float MathFunction_1412009E0(float);
}

// @decomp va=0x140543b60 symbol=MeasureDefaultText_140543B60 status=cleaned name=CMatSystemSurface__MeasureDefaultText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int MeasureDefaultText_140543B60(void*, const wchar_t* text)
{
    int maximum = 0;
    if (text)
    {
        Font* fonts = reinterpret_cast<Font*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)g_Fonts_1641E62C0)));
        if (fonts[1].count)
            Call<0x38>(fonts[1].ranges[0].font);
        float width = 0;
        wchar_t previous = 0;
        while (*text)
        {
            wchar_t c = *text;
            wchar_t next = text[1];

            if (c == 10)
            {
                if (g_Fonts_1641E62C0[1].count)
                    Call<0x38>(g_Fonts_1641E62C0[1].ranges[0].font);
                width = 0;
            }
            else if (c != L'&')
            {
                float advance = 0, left = 0, right;
                Font& font = g_Fonts_1641E62C0[1];
                void* face = font.Find(c);
                if (face)
                {
                    if (font.Find(previous) != face)
                        previous = 0;
                    if (font.Find(next) != face)
                        next = 0;
                    Call<0x30>(face, c, previous, next, &advance, &left, &right);
                }
                else
                {
                    left = 0;
                    advance = float(font.width);
                }
                width += advance;
                if (width > maximum)
                    maximum = int(MathFunction_1412009E0(width));
            }
            previous = c;
            text = reinterpret_cast<const wchar_t*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)(text + 1))));
        }
    }
    return maximum;
}
