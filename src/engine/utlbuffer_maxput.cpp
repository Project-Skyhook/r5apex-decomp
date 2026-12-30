#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Buffer
{
    byte* data;
    s64 capacity;
    s64 grow, get, put;
    byte error, flags;
    s64 maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*overflow)(Buffer*, int);
};
}

// @decomp va=0x14047f070 symbol=UtlBuffer_SetMaxPut status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void UtlBuffer_SetMaxPut(Buffer* buffer, s64 pos)
{
    if (pos <= buffer->maxPut)
        return;
    if (!(buffer->flags & 8) && !(buffer->error & 1))
    {
        s64 put = buffer->put;
        if ((put < buffer->offset || buffer->capacity < put - buffer->offset + 1) && !buffer->overflow(buffer, 1))
        {
            buffer->error |= 1;
            _ReadWriteBarrier();
            buffer->error &= ~1;
        }
        else
            buffer->data[pos - buffer->offset] = 0;
    }
    buffer->maxPut = pos;
}

static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

// @decomp va=0x14047dca0 symbol=Buffer_EatWhiteSpace status=cleaned name=CUtlBuffer__EatWhiteSpace subsys=engine_core
extern "C" DECOMP_NOINLINE void Buffer_EatWhiteSpace(Buffer* b)
{
    if (!(b->flags & 1) || b->error)
        return;
    while (CheckGet(b, 1))
    {
        int c = b->data[b->get - b->offset];
        if (c < 9)
            return;
        if (c > 13 && c != 32)
            return;
        ++b->get;
    }
}

namespace
{
extern "C" bool CheckGet_14047E850(Buffer*, ptrdiff_t);
extern "C" long StrToLong_1411ADE6C(const char*, char**, int);

static FORCEINLINE int ParseByte(Buffer* buffer)
{
    ptrdiff_t count = 128;
    ptrdiff_t get = buffer->get;
    ptrdiff_t maxPut = buffer->maxPut;
    if (get < maxPut)
    {
        if (get + count > maxPut)
            count = maxPut - get;
        if (!(buffer->error & 2))
        {
            CheckGet_14047E850(buffer, count);
            buffer->error &= ~2;
            maxPut = buffer->maxPut;
            get = buffer->get;
        }
        ptrdiff_t available = maxPut - get;
        if (available < count)
            count = available;
        if (count)
        {
            u64 index;
            _subborrow_u64(0, get, buffer->offset, &index);
            u64 address;
            _addcarry_u64(0, index, uintptr_t(buffer->data), &address);
            char* begin = reinterpret_cast<char*>(address);
            char* end = begin;
            const long value = StrToLong_1411ADE6C(begin, &end, 10);
            const ptrdiff_t consumed = end - begin;
            if (consumed)
                buffer->get += consumed;
            return value;
        }
    }
    return 0;
}
}

// @decomp va=0x1401c1df0 symbol=UtlBuffer_ReadByte status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE byte UtlBuffer_ReadByte(Buffer* buffer)
{
    if (!(buffer->flags & 1))
    {
        if (!CheckGet(buffer, 1))
            return 0;
        byte value = buffer->data[buffer->get - buffer->offset];
        ++buffer->get;
        return value;
    }
    return byte(ParseByte(buffer));
}
