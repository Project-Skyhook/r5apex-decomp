#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
struct EventData { u8 reserved[0x58]; u64 tag, handle; };
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1409a80d0 symbol=ReadSoundEventHandle_1409A80D0 status=cleaned name=ReadSoundEventHandle subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ReadSoundEventHandle_1409A80D0(const char* function, VM* vm, u64* out)
{
    int count = vm->top - *reinterpret_cast<int*>(reinterpret_cast<u8*>(vm) + 0x54) - 1;
    if (count != 1)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 1, count);
        return true;
    }
    Value* arg = vm->args + 1;
    if (arg->type != 0x0a000080)
    {
        Value type{};
        type.tag = 0x1000001;
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "userdata", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
    {
        auto* object = reinterpret_cast<EventData*>(arg->object);
        if (object->tag == 0xfff7fff700000005ull)
        {
            *out = object->handle;
            return true;
        }
    }
    Warning_1408DDB70("%s: Expected a active sound event handle.", function);
    return false;
}
