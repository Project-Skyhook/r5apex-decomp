// Source Engine vscript (codecs/miles): Miles_RegisterPathNames implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct PathTable
{
    void* owner;
    const char** names;
    size_t count;
};
extern "C" PathTable* Paths_14D4EE8A8;
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" int NewSlot_141064250(VM*, int);
}

// @decomp va=0x141048670 symbol=Miles_RegisterPathNames_141048670 status=cleaned name=Miles_RegisterPathNames subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_RegisterPathNames_141048670(VM* vm)
{
    Value result;
    for (unsigned i = 0; i < Paths_14D4EE8A8->count; ++i)
    {
        const char* path = Paths_14D4EE8A8->names[i];
        const char* name = path;
        while (*path)
        {
            if (*path == '\\' || *path == '/')
                name = path + 1;
            ++path;
        }
        result.tag = 0x05000002;
        PushString_141061A50(vm, name, -1);
        result.object = nullptr;
        result.integer = i;
        PushValue(vm, result);
        NewSlot_141064250(vm, -3);
    }
}
