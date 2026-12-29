// Source Engine vscript (codecs/miles): Miles_Trim implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" int GetSize_1410615D0(VM*, u32);
extern "C" int IsSpace_1411BB02C(int);
extern "C" void PushString_141061A50(VM*, const char*, int);
}

// @decomp va=0x14105fde0 symbol=Miles_Trim_14105FDE0 status=cleaned name=Miles_Trim subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_Trim_14105FDE0(VM* vm)
{
    Value& source = vm->args[1];
    const char* text = static_cast<volatile Value&>(source).stringObject + 0x40;
    u32 type = source.type;
    int count;
    switch (int(type))
    {
    case 0x08000010:
    case 0x08000400:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x30);
        break;
    case 0x08000040:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x50);
        break;
    case 0x0a000020:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x54);
        break;
    case 0x0a000080:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x48);
        break;
    default:
        count = GetSize_1410615D0(vm, type);
    }
    const char* start = text;
    u8 ch;
    while ((ch = static_cast<u8>(*start)) != 0 && IsSpace_1411BB02C(ch))
        ++start;
    if (count)
    {
        const char* end = text + count - 1;
        while (end != text && IsSpace_1411BB02C(static_cast<u8>(*end)))
            --end;
        text = end + 1;
    }
    PushString_141061A50(vm, start, int(text - start));
    return 1;
}
