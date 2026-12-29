#include "tier0/platform.h"

namespace
{
template<size_t Size>
struct Block
{
    int first, second;
    byte rest[Size - 8];

    static FORCEINLINE void Copy(Block* destination, const Block* source)
    {
        if (source)
        {
            int a = destination->first;
            int b = destination->second;
            *destination = *source;
            destination->first = a;
            destination->second = b;
        }
    }
};
struct State
{
    byte header[0x70];
    Block<76>* a;
    Block<136>* b;
    Block<152>* c;
    Block<416>* d;
    Block<20>* e;
    Block<40>* f;
    Block<204>* g;
};
}

// @decomp va=0x1402d01d0 symbol=CopyState_1402D01D0 status=cleaned name=CopyState subsys=network
extern "C" DECOMP_NOINLINE void CopyState_1402D01D0(State* __restrict dst, const State* src)
{
    // Retain the destination storage when copying the state header.
    auto* __restrict a = dst->a;
    auto* __restrict b = dst->b;
    auto* __restrict c = dst->c;
    auto* __restrict d = dst->d;
    auto* __restrict e = dst->e;
    auto* __restrict f = dst->f;
    auto* __restrict g = dst->g;

    *dst = *src;
    if (src->a) *a = *src->a;
    if (src->b) *b = *src->b;
    Block<152>::Copy(c, src->c);
    Block<416>::Copy(d, src->d);
    Block<40>::Copy(f, src->f);
    Block<20>::Copy(e, src->e);
    Block<204>::Copy(g, src->g);

    dst->a = a;
    dst->b = b;
    dst->c = c;
    dst->d = d;
    dst->e = e;
    dst->f = f;
    dst->g = g;
}
