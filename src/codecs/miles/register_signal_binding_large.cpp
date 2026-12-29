// Source Engine vscript (codecs/miles): registers a script signal binding by name.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" void GetTypeName_14109AED0(VM*, const Value&, Value&);
extern "C" void Report_1410833A0(VM*, const char*, const char*, const char*);
extern "C" __declspec(noalias) int Raise_141048F20(VM*, const char*, ...);
extern "C" bool Miles_RegisterSignal_14104CF20(VM*, void*, const Value*);
extern "C" void* g_Schedulers_14131FFD0[];
}

// @decomp va=0x14104d100 symbol=Miles_RegisterSignalBinding_14104D100 status=cleaned name=Miles_RegisterSignalBinding subsys=audio_and_miles
extern "C" __declspec(noinline) int Miles_RegisterSignalBinding_14104D100(VM* vm)
{
    Value& arg = vm->args[1];
    Value temp;
    if (arg.type != 0x08000010)
    {
        temp.tag = 0x01000001;
        std::memset(&temp.object, 0, sizeof(temp.object));
        GetTypeName_14109AED0(vm, arg, temp);
        Report_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", temp.stringObject + 0x40);
        if ((temp.type & 0x08000000) && --temp.object->refs == 0)
            temp.object->Release();
        return Raise_141048F20(vm, "RegisterSignal: must specify a string");
    }
    int index = *reinterpret_cast<int*>(reinterpret_cast<u8*>(vm->shared) + 0x4430);
    void* object = g_Schedulers_14131FFD0[index];
    temp = arg;
    if (!Miles_RegisterSignal_14104CF20(vm, object, &temp))
        return Raise_141048F20(vm, "More than %i signals registered.", 65536);
    return 0;
}
