#pragma once

#include "tier0/memalloc.h"
#include <intrin.h>

namespace ScriptPreEntity
{
template <typename Ret, typename Obj, typename... Args>
static FORCEINLINE Ret Invoke(Obj* object, unsigned slot, Args... args)
{
    void** table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Ret (*)(Obj*, Args...)>(table[slot])(object, args...);
}

struct Buffer
{
    Buffer();
    ~Buffer();
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

FORCEINLINE Buffer::Buffer()
{
    _mm_store_si128(reinterpret_cast<__m128i*>(&data), _mm_setzero_si128());
    grow = 0;
    error = flags = 0;
    swap = bigEndian = false;
    get = 0;
    put = 0;
    tabs = 0;
    offset = 0;
    maxPut = 0;
    getOverflow = GetOverflow_1401F9930;
    putOverflow = PutOverflow_14047F000;
}

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0 && data)
        MemAlloc_Get()->FreeImpl(data);
}

extern "C" void RawBufVec_DetachGrow(Buffer*, int);
extern "C" void EnsureByteCapacity_1401C78E0(Buffer*, s64);
extern "C" void UtlBuffer_Clear_14047F070(Buffer*, int);

struct alignas(8) SaveLength { int bytes; };

static FORCEINLINE void WriteTable(SaveLength& length, void* writer, void* stream, Buffer* buffer)
{
    s64 target = 0x100001;
    if (buffer->grow < 0)
    {
        if ((buffer->flags & 2) && buffer->capacity < target)
            RawBufVec_DetachGrow(buffer, 0);
        else
            target = 0x100000;
    }
    EnsureByteCapacity_1401C78E0(buffer, target);
    struct BfWrite
    {
        void* data;
        s32 bytes;
        s32 bits;
        s32 curBit;
        bool overflow;
        bool assertOnOverflow;
        u8 pad[2];
        u64 extra;
    } bf;
    bf.data = buffer->data;
    bf.overflow = false;
    bf.assertOnOverflow = true;
    bf.extra = 0;
    bf.bytes = 0x100000;
    bf.bits = 0x800000;
    bf.curBit = 0;
    Invoke<void>(writer, 16, &bf);
    length.bytes = (bf.curBit + 7) >> 3;
    Invoke<void>(stream, 12, &length.bytes, 1);
    Invoke<void>(stream, 18, buffer->data, length.bytes);
    buffer->get = 0;
    buffer->put = 0;
    buffer->error = 0;
    buffer->offset = 0;
    buffer->maxPut = -1;
    UtlBuffer_Clear_14047F070(buffer, 0);
}

}
