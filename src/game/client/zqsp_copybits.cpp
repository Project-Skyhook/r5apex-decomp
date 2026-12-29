#include <intrin.h>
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
struct Range { u32 start, count; };
struct Bucket
{
    Range ranges[32768];
    u32 count;
};
struct View
{
    byte pad[0x180cc];
    u32 words;
    byte data[8];
    bool copied;
    byte gap[7];
    FORCEINLINE u64* Bits() { return reinterpret_cast<u64*>(this + 1); }
};
struct Scene
{
    byte pad[0x1d4];
    u32 flags;
    byte gap[0x210 - 0x1d8];
    View* view;
};
struct Input
{
    byte pad[16];
    u32* indices;
};
extern "C"
{
extern Bucket Buckets_1685B4A90[28];
extern Object* System_14D415040;
extern Input* Input_1685B4A80;
extern void* Output_1685B4A88;
extern View* View_168CB4B00;
extern u32 BitCount_1693B4C4C;
void Collect_140919C60(int, int, int);
void* Copy_14119E100(void*, const void*, size_t);
void* Clear_14119FFD0(void*, int, size_t);
void Update_140914D80(View*);
void Complete_140914AB0(View*);
void Finish_140912280(Scene*);
}
}

// @decomp va=0x140919e80 symbol=CopyBits_140919E80 status=cleaned name=CopyBatchBits subsys=client_entities
extern "C" DECOMP_NOINLINE void CopyBits_140919E80(int id, Scene* self, Input* input, const u64* source, void* output)
{
    for (int i = 0; i < 28; ++i)
        Buckets_1685B4A90[i].count = 0;
    View* view = self->view;
    Input_1685B4A80 = input;
    Output_1685B4A88 = output;
    View_168CB4B00 = view;
    int index = Call<0x48, int>(System_14D415040);
    Collect_140919C60(id, Call<0x58, int>(System_14D415040, index), 0x1ff);
    u64* bits = view->Bits();
    u32 countToClear = static_cast<volatile u32&>(view->words);
    u32 size = BitCount_1693B4C4C;
    u32 rounded;
    _addcarry_u32(0, size, 63, &rounded);
    u32 words = rounded >> 6;
    view->copied = true;
    Clear_14119FFD0(bits, 0, sizeof(u64) * countToClear);
    Copy_14119E100(view->Bits() + view->words, source, sizeof(u64) * words);
    u32 last = _mm_cvtsi128_si32(_mm_cvtsi32_si128(words - 1));
    if (size & 63)
        view->Bits()[last + _mm_cvtsi128_si32(_mm_cvtsi32_si128(view->words))] &= ~(~0ull << (size & 63));
    Bucket* bucket = Buckets_1685B4A90;
    for (s64 remaining = 28; remaining; --remaining, ++bucket)
    {
        if (!bucket->count)
            continue;
        Range* range = bucket->ranges;
        u64 count = bucket->count;
        do
        {
            u32 k = range->start;
            u32 end;
            _addcarry_u32(0, range->count, k, &end);
            do
            {
                u32 index = input->indices[k++];
                bits[index >> 6] |= 1ull << (index & 63);
            } while (k != end);
            ++range;
        } while (--count);
    }
    if ((self->flags & 0xc0) != 0xc0)
    {
        Update_140914D80(view);
        Complete_140914AB0(view);
    }
    if (!(self->flags & 0x900))
        Finish_140912280(self);
}
