// Source Engine codecs/miles script VM: assigns string and object slots in script containers.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Script { void* methods; VM* vm; };
extern "C" bool Lookup_141056A10(Script*, const char*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushObject_141059660(Script*, void*);
extern "C" void SetSlot_141064250(VM*, int);

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty;
    std::memset(&empty, 0, sizeof(empty));
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}
}

// @decomp va=0x141056ad0 symbol=Miles_SetString_141056AD0 status=cleaned name=Miles_SetString subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_SetString_141056AD0(Script* self, const char* table, const char* key, const char* value)
{
    if (!Lookup_141056A10(self, table))
        return false;
    PushString_141061A50(self->vm, key, -1);
    PushString_141061A50(self->vm, value, -1);
    SetSlot_141064250(self->vm, -3);
    Pop(self->vm);
    return true;
}

// @decomp va=0x141056ba0 symbol=Miles_SetObject_141056BA0 status=cleaned name=Miles_SetObject subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_SetObject_141056BA0(Script* self, const char* table, const char* key, void* value)
{
    if (!Lookup_141056A10(self, table))
        return false;
    PushString_141061A50(self->vm, key, -1);
    PushObject_141059660(self, value);
    SetSlot_141064250(self->vm, -3);
    Pop(self->vm);
    return true;
}
