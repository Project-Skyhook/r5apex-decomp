#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateEdgeType.
// ---------------------------------------------------------------------------

namespace BreakablePanel
{
enum Side { Bottom, Right, Top, Left };
enum Edge { Missing = -1, Plain, Full, LeftEdge, RightEdge };

struct Surface
{
    byte pad[0xa08];
    int width, height;
    byte pad2[0xc88 - 0xa10];
    byte bits[16][16];

    FORCEINLINE bool Contains(int x, int y) const
    {
        return x < width && y < height && x >= 0 && y >= 0;
    }

    FORCEINLINE bool IsSolid(int x, int y) const
    {
        return (1 & bits[x][y]) != 0;
    }

    FORCEINLINE bool Solid(int x, int y) const
    {
        if (!Contains(x, y))
            return true;
        return IsSolid(x, y);
    }
};

extern "C" void AddToRenderList_14063A220(Surface*, int, int, Side, Edge, int);

// @decomp va=0x140639cc0 symbol=UpdateEdgeType_140639CC0 status=cleaned name=UpdateEdgeType subsys=client_entities
extern "C" void UpdateEdgeType_140639CC0(Surface *surface, int x, int y, int style)
{
    if (!surface->Contains(x, y))
        return;
    if (surface->IsSolid(x, y))
        return;
    surface->bits[x][y] &= ~2;

    bool up = surface->Solid(x, y + 1);
    bool down = surface->Solid(x, y - 1);
    bool left = surface->Solid(x - 1, y);
    bool right = surface->Solid(x + 1, y);
    bool ul = surface->Solid(x - 1, y + 1);
    bool ur = surface->Solid(x + 1, y + 1);
    bool dl = surface->Solid(x - 1, y - 1);
    bool dr = surface->Solid(x + 1, y - 1);

    if (up)
    {
        bool a = !left && ul;
        bool b = !right && ur;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Top, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Top, LeftEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Top, RightEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Top, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Top, Missing, style);
    if (down)
    {
        bool a = !left && dl;
        bool b = !right && dr;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Bottom, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Bottom, RightEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Bottom, LeftEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Bottom, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Bottom, Missing, style);
    if (left)
    {
        bool a = !up && ul;
        bool b = !down && dl;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Left, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Left, RightEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Left, LeftEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Left, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Left, Missing, style);
    if (right)
    {
        bool a = !up && ur;
        bool b = !down && dr;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Right, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Right, LeftEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Right, RightEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Right, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Right, Missing, style);
}
}
