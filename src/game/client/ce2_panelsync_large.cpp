#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_BreakableSurface::vfunc_61 (BreakableSurface_Refresh).
// ---------------------------------------------------------------------------

namespace
{
struct Surface
{
    byte pad[0xA08];
    int width, height;
    byte pad1[0xC88 - 0xA10];
    byte panels[16][16];

    FORCEINLINE bool Valid(int x, int y) const
    {
        return x < width && y < height && x >= 0 && y >= 0;
    }

    FORCEINLINE void SetSolid(int x, int y, bool solid)
    {
        if (Valid(x, y))
        {
            if (solid)
                panels[x][y] |= 1;
            else
                panels[x][y] &= ~1;
        }
    }
};
extern "C" void BaseUpdate_140623780(Surface*);
extern "C" void UpdatePanel_140639CC0(Surface*, int, int, int);
}

// @decomp va=0x140638310 symbol=BreakableSurface_Refresh status=cleaned name=C_BreakableSurface::vfunc_61 subsys=client_entities
extern "C" void BreakableSurface_Refresh(Surface* self)
{
    BaseUpdate_140623780(self);
    for (int x = 0; x < self->width; ++x)
    {
        for (int y = 0; y < self->height; ++y)
        {
            self->SetSolid(x, y, (self->panels[x][y] & 1) != 0);
            if (self->Valid(x, y))
                self->panels[x][y] |= 2;
            UpdatePanel_140639CC0(self, x, y, (self->panels[x][y] >> 2) & 3);
        }
    }
}
