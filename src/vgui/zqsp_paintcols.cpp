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

struct Surface
{
    struct Methods
    {
        byte pad[0x70];
        void (*SetColor)(Surface*, int, int, int, int);
        byte pad2[0x20];
        void (*Outline)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
struct Image
{
    struct Methods
    {
        void* pad[2];
        void (*GetSize)(Image*, int&, int&);
    }* methods;
};
struct ImageList
{
    Image** images;
    s64 capacity, growth;
    int count;
};
struct List
{
    struct Methods
    {
        byte pad[0x810];
        int (*Count)(List*, int);
        const char* (*Name)(List*, int, int);
        void* reserved;
        unsigned (*Flags)(List*, int, int);
        int (*Width)(List*, int, int);
    }* methods;
    byte pad[0x368 - 8];
    ImageList* images;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x838 - 0x8];
        Image* (*GetImage)(Panel*, int);
    }* methods;
    byte pad[0x320 - 8];
    List* list;
    int index;
    int section;
    byte reserved[8];
    void* data;
    byte other[0x38a - 0x340];
    bool debug;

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
extern "C" void BasePaint_1404ABBC0(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" int GetInt_1404748F0(void*, const char*, int);
}

// @decomp va=0x1404e77e0 symbol=PaintColumns_1404E77E0 status=cleaned name=SectionedListItem::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintColumns_1404E77E0(Panel* self)
{
    BasePaint_1404ABBC0(self);
    if (!self->debug)
        return;
    int width, height;
    self->GetSize(width, height);
    Surface_14D40B3B0->methods->SetColor(Surface_14D40B3B0, 255, 255, 255, 255);
    Surface_14D40B3B0->methods->Outline(Surface_14D40B3B0, 0, 0, width, height);
    int x, y;
    self->GetPos(x, y);
    SetBounds_1404C3930(self, x, y, width, height);

    int count = self->list->methods->Count(self->list, self->section);
    if (!self->data || count < 0)
        return;
    int edge = 0;
    for (int i = 0; i < count; ++i)
    {
        auto* key = self->list->methods->Name(self->list, self->section, i);
        unsigned flags = self->list->methods->Flags(self->list, self->section, i);
        int columnWidth = self->list->methods->Width(self->list, self->section, i);
        Image* image = nullptr;
        if (flags & 2)
        {
            if (self->list->images)
            {
                int id = GetInt_1404748F0(self->data, key, 0);
                if (id >= 0 && id < self->list->images->count && id > 0)
                    image = self->list->images->images[id];
            }
        }
        else
            image = self->methods->GetImage(self, i);

        int imageWidth = 0, imageHeight = 0;
        if (image)
            image->methods->GetSize(image, imageWidth, imageHeight);
        edge += columnWidth >= 0 ? columnWidth : imageWidth;

        auto* surface = Surface_14D40B3B0;
        int w, h;
        self->GetSize(w, h);
        surface->methods->Outline(surface, edge, 0, edge, h);
    }
}
