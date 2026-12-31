#include "vscript/script_numeric.h"

namespace
{
struct ScriptValue
{
    s32 integer;
    u32 reserved;
    u32 flags;
    u16 type, tag;
};
struct Script;
extern "C" bool Miles_AppendObject_141056D80(Script*, const ScriptNumeric::Value*, void*);
}

// @decomp va=0x14097a480 size=112 status=cleaned symbol=Hud_AppendTwoIntegers_14097A480 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_AppendTwoIntegers_14097A480(Script* vm, const ScriptNumeric::Value** array, s32 first, s32 second)
{
    ScriptValue value;
    value.integer = first;
    value.type = 0;
    value.tag = 5;
    Miles_AppendObject_141056D80(vm, *array, &value);
    value.type = 0;
    value.tag = 5;
    value.integer = second;
    Miles_AppendObject_141056D80(vm, *array, &value);
}
