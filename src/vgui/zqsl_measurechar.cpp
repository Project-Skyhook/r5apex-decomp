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

struct ConVar { byte reserved[0x58]; const char* value; };
extern "C"
{
    extern int g_Count_1641E62D8;
    extern byte g_CommandLine_141F07600[];
    extern bool g_Ready_167208B0D;
    extern int g_Flags_141F0C338;
    extern ConVar* g_Language_141F0C348;
    extern u16 (*g_Lookup_14D410AB8)(const char*, const char*);
    void Measure_140543A70(void*, int, int, int, int*, int*, const char*);
}

static FORCEINLINE int Encode(u32 c, char* text)
{
    if (c <= 0x7f)
    {
        text[0] = char(c);
        return 1;
    }
    if (c <= 0x7ff)
    {
        text[0] = char(0xc0 | (c >> 6));
        text[1] = char(0x80 | (c & 63));
        return 2;
    }
    if (c <= 0xffff)
    {
        text[0] = char(0xe0 | (c >> 12));
        text[1] = char(0x80 | ((c >> 6) & 63));
        text[2] = char(0x80 | (c & 63));
        return 3;
    }
    text[0] = char(0xf0 | (c >> 18));
    text[1] = char(0x80 | ((c >> 12) & 63));
    text[2] = char(0x80 | ((c >> 6) & 63));
    text[3] = char(0x80 | (c & 63));
    return 4;
}
}

// @decomp va=0x1405433b0 symbol=MeasureCharacter_1405433B0 status=cleaned name=CMatSystemSurface__GetCharABCwide subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MeasureCharacter_1405433B0(void* self, int index, int c, int* a, int* b, int* right)
{
    void* command = g_CommandLine_141F07600;
    if (!g_Ready_167208B0D)
        command = nullptr;
    if (Call<0x58, int>(command, "-tools"))
    {
        if (void* face = g_Fonts_1641E62C0[index].Find(c))
            Call<0x28>(face, c, a, b, right);
        else
        {
            *right = 0;
            *a = 0;
            *b = g_Fonts_1641E62C0[index].width;
        }
    }
    else
    {
        int handle = index >= g_Count_1641E62D8 ? 0 : g_Fonts_1641E62C0[index].handle;
        char text[8];
        text[Encode(c, text)] = 0;
        const char* language;
        if (g_Flags_141F0C338 & 0x1000)
            language = "FCVAR_NEVER_AS_STRING";
        else
            language = g_Language_141F0C348->value ? g_Language_141F0C348->value : "";
        u16 id = g_Lookup_14D410AB8(language, language);
        int width, height;
        Measure_140543A70(self, id, handle, 0, &width, &height, text);
        *a = 0;
        *b = int(MathFunction_1412009E0(float(width)));
        *right = 0;
    }
}
