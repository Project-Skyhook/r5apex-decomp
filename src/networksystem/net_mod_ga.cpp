// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct DrawState
{
    byte reserved[0x38a8];
    unsigned count;
    byte unused[0x500];
    unsigned layers;
    byte pad[0x2700];
};
struct Layout
{
    unsigned mode;
    byte reserved[20];
    void* scratch;
};
struct DrawList
{
    byte reserved[24];
    float dimensions[2];
};
struct DrawInstance
{
    DrawList* list;
    byte reserved[16];
    DrawState* state;
    byte pad[40];
    byte hidden, unused, disabled;
    byte gap[13];
    Layout* layout;
};
struct DrawBatch
{
    u16 index;
    byte slot, flags;
    unsigned end;
    void* data[3];
};
struct DrawBuffer
{
    DrawBatch* batches;
    unsigned count, capacity;
    byte reserved[16];
    unsigned vertices;
    byte pad[12];
    unsigned commands;
    byte unused[12];
    unsigned end;
};
struct Context
{
    byte pad[16];
    u16 id, slots, written, count;
    DrawInstance* items[1];
};
extern "C" DrawBuffer* (*GetDrawBuffer_14C119AF0)(unsigned);
extern "C" void InitDrawLayout_1403006F0(Layout*);
extern "C" bool InitDrawInstance_1402FC670(Context*, DrawInstance*, __m128, __m128, __m128);
extern "C" int ExecuteDrawList_1402FCFF0(Context*, DrawInstance*, DrawBuffer*);
extern "C" byte g_DrawReady_14C03F10D[];
extern "C" __declspec(thread) unsigned g_ThreadIndex_8;
extern "C" u64 g_WorkerMask_167EDD9B8;
extern "C" volatile __int64 g_Workers_167EDD9C0[][2];
extern "C" volatile __int64 g_Asleep_167F4B600;
extern "C" void NotifyWorkers_14045A160(u64);

template<bool StageFinished>
static FORCEINLINE void Signal()
{
    _mm_mfence();
    u64 pending = g_WorkerMask_167EDD9B8;
    if (!pending) return;
    pending &= ~(1ull << g_ThreadIndex_8);
    if (!StageFinished && !pending) return;
    u64 awake = 0;
    alignas(16) __int64 callback[2];
    if (!StageFinished || pending) do
    {
        u64 bit = pending & -pending;
        pending -= bit;
        unsigned long index;
        unsigned worker = _BitScanReverse64(&index, bit) ? index : ~0u;
        // Identical exchange and comparison values leave the worker entry unchanged.
        _InterlockedCompareExchange128(g_Workers_167EDD9C0[worker], callback[1], callback[0], callback);
        _ReadWriteBarrier();
        auto test = reinterpret_cast<bool (*)(void*)>(callback[0]);
        if (test && test(reinterpret_cast<void*>(callback[1])))
            awake |= bit;
    } while (pending);
    if (StageFinished)
    {
        if (!awake) return;
        u64 notify = g_WorkerMask_167EDD9B8 & awake;
        if (notify)
            NotifyWorkers_14045A160(_InterlockedAnd64(&g_Asleep_167F4B600, ~notify) & notify);
    }
    else if (awake && (awake &= g_WorkerMask_167EDD9B8))
        NotifyWorkers_14045A160(_InterlockedAnd64(&g_Asleep_167F4B600, ~awake) & awake);
}
}

// @decomp va=0x1402fd300 symbol=BuildDrawBatches_1402FD300 status=cleaned name=BuildDrawBatches subsys=network
extern "C" DECOMP_NOINLINE void BuildDrawBatches_1402FD300(Context* ctx)
{
    if (ctx->count)
    {
        DrawBuffer* buffer = GetDrawBuffer_14C119AF0(ctx->id);
        buffer->batches = reinterpret_cast<DrawBatch*>(&ctx->items[ctx->count]);
        buffer->capacity = unsigned(ctx->slots - ctx->count) >> 2;
        buffer->count = 0;
        buffer->vertices = 0;
        buffer->end = 0;
        buffer->commands = 0;
        for (unsigned i = 0; i < ctx->count; ++i)
        {
            DrawInstance* item = ctx->items[i];
            if (item->disabled || item->hidden) continue;
            __m128 scratch[0xc00];
            Layout* layout = item->layout;
            if (layout->mode == 2)
            {
                layout->scratch = scratch;
                InitDrawLayout_1403006F0(layout);
            }
            DrawState state;
            item->state = &state;
            DrawList* list = item->list;
            __m128 origin = _mm_setzero_ps();
            __m128 axes = _mm_set_ps(1, 0, 0, 1);
            __m128 size = _mm_shuffle_ps(_mm_set_ss(list->dimensions[0]), _mm_set_ss(list->dimensions[1]),0);
            if (!InitDrawInstance_1402FC670(ctx, item, size, axes, origin)) continue;
            state.count = state.count > 64 ? 64 : state.count;
            state.layers = state.layers > 8 ? 8 : state.layers;
            DrawBatch& batch = buffer->batches[buffer->count];
            batch.index = u16(i);
            batch.end = buffer->end;
            batch.data[0] = nullptr;
            batch.data[1] = nullptr;
            batch.data[2] = nullptr;
            batch.slot = 255;
            batch.flags = 255;
            int result = ExecuteDrawList_1402FCFF0(ctx, item, buffer);
            if (buffer->count == buffer->capacity) break;
            DrawBatch& last = buffer->batches[buffer->count];
            if (last.end != buffer->end)
            {
                last.end = buffer->end;
                if (++buffer->count == buffer->capacity) break;
            }
            if (!result) break;
        }
        ctx->written = u16(buffer->count);
    }
    ++g_DrawReady_14C03F10D[ctx->id];
    Signal<false>();
}

extern "C" byte g_StageFinished_14C03F134[13];

// @decomp va=0x1402fda10 symbol=FinishUIStage_1402FDA10 status=cleaned name=sub_1402fda10 subsys=network
extern "C" DECOMP_NOINLINE void FinishUIStage_1402FDA10(u16 stage)
{
    ++g_StageFinished_14C03F134[stage];
    Signal<true>();
}
