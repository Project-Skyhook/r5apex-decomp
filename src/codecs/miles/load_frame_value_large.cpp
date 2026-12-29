// Source Engine vscript (codecs/miles): Miles_LoadStackValue implementation.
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
static FORCEINLINE void Retain(Value& copy, const Value& source)
{
    if (source.type & 0x08000000)
        ++source.object->refs;
    copy = source;
}
}

// @decomp va=0x141066430 symbol=Miles_LoadStackValue_141066430 status=cleaned name=Miles_LoadStackValue subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_LoadStackValue_141066430(VM* vm, int index)
{
    auto* shared = reinterpret_cast<Shared*>(vm->shared);
    Value source;
    if (shared->local)
        Retain(source, shared->active->values[index]);
    else
        Retain(source, shared->frame->values[u32(index)]);
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
    if (ref && --object->refs == 0)
        object->Release();
    return 0;
}
