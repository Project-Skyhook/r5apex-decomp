// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyValues
{
    byte prefix[3];
    byte low;
    byte pad[0x26];
    u16 high;
    KeyValues* next;
    KeyValues* child;
};
struct Scheme { byte reserved[0x50]; KeyValues* values; };
struct Surface
{
    struct Methods { void* gap[15]; void (*AddFont)(Surface*, const char*); }* methods;
};
struct Gui
{
    struct Methods { void* gap[18]; Surface* (*GetSurface)(Gui*); }* methods;
};
struct Symbols
{
    struct Methods { void* gap[4]; const char* (*Get)(Symbols*, int); }* methods;
};
extern "C" Gui g_Gui_141F0ACB0;
extern "C" Symbols g_Symbols_141F105C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void SetRange_1405248F0(Scheme*, const char*, int, int);
static FORCEINLINE void AddFont(const char* path)
{
    Surface* surface = g_Gui_141F0ACB0.methods->GetSurface(&g_Gui_141F0ACB0);
    surface->methods->AddFont(surface, path);
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareName(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x140524e40 symbol=LoadCustomFonts_140524E40 status=cleaned name=LoadCustomFonts subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LoadCustomFonts_140524E40(Scheme* self, const char* language)
{
    KeyValues* files = FindKey_1404744E0(self->values, "CustomFontFiles", true);
    if (!files)
        return;
    for (KeyValues* entry = files->child; entry; entry = entry->next)
    {
        const char* path = GetString_140474AE0(entry, nullptr, "");
        if (path && *path)
        {
            AddFont(path);
            continue;
        }
        int low = 0, high = 0;
        const char* name = nullptr;
        bool hasRange = false;
        for (KeyValues* key = entry->child; key; key = key->next)
        {
            const char* label = g_Symbols_141F105C0.methods->Get(&g_Symbols_141F105C0, key->low | (key->high << 8));
            if (!CompareName((const byte*)"font", (const byte*)label))
                path = GetString_140474AE0(key, nullptr, "");
            else if (!CompareName((const byte*)"name", (const byte*)label))
                name = GetString_140474AE0(key, nullptr, "");
            else if (!Compare_140466D30(language, label))
            {
                KeyValues* range = FindKey_1404744E0(key, "range", false);
                if (range)
                {
                    hasRange = true;
                    const char* value = GetString_140474AE0(range, nullptr, "");

                    Scan_1401DBD60((const char*)Cursor((const byte*)value), "%x %x", &low, &high);
                    if (low > high)
                    {
                        int temp = low;
                        low = high;
                        high = temp;
                    }
                }
            }
        }
        if (path && *path)
        {
            AddFont(path);
            if (hasRange)
                SetRange_1405248F0(self, name, low, high);
        }
    }
}
