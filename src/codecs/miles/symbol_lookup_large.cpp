// Source Engine vscript (codecs/miles): Miles_FindSymbol implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Compiler { u8 reserved[0x390]; VM* vm; };
extern "C" bool Lookup_140B373C0(void*, const Value*, Value*);

static FORCEINLINE bool Find(Compiler* self, const Value* key, Value* out, int offset, Value& copy)
{
    copy = *key;
    u32 ref = copy.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(copy).object;
    if (ref)
        ++object->refs;
    bool found = Lookup_140B373C0(*reinterpret_cast<void**>(self->vm->shared->pad + offset), &copy, out);
    if (ref && --object->refs == 0)
        object->Release();
    return found;
}
}

// @decomp va=0x141078d80 symbol=Miles_FindSymbol_141078D80 status=cleaned name=Miles_FindSymbol subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_FindSymbol_141078D80(Compiler* self, const Value* key, Value* out)
{
    Value copy;
    if (Find(self, key, out, 0x4188, copy))
        return true;
    if (Find(self, key, out, 0x4120, copy))
        return true;
    return Find(self, key, out, 0x40e0, copy) != false;
}
