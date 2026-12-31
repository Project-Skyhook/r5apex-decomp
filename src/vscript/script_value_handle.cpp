#include "tier0/memalloc.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Script
{
    void* methods;
    VM* vm;
};
struct Entry
{
    Value value;
    int refs;
};
struct Handle
{
    Value value;
    int refs;
};
extern "C" Entry* Lookup_140B34650(void*, Value*, void**, void**, bool);
}

// @decomp va=0x1410595e0 symbol=Miles_CreateHandle_1410595E0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Handle* Miles_CreateHandle_1410595E0(Script* script, Value* value)
{
    return [script, value]()
    {
        if (value->type & 0x08000000)
        {
            void* previous;
            void* slot;
            ++Lookup_140B34650(script->vm->shared->pad + 0x4050, value, &slot, &previous, true)->refs;
        }

        auto* handle = static_cast<Handle*>(MemAlloc_Get()->AllocImpl(sizeof(Handle)));
        handle->refs = 0;
        handle->value = *value;
        return handle;
    }();
}
