#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Backend
{
    const void* const* methods;

    template<class... Args>
    FORCEINLINE void Dispatch(size_t slot, Args... args)
    {
        using Method = void (*)(Backend*, Args...);
        reinterpret_cast<Method>(methods[slot])(this, args...);
    }
};

struct QueueContext
{
    byte pad[0x100];
    Backend* backend;
    byte pad108[0xb0];
    int first, capacity, current;
    int base, count, next;
};

struct DrawData
{
    byte pad[16];
    int offset;
};

struct Rect;
struct DrawBatch
{
    int offset;
    byte pad04[0x44];
    void* buffer;
    byte pad50[0x20];
};
}

// @decomp va=0x1403cdcc0 size=62 symbol=Exec_1403CDCC0 status=cleaned
extern "C" DECOMP_NOINLINE void Exec_1403CDCC0(QueueContext* self, DrawData* data, int* index)
{
    if (self->current == -1 || self->next == -1)
        return;
    data->offset += self->current - self->first;
    *index += self->next - self->base;
    self->backend->Dispatch(89, data, index);
}

// @decomp va=0x1403cdd00 size=62 symbol=Exec_1403CDD00 status=cleaned
extern "C" DECOMP_NOINLINE void Exec_1403CDD00(QueueContext* self, DrawData* data, int* index, int mode, Rect* rect)
{
    if (self->current == -1 || self->next == -1)
        return;
    data->offset += self->current - self->first;
    *index += self->next - self->base;
    self->backend->Dispatch(90, data, index, mode, rect);
}

// @decomp va=0x1403cdd40 size=38 symbol=Exec_1403CDD40 status=cleaned
extern "C" DECOMP_NOINLINE void Exec_1403CDD40(QueueContext* self, DrawData* data, void* input, int mode, Rect* rect)
{
    if (self->current == -1)
        return;
    data->offset += self->current - self->first;
    self->backend->Dispatch(91, data, input, mode, rect);
}

// @decomp va=0x1403cdd70 size=38 symbol=Exec_1403CDD70 status=cleaned
extern "C" DECOMP_NOINLINE void Exec_1403CDD70(QueueContext* self, void* data, int slot, int* index, Rect* rect)
{
    if (self->next == -1)
        return;
    *index += self->next - self->base;
    self->backend->Dispatch(92, data, slot, index, rect);
}

// @decomp va=0x1403cdda0 size=62 symbol=Exec_1403CDDA0 status=cleaned
extern "C" DECOMP_NOINLINE void Exec_1403CDDA0(QueueContext* self, DrawData* data, int* index, void* target, Rect* rect, int mode)
{
    if (self->current == -1 || self->next == -1)
        return;
    data->offset += self->current - self->first;
    *index += self->next - self->base;
    self->backend->Dispatch(93, data, index, target, rect, mode);
}

// @decomp va=0x1403cdde0 size=17 symbol=Exec_1403CDDE0 status=cleaned
extern "C" DECOMP_NOINLINE void Exec_1403CDDE0(QueueContext* self, void* target, int slot, const void* value)
{
    self->backend->Dispatch(94, target, slot, value);
}

// @decomp va=0x1403cde00 size=42 symbol=Dispatch_1403CDE00 status=cleaned
extern "C" DECOMP_NOINLINE void Dispatch_1403CDE00(QueueContext* self, DrawData* data, const Rect* rect)
{
    data->offset += self->current - self->first;
    if (self->current == -1)
        return;
    self->backend->Dispatch(95, data, rect);
}

// @decomp va=0x1403cde30 size=51 symbol=Dispatch_1403CDE30 status=cleaned
extern "C" DECOMP_NOINLINE void Dispatch_1403CDE30(QueueContext* self, DrawData* data, const Rect* rect, int index, byte enabled)
{
    data->offset += self->current - self->first;
    if (self->current == -1)
        return;
    self->backend->Dispatch(97, data, rect, index, enabled);
}

// @decomp va=0x1403cde70 size=42 symbol=Dispatch_1403CDE70 status=cleaned
extern "C" DECOMP_NOINLINE void Dispatch_1403CDE70(QueueContext* self, DrawData* data, const Rect* rect)
{
    data->offset += self->current - self->first;
    if (self->current == -1)
        return;
    self->backend->Dispatch(98, data, rect);
}

// @decomp va=0x1403cdea0 size=42 symbol=Dispatch_1403CDEA0 status=cleaned
extern "C" DECOMP_NOINLINE void Dispatch_1403CDEA0(QueueContext* self, DrawData* data, const Rect* rect)
{
    data->offset += self->current - self->first;
    if (self->current == -1)
        return;
    self->backend->Dispatch(99, data, rect);
}

// @decomp va=0x1403cded0 size=51 symbol=Dispatch_1403CDED0 status=cleaned
extern "C" DECOMP_NOINLINE void Dispatch_1403CDED0(QueueContext* self, DrawData* data, const Rect* rect, int index, byte enabled)
{
    data->offset += self->current - self->first;
    if (self->current == -1)
        return;
    self->backend->Dispatch(101, data, rect, index, enabled);
}

// @decomp va=0x1403cdf10 size=42 symbol=Dispatch_1403CDF10 status=cleaned
extern "C" DECOMP_NOINLINE void Dispatch_1403CDF10(QueueContext* self, DrawData* data, const Rect* rect)
{
    data->offset += self->current - self->first;
    if (self->current == -1)
        return;
    self->backend->Dispatch(102, data, rect);
}

// @decomp va=0x1403cdf40 size=42 symbol=Dispatch_1403CDF40 status=cleaned
extern "C" DECOMP_NOINLINE void Dispatch_1403CDF40(QueueContext* self, DrawData* data, const Rect* rect)
{
    data->offset += self->current - self->first;
    if (self->current == -1)
        return;
    self->backend->Dispatch(103, data, rect);
}

extern "C" void SwapSharedTexHandles_1403e4fe0();

// @decomp va=0x1403cf6e0 size=5 symbol=QueueSwapSharedTextures status=cleaned
extern "C" DECOMP_NOINLINE void QueueSwapSharedTextures()
{
    SwapSharedTexHandles_1403e4fe0();
}

// @decomp va=0x1403cf6f0 size=96 symbol=QueueDispatchBatch179 status=cleaned
extern "C" DECOMP_NOINLINE void QueueDispatchBatch179(QueueContext* self, unsigned count, DrawBatch* items)
{
    if (!items->buffer)
    {
        if (self->current == -1 || self->next == -1)
            return;
        _ReadBarrier();
        for (size_t i = 0; i < count; ++i)
            items[i].offset += self->next - self->base;
    }
    self->backend->Dispatch(179, count, items);
}

// @decomp va=0x1403cf750 size=96 symbol=QueueDispatchBatch180 status=cleaned
extern "C" DECOMP_NOINLINE void QueueDispatchBatch180(QueueContext* self, unsigned count, DrawBatch* items)
{
    if (!items->buffer)
    {
        if (self->current == -1 || self->next == -1)
            return;
        _ReadBarrier();
        for (size_t i = 0; i < count; ++i)
            items[i].offset += self->next - self->base;
    }
    self->backend->Dispatch(180, count, items);
}
