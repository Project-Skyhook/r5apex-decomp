#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Vertex
{
    float x, y, u, v;
};
struct Surface
{
    struct Methods
    {
        void* slots[14];
        void (*SetColor)(Surface*, int, int, int, int);
        void* pad[28];
        void (*SetTexture)(Surface*, int);
        void (*TextureSize)(Surface*, int, int*, int*);
        void (*DrawTexture)(Surface*, int, int, int, int);
        void* pad2[6];
        int (*CreateTexture)(Surface*, bool);
        void* pad3[76];
        void (*DrawPolygon)(Surface*, int, Vertex*);
    }* methods;
};
struct ImageBorder
{
    byte reserved[0x24];
    int texture;
    bool tiled;
    const char* image;
};
extern "C" Surface* g_Surface_14D410958;

static FORCEINLINE void PaintTexture(int x, int y, int width, int height)
{
    float right = float(_mm_cvtsi128_si32(_mm_cvtsi32_si128(x + width)));
    float left = float(x);
    float top = float(y);
    float bottom = float(y + height);
    Vertex quad[4];
    quad[0].x = left;         quad[0].y = top;
    quad[0].u = 0;                quad[0].v = 0;
    quad[1].x = right; quad[1].y = top;
    quad[1].u = 1;                quad[1].v = 0;
    quad[2].x = right; quad[2].y = bottom;
    quad[2].u = 1;                quad[2].v = 1;
    quad[3].x = left;         quad[3].y = bottom;
    quad[3].u = 0;                quad[3].v = 1;
    g_Surface_14D410958->methods->DrawPolygon(g_Surface_14D410958, 4, quad);
}

static FORCEINLINE void PaintSingleTexture(int x, int y, int width, int height)
{
    float left = float(x);
    float bottom = float(y + height);
    float top = float(y);
    float right = float(_mm_cvtsi128_si32(_mm_cvtsi32_si128(x + width)));
    Vertex quad[4];
    quad[0].x = left;         quad[0].y = top;
    quad[0].u = 0;                quad[0].v = 0;
    quad[1].x = right; quad[1].y = top;
    quad[1].u = 1;                quad[1].v = 0;
    quad[2].x = right; quad[2].y = bottom;
    quad[2].u = 1;                quad[2].v = 1;
    quad[3].x = left;         quad[3].y = quad[2].y;
    quad[3].u = 0;                quad[3].v = 1;
    g_Surface_14D410958->methods->DrawPolygon(g_Surface_14D410958, 4, quad);
}
}

// @decomp va=0x14051ac70 symbol=ImageBorder_Paint_14051AC70 status=cleaned name=ImageBorder::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImageBorder_Paint_14051AC70(ImageBorder* self, int x, int y, int width, int height, int breakSide, int breakStart, int breakEnd)
{
    if (!self->image || !*self->image)
        return;
    g_Surface_14D410958->methods->SetColor(g_Surface_14D410958, 255, 255, 255, 255);
    g_Surface_14D410958->methods->SetTexture(g_Surface_14D410958, self->texture);
    if (self->tiled)
    {
        int tileWidth, tileHeight;
        g_Surface_14D410958->methods->TextureSize(g_Surface_14D410958, self->texture, &tileWidth, &tileHeight);
        for (int row = 0; row < height; row += tileHeight)
            for (int col = 0; col < width; col += tileWidth)
                PaintTexture(col, row, tileWidth, tileHeight);
    }
    else
    {
        PaintSingleTexture(x, y, width, height);
    }
    g_Surface_14D410958->methods->SetTexture(g_Surface_14D410958, 0);
}
