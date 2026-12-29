#include <intrin.h>
#include "tier0/platform.h"

namespace
{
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
    byte data[16];
    FORCEINLINE u64* Bits() { return reinterpret_cast<u64*>(this + 1); }
};
struct Scene
{
    byte pad[0x1d4];
    u32 flags;
    byte gap[0x210 - 0x1d8];
    View* view;
};
struct Queue { int value; byte pad[124]; };
extern "C"
{
extern Bucket Buckets_168CB4B20[28];
extern byte QueueIndex_14D4D975D;
extern Queue Queues_167EE1E2C[];
extern u32 Job_1693B4C4C;
extern void* Input_168CB4B10;
extern void* Output_168CB4B18;
extern View* View_1693B4B90;
extern u32* Indices_1693B4C20;
int Submit_14045D0B0(byte, int, void*, void*, u64, bool, int);
void Wait_14045BF20(int, void*, u64);
void* Clear_14119FFD0(void*, int, size_t);
void Update_140914D80(View*);
void Complete_140914AB0(View*);
void Finish_140912280(Scene*);
}
}

// @decomp va=0x140919a50 symbol=BatchBits_140919A50 status=cleaned name=CollectBatchBits subsys=client_entities
extern "C" DECOMP_NOINLINE void BatchBits_140919A50(Scene* self, void* input, void* output)
{
    for (int i = 0; i < 28; ++i)
        Buckets_168CB4B20[i].count = 0;
    View* view = self->view;
    Input_168CB4B10 = input;
    Output_168CB4B18 = output;
    View_1693B4B90 = view;
    byte queue = QueueIndex_14D4D975D;
    int handle = Submit_14045D0B0(queue, 0, nullptr, nullptr, Job_1693B4C4C, false, Queues_167EE1E2C[queue].value);
    Wait_14045BF20(handle, nullptr, ~0ull);
    u64* bits = view->Bits();
    Clear_14119FFD0(bits, 0, sizeof(u64) * view->words);
    const u32* indices = Indices_1693B4C20;
    Bucket* bucket = Buckets_168CB4B20;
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
                u32 index = indices[k++];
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
