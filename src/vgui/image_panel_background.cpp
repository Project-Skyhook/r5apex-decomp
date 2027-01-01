#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Image
{
    struct Methods
    {
        void (*Paint)(Image*);
        void (*Position)(Image*, int, int);
        void* gap;
        void (*Size)(Image*, int&, int&);
        void (*Resize)(Image*, int, int);
        void (*Color)(Image*, unsigned);
        void* gap2[3];
        void (*Frame)(Image*, int);
        void* slot;
        void (*Rotation)(Image*, int);
        void (*PaintRotated)(Image*, float, float);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* gap[8];
        void (*Clip)(Panel*, int&, int&, int&, int&);
        void* gap2[36];
        Panel* (*Parent)(Panel*);
        void* gap3[195];
        unsigned* (*Tint)(Panel*, unsigned*);
    }* methods;
    byte pad[0x278];
    Image* image;
    byte gap[24];
    bool scale, tile, tileX, tileY;
    float factor;
    unsigned background, reserved;
    int rotation;
    bool useFrame;
    int frame;
    byte gap2[8];
    float tileWidth, tileHeight;
    float originX, originY;
};
struct Panels
{
    struct Methods
    {
        void* gap[12];
        void (*Size)(Panels*, void*, int&, int&);
        void* unused;
        float (*Angle)(Panels*, void*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* gap[13];
        void (*Color)(Surface*, unsigned);
        void* gap2[2];
        void (*Fill)(Surface*, int, int, int, int);
        void (*FillRotated)(Surface*, int, int, int, int, float, float);
        void* gap3[160];
        void (*Clip)(Surface*, int&, int&, int&, int&);
        void (*SetClip)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
static FORCEINLINE void Size(Panel* panel, int& w, int& h)
{
    auto system = panels_14D40B358;
    system->methods->Size(system, panel->methods->Handle(panel), w, h);
}
static FORCEINLINE void Tint(Panel* self)
{
    unsigned value;
    auto methods = self->image->methods;
    methods->Color(self->image, *self->methods->Tint(self, PointerOps::ThroughSimd(&value)));
}
static FORCEINLINE void PaintBranch(Panel* self, bool straight)
{
    auto image = self->image;
    auto methods = image->methods;
    _WriteBarrier();
    if (straight)
        methods->Paint(image);
    else
    {
        if (!self->image)
            methods->Paint(image);
        else
            methods->PaintRotated(image, self->originX, self->originY);
    }
}

static FORCEINLINE void PaintImage(Panel* self, bool straight)
{
    Tint(self);
    self->image->methods->Position(self->image, 0, 0);
    self->image->methods->Rotation(self->image, self->rotation);
    if (self->useFrame)
        self->image->methods->Frame(self->image, self->frame);
    {
        int originalWidth, originalHeight;
        if (self->scale)
        {
            self->image->methods->Size(self->image, originalWidth, originalHeight);
            if (self->factor > 0)
                self->image->methods->Resize(self->image, int(originalWidth * self->factor), int(originalHeight * self->factor));
            else
            {
                int w, h;
                Size(self, w, h);
                self->image->methods->Resize(self->image, w, h);
            }
            PaintBranch(self, straight);
            self->image->methods->Resize(self->image, originalWidth, originalHeight);
            return;
        }
        if (self->tile || self->tileX || self->tileY)
        {
            int w, h, iw, ih;
            Size(self, w, h);
            self->image->methods->Size(self->image, iw, ih);
            bool custom = false;
            if (self->tileWidth != 0 || self->tileHeight != 0)
            {
                custom = true;
                self->image->methods->Resize(self->image, int(self->tileWidth ? self->tileWidth : iw),
                    int(self->tileHeight ? self->tileHeight : ih));
            }
            int y = 0, row = 0;
            for (; y < h;)
            {
                int x = 0, col = 0;
                for (; x < w;)
                {
                    if (custom)
                    {
                        if (self->tileWidth)
                            x = int(col * self->tileWidth);
                        if (self->tileHeight)
                            y = int(row * self->tileHeight);
                        ++col;
                    }
                    self->image->methods->Position(self->image, x, y);
                    self->image->methods->Paint(self->image);
                    x += iw;
                    if (!self->tileX)
                        break;
                }
                y += ih;
                ++row;
                if (!self->tileY)
                    break;
            }
            self->image->methods->Position(self->image, 0, 0);
            return;
        }
    }
    Tint(self);
    PaintBranch(self, straight);
}
}

// @decomp va=0x1404A94F0 symbol=Image_Background_1404A94F0 status=cleaned name=vgui::ImagePanel::PaintBackground subsys=vgui_and_input
extern "C" void Image_Background_1404A94F0(Panel* self)
{
    auto system = panels_14D40B358;
    float angle = system->methods->Angle(system, self->methods->Handle(self));
    bool straight = float(fabs(double(angle - 0.f))) <= 0.001f;
    struct Rect { int l, t, r, b; };
    int w, h;
    Rect saved;
    surface_14D40B3B0->methods->Clip(surface_14D40B3B0, saved.l, saved.t, saved.r, saved.b);
    if (Panel* parent = self->methods->Parent(self))
    {
        Rect clip;
        parent->methods->Clip(parent, clip.l, clip.t, clip.r, clip.b);
        surface_14D40B3B0->methods->SetClip(surface_14D40B3B0, clip.l, clip.t, clip.r, clip.b);
    }
    if (reinterpret_cast<byte*>(&self->background)[3] > 0)
    {
        Size(self, w, h);
        surface_14D40B3B0->methods->Color(surface_14D40B3B0, self->background);
        if (straight)
            surface_14D40B3B0->methods->Fill(surface_14D40B3B0, 0, 0, w, h);
        else
            surface_14D40B3B0->methods->FillRotated(surface_14D40B3B0, 0, 0, w, h, self->originX, self->originY);
    }
    if (self->image)
    {
        PaintImage(self, straight);
    }
    surface_14D40B3B0->methods->SetClip(surface_14D40B3B0, saved.l, saved.t, saved.r, saved.b);
}
