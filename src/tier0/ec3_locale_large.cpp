// Source Engine tier0: LanguageFromLocale implementation.
#include "tier0/platform.h"

namespace
{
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

struct Language
{
    const char* name;
    byte data[24];
    int id;
    byte tail[12];
};
extern "C" Language g_Languages_14171BC98[];

FORCEINLINE const char* LanguageName(int id)
{
    const Language& language = g_Languages_14171BC98[id + 1];
    return language.id == id ? language.name : g_Languages_14171BC98[0].name;
}
}

// @decomp va=0x140464df0 symbol=LanguageFromLocale status=cleaned name=LanguageFromLocale subsys=engine_core
extern "C" DECOMP_NOINLINE const char* LanguageFromLocale(const char* locale)
{
    long long length = 0;
    if (!locale[length])
        return nullptr;
    do
    {
        if (++length >= 256)
            return nullptr;
    } while (locale[length]);

    if (!Compare_140466D30(locale, "zh_TW"))
        return LanguageName(9);
    if (!Compare_140466D30(locale, "zh_CN"))
        return LanguageName(7);
    if (!Compare_140466D30(locale, "en_US"))
        return LanguageName(0);
    if (!Compare_140466D30(locale, "fr_FR"))
        return LanguageName(2);
    if (!Compare_140466D30(locale, "de_DE"))
        return LanguageName(1);
    if (!Compare_140466D30(locale, "it_IT"))
        return LanguageName(3);
    if (!Compare_140466D30(locale, "ja_JP"))
        return LanguageName(13);
    if (!Compare_140466D30(locale, "ko_KR"))
        return LanguageName(4);
    if (!Compare_140466D30(locale, "pl_PL"))
        return LanguageName(15);
    if (!Compare_140466D30(locale, "pt_BR"))
        return LanguageName(14);
    if (!Compare_140466D30(locale, "ru_RU"))
        return LanguageName(11);
    if (!Compare_140466D30(locale, "es_ES"))
        return LanguageName(5);
    if (!Compare_140466D30(locale, "es_MX"))
        return LanguageName(6);
    return nullptr;
}
