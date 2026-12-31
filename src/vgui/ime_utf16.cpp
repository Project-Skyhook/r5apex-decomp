#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Utf16LineBuf
{
    u16 chars[0x40];
    u32 count;
};
}

// @decomp va=0x14039bc80 symbol=Ime_ReplaceInvalidUtf16 status=cleaned name=Ime_ReplaceInvalidUtf16 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Ime_ReplaceInvalidUtf16(Utf16LineBuf* buffer)
{
    u16 codeUnits[2];
    codeUnits[1] = 0;
    for (u8 index = 0; index < buffer->count; ++index)
    {
        auto& unit = buffer->chars[index];
        u16 code = unit;
        _ReadBarrier();
        u16* destination = &unit;
        codeUnits[0] = code;
        const volatile u16* next = codeUnits;
        while (code)
        {
            const u32 current = code;
            ++next;
            if (current - 0xd800 <= 0x7ff)
            {
                if (current >= 0xdc00 || static_cast<u32>(*next) - 0xdc00 > 0x3ff)
                {
                    *destination = 0x25a1;
                    break;
                }
                ++next;
            }
            code = *next;
        }
    }
}
