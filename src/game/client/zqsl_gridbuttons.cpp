// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}



struct Button : Object
{
    byte padding[0x770];
    int index;
};

struct Grid : Object
{
    byte padding[0x2d0];
    Button** data;
    s64 capacity, grow;
    int count;
    Object* parent;
    byte gap[8];
    void* style;
    int rows, columns, spacing, left, right, width, height;
    int unused, selection;
    byte gap2[0x350 - 0x334];
    bool flags;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nAllocationCount = prior - prior % nGrowSize + nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Button**& storage = data;
        if (storage)
            data = static_cast<Button**>(Memory()->Reallocate(storage, capacity * sizeof(Button*)));
        else
        {
            size_t bytes = nNew * sizeof(Button*);
            data = static_cast<Button**>(Memory()->Allocate(bytes));
        }
    }
};


extern "C"
{
    void Width_1404C8CD0(Grid*, int);
    void Height_1404C8D80(Grid*, int);
    void Format_14047CBE0(char*, int, const char*, ...);
    Button* Create_14092EA00(void*, Object*, const char*, int, bool);
    void Apply_140938EE0(Button*, void*);
    void Up_1404D3730(Button*, Button*);
    void Down_1404D37B0(Button*, Button*);
    void Left_1404D3830(Button*, Button*);
    void Right_1404D38B0(Button*, Button*);
}
}

// @decomp va=0x14092fde0 symbol=ResizeGrid_14092FDE0 status=cleaned name=ResizeButtonGrid subsys=client_entities
extern "C" DECOMP_NOINLINE void ResizeGrid_14092FDE0(Grid* grid, int limit, int rows, int columns)
{
    while (grid->count > limit)
    {
        Button* button = grid->data[static_cast<volatile int&>(grid->count) - 1];
        if (button)
            Call<0x128, void>(button, 1);
        --grid->count;
        _ReadWriteBarrier();
    }
    if (rows > 0 && columns > 0)
    {
        grid->rows = rows;
        grid->columns = columns;
        Width_1404C8CD0(grid, grid->width * columns + (columns - 1) * grid->spacing + grid->right + grid->left);
        Height_1404C8D80(grid, grid->height * grid->rows + (grid->rows - 1) * grid->spacing);
    }
    while (grid->count < limit)
    {
        char name[32];
        Format_14047CBE0(name, sizeof(name), "GridButton%d", grid->count);
        void* memory = Memory()->Allocate(0x780);
        Button* button = memory ? Create_14092EA00(memory, grid->parent, name, grid->count, grid->flags) : nullptr;
        Apply_140938EE0(button, grid->style);
        Call<0x1b0, void>(button, grid);
        if (!grid->count)
            Call<0x248, void>(button, 1);
        else
        {
            int index = button->index;
            if (index / grid->columns >= 1)
            {
                Up_1404D3730(button, grid->data[index - grid->columns]);
                Down_1404D37B0(grid->data[index - grid->columns], button);
            }
            if (index % grid->columns)
            {
                Left_1404D3830(button, grid->data[index - 1]);
                Right_1404D38B0(grid->data[index - 1], button);
            }
        }
        int old = grid->count;
        s64 increase = old + 1 - grid->capacity;
        if (increase > 0)
            grid->EnsureCapacity(grid->capacity + increase);
        ++grid->count;
        grid->data[old] = button;
    }
    grid->selection = -1;
    Call<0x240, void>(grid, 0, 0);
}
