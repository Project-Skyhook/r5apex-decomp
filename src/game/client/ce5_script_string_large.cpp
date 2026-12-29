#include "vscript/script_instance.h"

namespace ClientScriptString
{
using namespace ScriptBinding;
extern "C" void ApplyString_140786B70(Value*, const char*);

// @decomp va=0x1407adc00 symbol=ApplyString_1407ADC00 status=matched name=sub_1407adc00 subsys=client_entities
extern "C" DECOMP_NOINLINE int ApplyString_1407ADC00(VM* vm)
{
    Value arg = vm->args[1];
    Value* value = arg.type == 0x01000001 ? nullptr : &arg;
    const char* text = static_cast<const volatile Value&>(vm->args[2]).stringObject;
    ApplyString_140786B70(value, text + 0x40);
    return Finish(vm, 0);
}
}
