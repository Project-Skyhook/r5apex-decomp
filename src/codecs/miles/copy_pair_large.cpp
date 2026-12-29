// Source Engine vscript (codecs/miles): Miles_CopyPair implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
static FORCEINLINE void Store(Value& dest, const Value& source)
{
    if (source.type & 0x08000000)
        ++source.object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
}

struct Pair { Value key, value; };
}

// @decomp va=0x1410610f0 symbol=Miles_CopyPair_1410610F0 status=cleaned name=Miles_CopyPair subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Pair* Miles_CopyPair_1410610F0(Pair* dest, const Pair* source)
{
    dest->key.tag = 0x01000001;
    std::memset(&dest->key.object, 0, sizeof(dest->key.object));
    dest->value.tag = 0x01000001;
    dest->value.object = nullptr;
    Store(dest->key, source->key);
    Store(dest->value, source->value);
    return dest;
}
