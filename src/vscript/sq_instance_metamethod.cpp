// SQInstance metamethod lookup routine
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

// @decomp va=0x1410687f0 symbol=SQInstance_GetMetaMethod_1410687F0 status=cleaned name=SQInstance::GetMetaMethod subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQInstance_GetMetaMethod_1410687F0(MetaMethod::Instance* self, VM*, unsigned method, Value* result)
{
    auto* cls = static_cast<volatile MetaMethod::Instance*>(self)->cls;
    u64 offset = static_cast<u64>(method) * sizeof(Value);
    Value* methods = cls->methods;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(methods), offset, &address);
    Value& value = *reinterpret_cast<Value*>(address);
    if (value.type != 0x01000001)
    {
        if (value.type & 0x08000000)
            ++value.object->refs;
        if (result->type & 0x08000000)
        {
            RefCounted* old = result->object;
            *result = value;
            if (--old->refs == 0)
                old->Release();
        }
        else
            *result = value;
        return true;
    }
    return false;
}
