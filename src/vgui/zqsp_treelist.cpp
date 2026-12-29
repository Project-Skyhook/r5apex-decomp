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

struct Allocator
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Column
{
    int id, width, left, right, flags;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x780 - 0x8];
        int (*GetRoot)(Panel*);
        byte pad788[0x7b8 - 0x788];
        void (*CellBounds)(Panel*, int, int, int&, int&, int&, int&);
        byte pad7C0[0x7d0 - 0x7c0];
        int (*ScrollWidth)(Panel*);
    }* methods;
    byte pad[0x280 - 8];
    Panel* tree;
    Column* columns;
    s64 capacity;
    s64 growth;
    int count;
    byte reserved[8];
    int header;
    int* rows;
    s64 rowCapacity;
    s64 rowGrowth;
    int rowCount;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
};
extern "C" void AddVisibleRows_14050B010(Panel*, int);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" void BaseLayout_1404C91E0(Panel*);
}

// @decomp va=0x14050ae00 symbol=TreeListLayout_14050AE00 status=cleaned name=TreeList::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeListLayout_14050AE00(Panel* self)
{
    self->rowCount = 0;
    if (self->rowGrowth >= 0)
    {
        if (self->rows)
        {
            auto* allocator = Memory_14D40B538;
            auto* rows = self->rows;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                rows = self->rows;
                Memory_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, rows);
            self->rows = nullptr;
        }
        self->rowCapacity = 0;
    }

    if (self->tree && self->tree->methods->GetRoot(self->tree) != -1)
        AddVisibleRows_14050B010(self, self->tree->methods->GetRoot(self->tree));
    int width;
    {
        int w, h;
        self->GetSize(w, h);
        unsigned saved;
        _addcarry_u32(0, w, 0, &saved);
        width = saved;
    }
    width -= self->methods->ScrollWidth(self);
    int x = 0;
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        self->columns[i].left = x + 1;
        int columnWidth = self->columns[i].width;
        if (i == count - 1)
        {
            unsigned result;
            _subborrow_u32(0, _mm_cvtsi128_si32(_mm_cvtsi32_si128(width - 1)) - x, 2, &result);
            columnWidth = int(result);
        }
        self->columns[i].right = x + columnWidth - 2;
        x += columnWidth;
    }

    if (self->tree && self->count > 0)
    {
        int left, top, right, bottom;
        self->methods->CellBounds(self, 0, -1, left, top, right, bottom);
        top = self->header;
        int width2, height2;
        self->GetSize(width2, height2);
        SetBounds_1404C3930(self->tree, left, top, right - left, height2 - top);
    }
    BaseLayout_1404C91E0(self);
}
