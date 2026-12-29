// Source Engine vscript (codecs/miles): Miles_StoreStackValue implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Frame { u8 gap[0x48]; Value* values; };
struct InlineFrame { u8 gap[0x48]; Value values[1]; };
struct Shared
{
    u8 gap[0x4098];
    bool local;
    u8 pad[15];
    Frame* frame;
    void* reserved;
    InlineFrame* active;
};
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
}

// @decomp va=0x141066510 symbol=Miles_StoreStackValue_141066510 status=cleaned name=Miles_StoreStackValue subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_StoreStackValue_141066510(VM* vm, int index)
{
    Value& source = vm->stack[vm->top - 1];
    auto* shared = reinterpret_cast<Shared*>(vm->shared);
    if (shared->local)
        Store(shared->active->values[index], source);
    else
        Store(shared->frame->values[u32(index)], source);
    return 0;
}
