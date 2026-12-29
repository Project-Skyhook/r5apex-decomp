// @decomp-ltcg
// Resize the bit vector, preserving its existing bits and clearing newly allocated words.
#include "tier0/platform.h"

namespace DynamicBitVector
{
struct Bits
{
    int bitCount;
    int wordCount;
    unsigned small;
    unsigned reserved;
    unsigned* words;
};
struct Heap
{
    struct Table
    {
        void* reserved;
        void* (*Allocate)(Heap*, size_t);
        void* reserved2;
        void* (*Resize)(Heap*, void*, size_t);
        void* reserved3;
        void (*Free)(Heap*, void*);
    }* table;
};
extern "C" Heap* heap_14D40B538;
extern "C" const unsigned masks_1413E77E0[];
extern "C" Heap* GetHeap_140462930();
extern "C" void ReleaseWords_140D27400(Bits*);
extern "C" void AllocateWords_140D27390(Bits*, int);
extern "C" void ClearBytes_14119FFD0(void*, int, size_t);

static FORCEINLINE Heap* Allocator()
{
    Heap* heap = heap_14D40B538;
    if (!heap)
        heap_14D40B538 = heap = GetHeap_140462930();
    return heap;
}
}
using namespace DynamicBitVector;

// @decomp va=0x140d0fff0 symbol=ResizeBitVector_140D0FFF0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResizeBitVector_140D0FFF0(Bits* self, int count)
{
    int words = (count + 31) / 32;
    bool clear = false;
    if (words != self->wordCount)
    {
        if (self->words)
        {
            if (!words)
            {
                ReleaseWords_140D27400(self);
            }
            else if (self->words == &self->small)
            {
                if (words != 1)
                {
                    auto* heap = Allocator();
                    self->words = static_cast<unsigned*>(heap->table->Allocate(heap, static_cast<size_t>(words) * sizeof(unsigned)));
                    *self->words = self->small;
                }
            }
            else if (words == 1)
            {
                self->small = *self->words;
                auto* heap = Allocator();
                heap->table->Free(heap, self->words);
                self->words = &self->small;
            }
            else
            {
                auto* heap = Allocator();
                self->words = static_cast<unsigned*>(heap->table->Resize(heap, self->words, static_cast<size_t>(words) * sizeof(unsigned)));
            }
            int oldBits = self->bitCount;
            if (count >= oldBits)
            {
                unsigned* end = self->words + self->wordCount;
                end[-1] &= masks_1413E77E0[oldBits % 32];
                ClearBytes_14119FFD0(self->words + self->wordCount, 0,
                    static_cast<size_t>(words - self->wordCount) * sizeof(unsigned));
            }
        }
        else
        {
            AllocateWords_140D27390(self, words);
            clear = true;
        }
        self->wordCount = words;
        if (clear && self->words)
            ClearBytes_14119FFD0(self->words, 0, static_cast<size_t>(words) * sizeof(unsigned));
    }
    else if (count >= self->bitCount && self->words)
    {
        unsigned* end = self->words + self->wordCount;
        end[-1] &= masks_1413E77E0[self->bitCount % 32];
    }
    self->bitCount = count;
}

