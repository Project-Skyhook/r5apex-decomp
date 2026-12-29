// Source Engine codecs/miles script VM: finalizes SQClass layout and inheritance tables.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Member
{
    Value value;
    Value attributes;
};

struct ScriptClass
{
    u8 pad[0x40];
    RefCounted* members;
    RefCounted* base;
    u8 gap[8];
    Member* fields;
    u32 fieldCount;
    u8 fieldPad[12];
    Member* methods;
    u32 methodCount;
    u8 methodPad[12];
    Value* metamethods;
    u32 metamethodCount;
    Value attributes;
};

extern "C" Value NullValue_142348B20;

static FORCEINLINE void Clear(Value& slot)
{
    u32 ref;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &ref);
    slot.tag = 0x01000001;
    if (ref)
    {
        RefCounted* old = slot.object;
        slot.object = nullptr;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = nullptr;
}
}

// @decomp va=0x141067c10 symbol=Miles_FinalizeClass_141067C10 status=cleaned name=SQClass::Finalize subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_FinalizeClass_141067C10(ScriptClass* self)
{
    if (NullValue_142348B20.type & 0x08000000)
        ++NullValue_142348B20.object->refs;
    ReplaceSlot(self->attributes, NullValue_142348B20);

    for (u32 i = 0; i < self->fieldCount; ++i)
    {
        Clear(self->fields[i].value);
        Clear(self->fields[i].attributes);
    }
    for (u32 i = 0; i < self->methodCount; ++i)
    {
        Clear(self->methods[i].value);
        Clear(self->methods[i].attributes);
    }
    for (u32 i = 0; i < self->metamethodCount; ++i)
        Clear(self->metamethods[i]);

    if (self->members)
    {
        if (--self->members->refs == 0)
            self->members->Release();
        self->members = nullptr;
    }
    if (self->base)
    {
        if (--self->base->refs == 0)
            self->base->Release();
        self->base = nullptr;
    }
}
