#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace MetaMethod
{
struct Class
{
    byte state[0x88];
    Value* methods;
};
struct Instance
{
    byte state[0x48];
    Class* cls;
};
}

// @decomp va=0x1410687f0 symbol=SQInstance_GetMetaMethod_1410687F0 status=matched name=SQInstance::GetMetaMethod subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQInstance_GetMetaMethod_1410687F0(MetaMethod::Instance* self, VM*, unsigned method, Value* result)
{
    auto& value = self->cls->methods[method];
    if (value.type != 0x01000001)
    {
        if (value.type & 0x08000000)
            ++value.object->refs;
        ReplaceSlot(*result, value);
        return true;
    }
    return false;
}
