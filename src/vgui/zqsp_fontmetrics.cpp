#include <cstring>
#include "tier0/platform.h"

namespace
{
struct Box { int xMin, yMin, xMax, yMax; };
struct Size { byte pad[0x1c]; int scaleX, scaleY; };
struct Slot { byte pad[0x40]; int advance; };
struct Face
{
    byte pad[0x58];
    Box bounds;
    byte gap[16];
    Slot* glyph;
    Size* size;
};
struct OS2 { byte pad[0x4c]; u16 ascent, descent; };
struct Metrics { int width, height, ascent; };
struct ABC { int left, width, advance; };

extern "C" int MulFix_140003250(int, int);
extern "C" OS2* GetTable_140002290(Face*, int);
extern "C" int LoadChar_140002A50(Face*, int, int);
extern "C" int GetGlyph_140001300(Slot*, void**);
extern "C" void GetBox_1400013F0(void*, int, Box*);
extern "C" void DoneGlyph_1400012C0(void*);

static FORCEINLINE int Floor(int value) { return (value & ~63) / 64; }
static FORCEINLINE int Ceil(int value) { return ((value + 63) & ~63) / 64; }
}

// @decomp va=0x140534490 symbol=FontMetrics_140534490 status=cleaned name=GetFontMetrics subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FontMetrics_140534490(Face* face, int, int, int, Metrics* metrics, ABC* abc)
{
    int sx = face->size->scaleX;
    int sy = face->size->scaleY;
    int xMin = MulFix_140003250(face->bounds.xMin, sx);
    int xMax = MulFix_140003250(face->bounds.xMax, sx);
    int yMin = MulFix_140003250(face->bounds.yMin, sy);
    int yMax = MulFix_140003250(face->bounds.yMax, sy);
    OS2* table = GetTable_140002290(face, 2);
    if (table)
    {
        int up = table->ascent & 0x7fff;
        int down = table->descent & 0x7fff;
        if (up + down)
        {
            yMin = MulFix_140003250(-down, sy);
            yMax = MulFix_140003250(up, sy);
        }
    }
    metrics->ascent = Ceil(yMax);
    metrics->width = Ceil(xMax) - Floor(xMin);
    metrics->height = metrics->ascent - Floor(yMin);

    // Entries 1 through 255 cover the nonzero byte values.
    ++abc;
    s64 remaining = 255;
    for (int i = 1; remaining != 0; ++i, ++abc, --remaining)
    {
        memset(abc, 0, sizeof(ABC));
        if (LoadChar_140002A50(face, i, 0))
            continue;
        void* glyph;
        if (!GetGlyph_140001300(face->glyph, &glyph))
        {
            Box box;
            GetBox_1400013F0(glyph, 3, &box);
            abc->left = box.xMin;
            abc->width = box.xMax - box.xMin;
            abc->advance = Ceil(face->glyph->advance);
            DoneGlyph_1400012C0(glyph);
        }
    }
}
