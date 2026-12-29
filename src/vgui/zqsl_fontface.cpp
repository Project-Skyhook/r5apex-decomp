#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Font { const char* name; const char* file; };
struct File
{
    byte header[0x108];
    const byte* data;
    int length;
    byte reserved[0x4c];
};
struct Face
{
    byte pad[0x68];
    u16 units;
    byte gap[0x1e];
    void* charmap;
};
struct OS2 { byte pad[0x4c]; u16 ascent, descent; };
struct Request { int type, width, height, hres, vres; };
extern "C" Font* g_Fonts_14D4109D0;
extern "C" File g_Files_1641E6360[];
extern "C" void* g_Library_167F506D8;
extern "C" void DoneFace_140001B90(Face*);
extern "C" void InitFonts_1405339B0();
extern "C" int FindFont_140533F20(const char*);
extern "C" int NewMemoryFace_140003430(void*, const byte*, int, int, Face**);
extern "C" OS2* GetTable_140002290(Face*, int);
extern "C" int MulDiv_1400031A0(int, int, int);
extern "C" int RequestSize_140004650(Face*, Request*);
extern "C" int SelectCharmap_140004710(Face*, int);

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
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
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

static FORCEINLINE void CopyName(const char* name, s64 delta)
{
    const char* p = name;

    char c;
    do {
        c = *p;
        *(char*)((s64)p + _mm_cvtsi128_si64(_mm_cvtsi64_si128(delta))) = c;
        ++p;
    } while (c);
}
}

// @decomp va=0x140534080 symbol=LoadFontFace_140534080 status=cleaned name=LoadFontFace subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool LoadFontFace_140534080(const char* name, short size, int flags, Face** out)
{
    if (*out)
    {
        DoneFace_140001B90(*out);
        *out = nullptr;
    }
    Font* fonts = g_Fonts_14D4109D0;
    if (!fonts)
    {
        InitFonts_1405339B0();
        fonts = g_Fonts_14D4109D0;
    }
    char fullName[260];
    const s64 delta = (s64)fullName - (s64)name;
    CopyName(name, delta);
    if (flags & 8)
    {
        strncat(fullName, " bold", 259 - strlen(fullName));
        fonts = g_Fonts_14D4109D0;
    }
    int index = 0;
    if (fonts[index].name)
    {
        _ReadBarrier();
        do
        {
            if (!CompareName((const byte*)fonts[index].name, (const byte*)fullName))
                break;
            ++index;
        } while (fonts[index].name);
    }
    if (!fonts[index].name)
    {
        CopyName(name, delta);
        index = 0;
        if (fonts[index].name)
        {
            _ReadBarrier();
            do
            {
                if (!CompareName((const byte*)fonts[index].name, (const byte*)fullName))
                    break;
                ++index;
            } while (fonts[index].name);
        }
        if (!fonts[index].name)
            return false;
    }
    int id = FindFont_140533F20(fonts[index].file);
    if (id < 0)
        return false;
    File& file = g_Files_1641E6360[id];
    if (NewMemoryFace_140003430(g_Library_167F506D8, file.data, file.length, 0, out))
        return false;
    OS2* table = GetTable_140002290(*out, 2);
    int height;
    Request request;
    int total;
    if (table && (total = (table->ascent & 0x7fff) + (table->descent & 0x7fff)) != 0 &&
        (height = MulDiv_1400031A0((*out)->units, size, total)) != 0)
        request.type = 0;
    else
    {
        request.type = 2;
        height = size;
    }
    request.height = height << 6;
    request.width = 0;
    request.hres = request.vres = 0;
    RequestSize_140004650(*out, &request);
    if (!(*out)->charmap)
        SelectCharmap_140004710(*out, 0x61726d6e);
    return true;
}
