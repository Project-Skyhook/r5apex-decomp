#include <cstring>
// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/platform.h"

namespace
{
struct BitReader
{
    const char* debugName;
    bool overflow;
    ptrdiff_t bits;
    size_t bytes;
    u32 word;
    u32 available;
    const u32* next;
    const u32* end;
    const byte* data;

    FORCEINLINE u32 GrabNextDWord(u32& validBits)
    {
        if (next == end)
        {
            const u32* after = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(next) + 4);
            validBits = available = 1;
            next = after;
            static_cast<volatile BitReader*>(this)->word = 0;
            return 0;
        }
        else if (next > end)
        {
            if (!overflow)
                overflow = true;
            word = 0;
            return 0;
        }
        else
        {
            u32 value;
            std::memcpy(&value, next, sizeof(value));
            next = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(next) + 4);
            static_cast<volatile BitReader*>(this)->word = value;
            return value;
        }
    }
};
}

// As in CBitRead::StartReading, non-null storage includes readable padding
// even for a zero-length payload. Seeking a null partial buffer reuses the
// reader's existing word and requires that word to be initialized.
// @decomp va=0x140479e60 symbol=BitRead_Seek status=cleaned name=CBitRead__Seek subsys=engine_core
extern "C" DECOMP_NOINLINE bool BitRead_Seek(BitReader* r, ptrdiff_t position)
{
    bool success = true;
    if (position < 0 || position > r->bits)
    {
        r->overflow = true;
        success = false;
        position = r->bits;
    }

    const ptrdiff_t head = r->bytes & 3;
    if (r->bytes < 4 || (head && position / 8 < head))
    {
        const byte* p = r->data;
        if (p)
        {
            r->word = *p++;
            if (head > 1)
                r->word |= *p++ << 8;
            if (head > 2)
                r->word |= *p++ << 16;
        }
        r->next = reinterpret_cast<const u32*>(p);
        r->word >>= position & 31;
        r->available = int((ptrdiff_t(head) << 3) - (position & 31));
    }
    else
    {
        const ptrdiff_t offset = position - head * 8;
        r->next = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(r->data) + (offset / 32) * 4 + head);
        u32 availableNow = 32;
        u32 value;
        if (r->data)
        {
            r->available = 32;
            value = r->GrabNextDWord(availableNow);
        }
        else
        {
            value = r->word = 0;
            availableNow = r->available = 1;
        }
        r->word = value >> (offset & 31);
        const ptrdiff_t remaining = 32 - (offset & 31);
        r->available = int(availableNow < remaining ? availableNow : remaining);
    }
    return success;
}
