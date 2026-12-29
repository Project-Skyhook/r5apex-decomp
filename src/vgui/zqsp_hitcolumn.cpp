#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Manager_14D40B358;
extern "C" Object* Input_14D40B3B8;
struct List
{
    void** methods;
    byte pad[0x27c - 8];
    int spacing;
};
struct Panel
{
    void** methods;
    byte pad[0x320 - 8];
    List* list;
    int index;
    int section;

    FORCEINLINE void ColumnBounds(int target, int& offset, int& size)
    {
        offset = 0;
        size = 0;
        int spacing = list->spacing;
        int count = Call<0x810, int>(list, section);
        for (int j = 0; j < count; ++j)
        {
            int width = Call<0x830, int>(list, section, j);
            Object* image = Call<0x838, Object*>(this, j);
            if (image)
            {
                int w, h;
                Call<0x10, void>(image, &w, &h);
                if (width >= 0)
                    w = width;
                if (j == target)
                {
                    size = w;
                    break;
                }
                offset += w + spacing;
            }
        }
    }
};
struct Rect { int left, top, right, bottom; };
struct Point { int x, y; };
}

// @decomp va=0x1404e7bc0 symbol=HitColumn_1404E7BC0 status=cleaned name=SectionedListItem::GetColumnAtCursor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int HitColumn_1404E7BC0(Panel* self)
{
    int hit = -1;
    Rect rect;
    auto* manager = Manager_14D40B358;
    auto** methods = manager->methods;
    using Bounds = void (*)(Object*, void*, int*, int*, int*, int*);
    reinterpret_cast<Bounds>(methods[0xa8 / 8])(manager, Call<0, void*>(self), &rect.left,
                                                &rect.top, &rect.right, &rect.bottom);
    Point pos;
    Call<0x40, void>(Input_14D40B3B8, &pos.x, &pos.y);
    Call<0x240, void>(Input_14D40B3B8);
    if (pos.y >= rect.top && pos.y <= rect.bottom)
    {
        int count = Call<0x810, int>(self->list, self->section);
        for (int i = 0; i < count; ++i)
        {
            int offset, size;
            self->ColumnBounds(i, offset, size);
            offset += rect.left;
            if (pos.x >= offset && pos.x <= offset + size)
            {
                if (!(Call<0x828, int>(self->list, self->section, i) & 0x40))
                    hit = i;
                break;
            }
        }
    }
    return hit;
}
