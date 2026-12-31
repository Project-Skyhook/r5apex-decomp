#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include "tier0/memalloc.h"

namespace
{
struct Menu
{
    struct Table
    {
        void* pad[258];
        int (*Count)(Menu*, int);
        void* gap;
        const wchar_t* (*Text)(Menu*, int, int);
        int (*Flags)(Menu*, int, int);
        int (*Width)(Menu*, int, int);
        int (*Height)(Menu*, int, int);
    }* methods;
};
struct Image
{
    struct Table
    {
        void* pad[2];
        void (*Size)(Image*, int&, int&);
        void* slot;
        void (*Resize)(Image*, int, int);
        void (*Color)(Image*, u32);
        void* gap[32];
        void (*Font)(Image*, int);
    }* methods;
    byte pad[0x28];
    int height, width;
    byte gap[0x18];
    byte flags;
    byte gap2[0x2d7];
    bool dirty;
    byte gap3[0x97];
};
struct Item
{
    struct Table
    {
        void* pad[255];
        int (*Font)(Item*);
        void* gap[5];
        void (*Set)(Item*, int, Image*, int);
        void* slot;
        Image* (*Get)(Item*, int);
        int (*Count)(Item*);
        void* gap2[2];
        void (*Position)(Item*, int, int, int);
    }* methods;
    byte pad[0xd8];
    u32 color;
    byte gap[0x238];
    int id;
    byte gap2[8];
    Menu* menu;
};
extern "C" void Base_1404AE010(Item*);
extern "C" Image* Init_1404FE4C0(void*, const char*);
extern "C" void Text_1404FEF80(Image*, const wchar_t*, bool, int, void*);
extern "C" void Wrap_140500DC0(Image*);
extern "C" void Update_1405010A0(Image*);
}

// @decomp va=0x1404E6560 symbol=Item_Layout_1404E6560 status=cleaned name=vgui::MenuItem::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Item_Layout_1404E6560(Item* self)
{
    self = PointerOps::ThroughCarry(self);

    Base_1404AE010(self);
    int count = self->menu->methods->Count(self->menu, self->id);
    if (count != self->methods->Count(self))
    {
        for (int i = 0; i < count; ++i)
        {
            Image* image;
            if (self->menu->methods->Flags(self->menu, self->id, i) & 1)
                image = nullptr;
            else
            {
                auto storage = MemAlloc_Get()->AllocImpl(sizeof(Image));
                image = storage ? Init_1404FE4C0(storage, "") : nullptr;
                image->methods->Font(image, self->methods->Font(self));
                int height = self->menu->methods->Height(self->menu, self->id, i);
                if (height)
                {
                    image->flags |= 8;
                    image->height = height;
                }
                image->methods->Color(image, self->color);
                image->dirty = false;
            }
            self->methods->Set(self, i, image, 0);
        }
    }
    for (int pass = 0; pass < 2; ++pass)
    {
        int x = 0;
        for (int i = 0; i < count; ++i)
        {
            int flags = self->menu->methods->Flags(self->menu, self->id, i);
            int width = self->menu->methods->Width(self->menu, self->id, i);
            int span = width;
            auto image = self->methods->Get(self, i);
            if (!image)
            {
                x += width;
                continue;
            }
            int w, h;
            image->methods->Size(image, w, h);
            int original = w;
            if (!(flags & 16))
            {
                // Empty columns contribute to the span even after an occupied column.
                for (int j = i + 1; j < count; ++j)
                {
                    int otherW = 0, otherH = 0;
                    if (self->methods->Get(self, j))
                    {
                        auto other = self->methods->Get(self, j);
                        other->methods->Size(other, otherW, otherH);
                    }
                    if (!otherW)
                        span += IndexOps::ThroughSimd(self->menu->methods->Width(self->menu, self->id, j));
                }
            }
            if (span >= 0)
                w = span;
            auto position = self->methods->Position;
            if (flags & 16)
                position(self, i, x + (w - original), original - 2);
            else
                position(self, i, x, w - 2);
            x += width;
            if (!(flags & 1))
            {
                image->methods->Font(image, self->methods->Font(self));
                Text_1404FEF80(image, self->menu->methods->Text(self->menu, self->id, i), false, 0, nullptr);
                image->width = span;
                if (image->flags & 1)
                {
                    if (image->flags & 6)
                        Wrap_140500DC0(image);
                    Update_1405010A0(image);
                }
                int cw, ch;
                image->methods->Size(image, cw, ch);
                image->methods->Resize(image, cw, ch);
            }
        }
    }
}
