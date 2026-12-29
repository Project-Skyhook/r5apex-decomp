#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Position
{
    byte reserved[0x24];
    bool relative;
    u16 symbol;
    int anchor;
};
struct Anchor { int value; const char* name; };
struct Panel;
struct PanelMethods
{
    void* pad[26];
    int (*scheme)(Panel*);
    bool (*proportional)(Panel*);
};
struct Panel { PanelMethods* methods; };
struct Schemes;
struct SchemeMethods
{
    void* pad[15];
    int (*scale)(Schemes*, int, int);
};
struct Schemes { SchemeMethods* methods; };

extern "C" Schemes* g_Schemes_14D40B3A8;
extern "C" Anchor g_Anchors_14171C310[];
extern "C" byte g_Symbols_141F0A400[];
extern "C" u16* Intern_140480280(void*, u16*, const char*);
extern "C" int ToInt_1411ADD80(const char*);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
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

// @decomp va=0x1404850d0 symbol=ParsePanelPosition_1404850D0 status=cleaned name=ParsePanelPosition subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ParsePanelPosition_1404850D0(Panel* panel, Position* pos, float* out, const char* text, int extent)
{
    bool reverse = false, center = false;
    if (*text == '(')
    {
        ++text;
        if (strstr(text, ")"))
        {
            char buffer[256];
            strncpy(buffer, text, sizeof(buffer));
            buffer[255] = 0;
            char* sep = strstr(buffer, ":");
            if (sep)
            {
                *sep = 0;
                int anchor = 0;
                for (int i = 0; i < 18; ++i)
                {
                    if (!CompareType((const byte*)g_Anchors_14171C310[i].name, (const byte*)buffer))
                    {
                        anchor = g_Anchors_14171C310[i].value;
                        break;
                    }
                }
                char* end = strstr(sep + 1, ")");
                if (end)
                {
                    *end = 0;
                    if ((s64)strlen(sep + 1) > 0)
                    {
                        pos->relative = true;
                        u16 symbol;
                        pos->symbol = *Intern_140480280(g_Symbols_141F0A400, &symbol, sep + 1);
                        pos->anchor = anchor;
                    }
                }
            }
            text = strstr(text, ")") + 1;
        }
    }
    else if (*text == 'r' || *text == 'R')
    {
        reverse = true;
        ++text;
    }
    else if (*text == 'c' || *text == 'C')
    {
        center = true;
        ++text;
    }

    int value = ToInt_1411ADD80(text);
    if (panel->methods->proportional(panel))
    {
        Schemes* schemes = g_Schemes_14D40B3A8;
        value = schemes->methods->scale(schemes, panel->methods->scheme(panel), value);
    }
    if (reverse)
        value = extent - value;
    if (center)
        value += extent / 2;
    *out = (float)value;
}
