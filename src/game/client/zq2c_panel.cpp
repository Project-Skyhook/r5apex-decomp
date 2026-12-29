#include "tier0/platform.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[13];
        void (*SetDrawColor)(Surface*, unsigned);
        void* reserved1[2];
        void (*FillRect)(Surface*, int, int, int, int);
        void* reserved2[7];
        void (*SetTextColor)(Surface*, unsigned);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
static const int kCornerOffsets[8] = { 0, 1, 2, 3, 4, 6, 9, 10 };

static FORCEINLINE int Min(int a, int b) { return a >= b ? b : a; }
static FORCEINLINE int Max(int a, int b) { return a <= b ? b : a; }

template<bool right, bool bottom>
static FORCEINLINE void DrawCorner(int width, int height)
{
    // Read the same curve from opposite ends for the x and y bounds.
    size_t yAddress = reinterpret_cast<size_t>(kCornerOffsets + 6);
    const int* xs = kCornerOffsets;
    for (int i = 0; i < 7; ++i, ++xs, yAddress -= sizeof(int))
    {
        const int* ys = reinterpret_cast<const int*>(yAddress);
        int x1 = right ? width - xs[1] : xs[1];
        int x0 = right ? width - xs[0] : xs[0];
        int y1 = bottom ? height - ys[1] : ys[1];
        int y0 = bottom ? height - ys[0] : ys[0];
        g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, Min(x0, x1),
            bottom ? height - 10 : Max(y0, y1), Max(x0, x1), bottom ? Min(y0, y1) : 10);
    }
}
}

// @decomp va=0x14074d740 symbol=DrawRoundedPanel_14074D740 status=cleaned name=DrawRoundedPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawRoundedPanel_14074D740(unsigned color, int width, int height)
{
    g_Surface_14D40B3B0->methods->SetDrawColor(g_Surface_14D40B3B0, color);
    g_Surface_14D40B3B0->methods->SetTextColor(g_Surface_14D40B3B0, color);
    DrawCorner<false, false>(width, height);
    DrawCorner<true, false>(width, height);
    DrawCorner<true, true>(width, height);
    DrawCorner<false, true>(width, height);
    g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, 0, 10, 10, height - 10);
    g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, 10, 0, width - 10, height);
    g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, width - 10, 10, width, height - 10);
}
