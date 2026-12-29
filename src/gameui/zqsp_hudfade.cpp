// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32(u8 r, u8 g, u8 b, u8 a)
    {
        _color[0] = r; _color[1] = g; _color[2] = b; _color[3] = a;
    }
    Color32& operator=(const Color32& o)
    {
        *reinterpret_cast<u32*>(_color) = *reinterpret_cast<const u32*>(o._color);
        return *this;
    }
};

struct Surface
{
    struct Methods
    {
        byte pad[0x68];
        void (*Color)(Surface*, Color32);
        byte pad2[0x10];
        void (*Fill)(Surface*, int, int, int, int);
        byte pad3[0x158 - 0x88];
        void (*SetTexture)(Surface*, int);
        void* slot;
        void (*DrawTexture)(Surface*, int, int, int, int);
        byte pad4[0x1a8 - 0x170];
        void (*ScreenSize)(Surface*, int&, int&);
    }* methods;
};
struct Image
{
    struct Methods
    {
        byte pad[0x48];
        void (*Select)(Image*, int);
        int (*Texture)(Image*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x788 - 0x8];
        Image* (*GetImage)(Panel*);
    }* methods;
    byte pad[0x2b8 - 8];
    int frame;
    byte rest[0x758 - 0x2bc];
    Panel* icon;
    byte pad2[0xe];
    bool active;
    byte reserved[0x7b8 - 0x76f];
    float fade;
    int state;
    double released;
    byte spare[0x24];
    float delay;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
};
struct Delay
{
    byte pad[0x68];
    float duration;
};
extern "C" Delay* Delay_142332E68;
extern "C" Surface* Surface_14D40B3B0;
extern "C" void BasePaint_140928660(Panel*);
extern "C" double Time_140466C00();

static FORCEINLINE float Fade(float value, float start, float end, float maximum)
{
    if (start == end)
        return value - end >= 0.0f ? 0.0f : maximum;
    float t = (value - start) / (end - start);
    t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
    return maximum - t * maximum;
}
}

// @decomp va=0x14094b620 symbol=PaintFade_14094B620 status=cleaned name=PaintFade subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PaintFade_14094B620(Panel* self)
{
    int width, height;
    BasePaint_140928660(self);
    if (self->fade != 0.0f)
    {
        Surface_14D40B3B0->methods->ScreenSize(Surface_14D40B3B0, width, height);
        float now = float(Time_140466C00());
        float alpha = Fade(now, self->fade, self->fade + Delay_142332E68->duration, 1.0f);
        if (alpha == 0.0f)
            self->fade = 0.0f;
        Surface_14D40B3B0->methods->Color(Surface_14D40B3B0, Color32(0, 0, 0, int(alpha * 255.0f)));
        Surface_14D40B3B0->methods->Fill(Surface_14D40B3B0, 0, 0, width, height);
    }

    float alpha = 255.0f;
    if (self->released > 0.0)
    {
        float elapsed = float(Time_140466C00() - self->released);
        alpha = Fade(elapsed, 0.0f, self->delay, 255.0f);
    }
    if (self->active && self->icon)
    {
        int x, y, w, h;
        auto* icon = self->icon;
        icon->GetPos(x, y);
        icon->GetSize(w, h);
        auto* image = self->icon->methods->GetImage(self->icon);
        image->methods->Select(image, self->icon->frame);
        Surface_14D40B3B0->methods->Color(Surface_14D40B3B0, Color32(255, 255, 255, int(alpha)));
        image = self->icon->methods->GetImage(self->icon);
        auto* surface = Surface_14D40B3B0;
        surface->methods->SetTexture(surface, image->methods->Texture(image));
        Surface_14D40B3B0->methods->DrawTexture(Surface_14D40B3B0, x, y, x + w, y + h);
    }
}
