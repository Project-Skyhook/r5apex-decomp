#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Input { byte reserved[0x980]; void* window; };
struct Layout { u16 locale; int language; byte reserved[24]; };
struct Conversion { u32 clear, set; };
extern "C"
{
    __declspec(dllimport) void* ImmGetContext(void*);
    __declspec(dllimport) int ImmGetConversionStatus(void*, u32*, u32*);
    __declspec(dllimport) int ImmReleaseContext(void*, void*);
    __declspec(dllimport) void* GetKeyboardLayout(u32);
    wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
    extern Layout g_Layouts_14171DC30[168];
    extern Conversion g_Chinese_141F0ABD0;
    extern Conversion g_Korean_141F0A980, g_KoreanEnglish_141F0AF68;
    extern Conversion g_Hiragana_141F0A970, g_FullKatakana_141F0ACA0, g_FullAlpha_141F0AAC8;
    extern Conversion g_HalfKatakana_141F0AAB8, g_HalfAlpha_141F0AF58, g_JapaneseEnglish_141F0A990;
    extern Conversion g_Traditional_141F0AAA8, g_TraditionalEnglish_141F0AC80;
}
static FORCEINLINE bool Active(Conversion& settings, u32 flags)
{
    if (flags & settings.clear)
        return false;
    return (flags & settings.set) == settings.set;
}
struct Mode
{
    wchar_t name[128];
    Conversion* conversion;
    bool active;

    FORCEINLINE void Init(const wchar_t* label, Conversion& settings, const u32& flags)
    {
        Copy_1411BC214(name, label, 128);
        conversion = &settings;
        active = Active(settings, flags);
    }
};

static FORCEINLINE const Layout* FindLayout()
{
    u16 locale = u16(reinterpret_cast<u64>(GetKeyboardLayout(0)));
    for (unsigned i = 0; i < 168; ++i)
        if (g_Layouts_14171DC30[i].locale == locale)
            return &g_Layouts_14171DC30[i];
    return nullptr;
}
}

// @decomp va=0x140520640 symbol=GetIMEConversionModes_140520640 status=cleaned name=CInputWin32__GetIMEConversionModes subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetIMEConversionModes_140520640(Input* self, Mode* modes, int capacity)
{
    if (modes)
        memset(modes, 0, capacity * sizeof(Mode));
    u32 flags = 0, sentence = 0;
    if (void* context = ImmGetContext(self->window))
    {
        ImmGetConversionStatus(context, &flags, &sentence);
        ImmReleaseContext(self->window, context);
    }
    // The current keyboard layout must be present in the supported layouts table.
    switch (FindLayout()->language)
    {
    case 1:
        if (modes)
        {
            modes[0].Init(L"#IME_Chinese", g_Traditional_141F0AAA8, flags);
            modes[1].Init(L"#IME_English", g_TraditionalEnglish_141F0AC80, flags);
        }
        return 2;
    case 2:
        if (modes)
        {
            modes[0].Init(L"#IME_Hiragana", g_Hiragana_141F0A970, flags);
            modes[1].Init(L"#IME_FullWidthKatakana", g_FullKatakana_141F0ACA0, flags);
            modes[2].Init(L"#IME_FullWidthAlphanumeric", g_FullAlpha_141F0AAC8, flags);
            modes[3].Init(L"#IME_HalfWidthKatakana", g_HalfKatakana_141F0AAB8, flags);
            modes[4].Init(L"#IME_HalfWidthAlphanumeric", g_HalfAlpha_141F0AF58, flags);
            modes[5].Init(L"#IME_English", g_JapaneseEnglish_141F0A990, flags);
        }
        return 6;
    case 3:
        if (modes)
        {
            modes[0].Init(L"#IME_Korean", g_Korean_141F0A980, flags);
            modes[1].Init(L"#IME_English", g_KoreanEnglish_141F0AF68, flags);
        }
        return 2;
    case 4:
        if (modes)
        {
            modes[0].Init(L"#IME_Chinese", g_Chinese_141F0ABD0, flags);
            modes[1].Init(L"#IME_English", g_Chinese_141F0ABD0, flags);
        }
        return 2;
    default:
        return 0;
    }
}
