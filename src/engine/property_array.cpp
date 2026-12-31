#include "tier0/platform.h"

#include <intrin.h>

namespace
{
static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

FORCEINLINE u32 ThroughBitWord(u32 word)
{
    return static_cast<u32>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<s64>(word))));
}

struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            next = reinterpret_cast<const u32*>(reinterpret_cast<u64>(next) + sizeof(u32));
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    template<bool StageWord>
    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = (StageWord ? ThroughBitWord(word) : word) & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word = (StageWord ? ThroughBitWord(word) : word) >> bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

struct ArrayProperty
{
    int type;
    byte pad[20];
    ArrayProperty* element;
    byte reserved[8];
    unsigned elements;
};

struct RecvProperty
{
    int type, offset;
    byte reserved[0x30];
    RecvProperty* element;
    void (*lengthProxy)(void*, int, int);
    byte pad[16];
    int stride;
};

struct DecodeContext
{
    byte values[0x38];
    RecvProperty* receive;
    int index, objectId, flags;
    void* object;
    byte* destination;
    ArrayProperty* property;
    MessageReader* reader;
};

struct PropertyType
{
    void (*decode)(DecodeContext*);
    void* reserved[2];
    void (*skip)(ArrayProperty*, MessageReader*);
    void* pad[2];
};
extern "C" PropertyType g_Types_141716FF0[];

static_assert(offsetof(ArrayProperty, elements) == 0x28, "Element count offset");
static_assert(sizeof(PropertyType) == 0x30, "Decoder stride");

template<bool StageWord>
FORCEINLINE int ReadCount(ArrayProperty* property, MessageReader* reader)
{
    unsigned count = property->elements;
    int bits = 0;
    while (count >>= 1)
        ++bits;
    return reader->Read<StageWord>(bits + 1);
}
}

// @decomp va=0x140217b70 symbol=DecodeArrayCount_140217B70 status=cleaned name=DecodeArrayCount_140217B70 subsys=engine_core
extern "C" DECOMP_NOINLINE void DecodeArrayCount_140217B70(void*, ArrayProperty* property, MessageReader* reader, unsigned* output)
{
    *output = ReadCount<false>(property, reader);
}

// @decomp va=0x140217d00 symbol=DecodeArrayProxy_140217D00 status=cleaned name=DecodeArrayProxy subsys=engine_core
extern "C" DECOMP_NOINLINE void DecodeArrayProxy_140217D00(DecodeContext* context)
{
    DecodeContext child;
    auto* element = context->property->element;
    child.object = context->object;
    child.objectId = context->objectId;
    child.index = context->index;
    child.flags = context->flags;
    child.destination = context->destination;
    child.receive = context->receive;
    child.reader = context->reader;
    child.property = element;

    int stride = 0;
    void (*proxy)(void*, int, int) = nullptr;
    if (context->receive)
    {
        child.receive = context->receive->element;
        child.destination += child.receive->offset;
        stride = context->receive->stride;
        proxy = context->receive->lengthProxy;
    }
    int count = ReadCount<true>(context->property, context->reader);
    if (proxy)
        proxy(context->object, context->objectId, count);
    for (child.index = 0; child.index < count; ++child.index)
    {
        g_Types_141716FF0[element->type].decode(&child);
        child.destination += stride;
    }
}

// @decomp va=0x140217f60 symbol=SkipArrayProperty_140217F60 status=cleaned name=SkipArrayProperty_140217F60 subsys=engine_core

extern "C" DECOMP_NOINLINE void SkipArrayProperty_140217F60(ArrayProperty* property, MessageReader* reader)
{
    ArrayProperty* element = property->element;
    int count = ReadCount<false>(property, reader);
    for (int i = 0; i < count; ++i)
        g_Types_141716FF0[element->type].skip(element, reader);
}
