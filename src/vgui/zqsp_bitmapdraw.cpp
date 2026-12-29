#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Bitmap
{
    void* handle;
    void* color;
    void* mask;
    bool masked;
    byte reserved[7];
    void* palette;
    int width, height;
    byte* pixels;
};
struct Context
{
    void* window;
    void* destination;
    void* reserved;
    void* source;
};
struct View
{
    struct Methods
    {
        void* pad[2];
        Context* (*Get)(View*);
    }* methods;
    FORCEINLINE Context* Get() { return methods->Get(this); }
};
struct Surface
{
    byte pad[0x58];
    View* view;
    byte rest[0x170 - 0x60];
    Bitmap* bitmap;
};
extern "C" void* (*SelectObject_141296230)(void*, void*);
extern "C" int (*StretchBlt_1412961E8)(void*, int, int, int, int, void*, int, int, int, int, unsigned);

static FORCEINLINE void Blit(View* view, int x, int y, int width, int height, int srcWidth, int srcHeight, unsigned operation)
{
    u64 saved;
    _addcarry_u64(0, reinterpret_cast<u64>(view), 0, &saved);
    auto* src = view->Get();
    auto* dst = reinterpret_cast<View*>(saved)->Get();
    StretchBlt_1412961E8(dst->destination, x, y, width, height, src->source, 0, 0, srcWidth, srcHeight, operation);
}
}

// @decomp va=0x140516120 symbol=DrawBitmap_140516120 status=cleaned name=Win32Surface::DrawTexturedRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawBitmap_140516120(Surface* self, int x, int y, int right, int bottom)
{
    if (!self->bitmap || !self->view->Get()->source)
        return;
    int width = right - x;
    int height = bottom - y;
    auto* bitmap = self->bitmap;
    auto* image = bitmap->color;
    int srcWidth = bitmap->width;
    int srcHeight = bitmap->height;
    void* old;
    if (bitmap->masked)
    {
        auto* mask = bitmap->mask;
        old = SelectObject_141296230(self->view->Get()->source, mask);
        Blit(self->view, x, y, width, height, srcWidth, srcHeight, 0x8800c6);
        SelectObject_141296230(self->view->Get()->source, image);
        Blit(self->view, x, y, width, height, srcWidth, srcHeight, 0xee0086);
    }
    else
    {
        old = SelectObject_141296230(self->view->Get()->source, image);
        Blit(self->view, x, y, width, height, srcWidth, srcHeight, 0xcc0020);
    }
    SelectObject_141296230(self->view->Get()->source, old);
}
