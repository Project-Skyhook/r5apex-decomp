#pragma once

#include "tier0/platform.h"
#include <intrin.h>

namespace NetMessageWriter
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" void WriteSigned_14046D090(Writer*, int, int);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);

static FORCEINLINE void WriteFlag(Writer* writer, byte value)
{
    if (writer->position + 1 > writer->bits)
    {
        writer->overflow = true;
        return;
    }
    if (writer->overflow)
        return;
    auto* base = reinterpret_cast<byte*>(writer->data);
    s64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(writer->position)) >> 3;
    u64 addr;
    _addcarry_u64(0, uintptr_t(base), index, &addr);
    byte& dest = *reinterpret_cast<byte*>(addr);
    if (value)
        dest |= 1u << (writer->position & 7);
    else
        dest &= ~(1u << (writer->position & 7));
    ++writer->position;
}
}
