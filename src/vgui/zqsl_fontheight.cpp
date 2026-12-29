#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" const char* EbisuSDK_GetLanguage();
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" void (*Acquire_1412969C0)(void*);
extern "C" void (*Release_1412969B0)(void*);
extern "C" void* g_LanguageLock_1641E4900;

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareLanguage(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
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

// @decomp va=0x1405270e0 symbol=GetMinimumFontHeight_1405270E0 status=cleaned name=GetMinimumFontHeight subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetMinimumFontHeight_1405270E0(void*, const char* language)
{
    char name[64];
    if (language)
    {
        CopyName_1411BD6D0(name, language, sizeof(name));
        _ReadWriteBarrier();
    }
    else
    {
        Acquire_1412969C0(&g_LanguageLock_1641E4900);
        const char* current = EbisuSDK_GetLanguage();
        Release_1412969B0(&g_LanguageLock_1641E4900);
        CopyName_1411BD6D0(name, current, sizeof(name));
    }
    name[63] = 0;
    if (!CompareLanguage((const byte*)"korean", (const byte*)name) ||
        !CompareLanguage((const byte*)"koreana", (const byte*)name) ||
        !Compare_140466D30(name, "tchinese") ||
        !Compare_140466D30(name, "schinese") ||
        !Compare_140466D30(name, "japanese"))
        return 13;
    if (!Compare_140466D30(name, "thai"))
    {
        _ReadWriteBarrier();
        return 18;
    }
    return 0;
}
