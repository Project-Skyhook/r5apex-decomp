// Source Engine codecs/miles: Miles_PushVariant implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Handle
{
    Value value;
    int refs;
};
#pragma pack(push, 4)
struct Variant
{
    union
    {
        float number;
        int integer;
        bool flag;
        char* string;
        Handle* handle;
        int vector[3];
    };
    u16 flags;
    short type;
};
#pragma pack(pop)
struct Vector { float x, y, z; };
extern "C" void PushFloat_141061DA0(VM*, float);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
extern "C" void PushVector_141061D30(VM*, const Vector*);
extern "C" void PushInteger_141061C70(VM*, int);
extern "C" void PushBoolean_141061CD0(VM*, bool);
extern "C" void PushObject_141065150(VM*, Value);
extern "C" Value NullValue_142348B20;
}

// @decomp va=0x141059a60 symbol=Miles_PushVariant_141059A60 status=cleaned name=Miles_PushVariant subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_PushVariant_141059A60(VM* vm, const Variant* input)
{
    switch (input->type)
    {
    case 1:
        PushFloat_141061DA0(vm, input->number);
        return;
    case 34:
        PushString_141061A50(vm, input->string ? input->string : "", -1);
        return;
    case 41:
        PushAsset_141061B50(vm, input->string ? input->string : "", -1);
        return;
    case 3:
    {
        Vector vector;
        memcpy(&vector, input->vector, sizeof(vector));
        PushVector_141061D30(vm, &vector);
        return;
    }
    case 5:
        PushInteger_141061C70(vm, input->integer);
        return;
    case 6:
        PushBoolean_141061CD0(vm, input->flag);
        return;
    case 35:
        if (input->handle)
        {
            PushObject_141065150(vm, input->handle->value);
            return;
        }
        break;
    case 8:
        _ReadWriteBarrier();
        break;
    }
    u32 index = vm->top++;
    Value& slot = vm->stack[index];
    if (NullValue_142348B20.type & 0x8000000)
        ++NullValue_142348B20.object->refs;
    ReplaceSlot(slot, NullValue_142348B20);
}
