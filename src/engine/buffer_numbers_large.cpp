// Source Engine: CUtlBuffer text-mode numeric readers (u32, s16, u16, s32, float).

#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Buffer
{
    char* data;
    s64 capacity, grow;
    s64 get, put;
    u8 error, flags;
    s64 limit, offset;
    bool (*overflow)(Buffer*, s64);
};
}

extern "C" bool CheckGet_14047E850(Buffer*, s64);
extern "C" s32 ParseSigned_1411ADE3C(const char*, char**, int);
extern "C" u32 ParseUnsigned_1411ADE6C(const char*, char**, int);
extern "C" double ParseDouble_1411B2848(const char*, char**);

static FORCEINLINE s64 PeekNumber(Buffer* b)
{
    s64 size = 128;
    if (b->get >= b->limit)
        return 0;
    if (b->get + size > b->limit)
        size = b->limit - b->get;
    if (!(b->error & 2))
    {
        CheckGet_14047E850(b, size);
        b->error &= ~2;
    }
    const s64 remaining = b->limit - b->get;
    return remaining >= size ? size : remaining;
}

static FORCEINLINE float ParseFloat(const char* text, char** end, int)
{
    return static_cast<float>(ParseDouble_1411B2848(text, end));
}

template<class T, class R, R (*Parse)(const char*, char**, int)>
static FORCEINLINE bool ReadNumber(Buffer* b, T* out)
{
    if (!PeekNumber(b))
    {
        *out = 0;
        return false;
    }
    u64 address;
    _addcarry_u64(0, b->get - b->offset, reinterpret_cast<u64>(b->data), &address);
    char* start = reinterpret_cast<char*>(address);
    char* end = start;
    *out = static_cast<T>(Parse(start, &end, 10));
    const s64 consumed = end - start;
    if (consumed == 0)
        return false;
    b->get += consumed;
    return true;
}

// @decomp va=0x1401c1f80 symbol=Buffer_Read_u32_1401C1F80 status=cleaned name=Buffer_Read_u32_1401C1F80 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Buffer_Read_u32_1401C1F80(Buffer* b, u32* out)
{
    return ReadNumber<u32, u32, ParseUnsigned_1411ADE6C>(b, out);
}

// @decomp va=0x1401c2040 symbol=Buffer_Read_s16_1401C2040 status=cleaned name=Buffer_Read_s16_1401C2040 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Buffer_Read_s16_1401C2040(Buffer* b, s16* out)
{
    return ReadNumber<s16, s32, ParseSigned_1411ADE3C>(b, out);
}

// @decomp va=0x1401c2100 symbol=Buffer_Read_u16_1401C2100 status=cleaned name=Buffer_Read_u16_1401C2100 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Buffer_Read_u16_1401C2100(Buffer* b, u16* out)
{
    return ReadNumber<u16, u32, ParseUnsigned_1411ADE6C>(b, out);
}

// @decomp va=0x1401c3510 symbol=Buffer_Read_s32_1401C3510 status=cleaned name=Buffer_Read_s32_1401C3510 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Buffer_Read_s32_1401C3510(Buffer* b, s32* out)
{
    return ReadNumber<s32, s32, ParseSigned_1411ADE3C>(b, out);
}

// @decomp va=0x1401c35d0 symbol=Buffer_Read_float_1401C35D0 status=cleaned name=Buffer_Read_float_1401C35D0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Buffer_Read_float_1401C35D0(Buffer* b, float* out)
{
    return ReadNumber<float, float, ParseFloat>(b, out);
}
