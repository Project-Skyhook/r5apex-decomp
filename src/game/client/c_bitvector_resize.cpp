// @decomp-ltcg
#include "tier0/memalloc.h"

namespace
{
struct Bits
{
    u16 bitCount;
    u16 wordCount;
    unsigned small;
    unsigned* words;
};
extern "C" const unsigned masks_1413E77E0[];
extern "C" void ReleaseWords_1406B2D90(Bits*);
extern "C" void AllocateWords_1406B2D20(Bits*, int);
extern "C" void ClearBytes_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140697080 symbol=ResizeBitVector_140697080 status=cleaned name=ResizeBitVector subsys=client_entities
extern "C" DECOMP_NOINLINE void ResizeBitVector_140697080(Bits* self, int count, bool clear)
{
    int words = (count + 31) / 32;
    if (words != self->wordCount)
    {
        if (self->words)
        {
            if (!words)
            {
                ReleaseWords_1406B2D90(self);
            }
            else if (self->words == &self->small)
            {
                if (words != 1)
                {
                    auto* heap = MemAlloc_Get();
                    self->words = static_cast<unsigned*>(heap->AllocImpl(static_cast<size_t>(words) * sizeof(unsigned)));
                    *self->words = self->small;
                }
            }
            else if (words == 1)
            {
                self->small = *self->words;
                auto* heap = MemAlloc_Get();
                heap->FreeImpl(self->words);
                self->words = &self->small;
            }
            else
            {
                auto* heap = MemAlloc_Get();
                self->words = static_cast<unsigned*>(heap->ReallocImpl(self->words, static_cast<size_t>(words) * sizeof(unsigned)));
            }
            if (!clear && count >= self->bitCount)
            {
                unsigned* end = self->words + self->wordCount;
                end[-1] &= masks_1413E77E0[self->bitCount % 32];
                ClearBytes_14119FFD0(self->words + self->wordCount, 0,
                    static_cast<size_t>(words - self->wordCount) * sizeof(unsigned));
            }
        }
        else
        {
            AllocateWords_1406B2D20(self, words);
            clear = true;
        }
        self->wordCount = static_cast<u16>(words);
    }
    else if (!clear && count >= self->bitCount && self->words)
    {
        unsigned* end = self->words + self->wordCount;
        end[-1] &= masks_1413E77E0[self->bitCount % 32];
    }
    if (clear && self->words)
        ClearBytes_14119FFD0(self->words, 0, static_cast<size_t>(words) * sizeof(unsigned));
    self->bitCount = static_cast<u16>(count);
}
