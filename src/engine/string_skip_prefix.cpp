#include "tier0/pointer_bits.h"
extern "C" int ToLower_1411BC5AC(int character);

// @decomp va=0x14047c440 symbol=SkipPrefix_14047C440 status=cleaned name=V_stristrPrefix subsys=engine_core
extern "C" DECOMP_NOINLINE const char* SkipPrefix_14047C440(const char* text, const char* prefix)
{
    const u64 offset = reinterpret_cast<u64>(prefix) - reinterpret_cast<u64>(text);
    for (;;)
    {
        const char prefixChar = *reinterpret_cast<const char*>(reinterpret_cast<u64>(text) + offset);
        if (!prefixChar)
            return text;

        const int textChar = *text;
        const int foldedPrefix = ToLower_1411BC5AC(prefixChar);
        const int foldedText = ToLower_1411BC5AC(textChar);
        _ReadWriteBarrier();
        ++text;
        if (foldedText == foldedPrefix)
            continue;
        return nullptr;
    }
}
