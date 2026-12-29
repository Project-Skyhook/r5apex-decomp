// Source Engine codecs/miles: Miles_GetClassMember implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Member
{
    Value value;
    Value attributes;
};
struct Class
{
    byte pad[0x40];
    void* members;
    byte reserved[0x10];
    Member* fields;
    byte gap[0x10];
    Member* methods;
};
struct Instance
{
    byte pad[0x48];
    Class* cls;
    byte reserved[0x18];
    Value values[1];
};
extern "C" bool Get_140B373C0(void*, const Value*, Value*);
extern "C" void Assign_140B1D2D0(Value*, const Value*);
}

// @decomp va=0x141061380 symbol=Miles_GetClassMember_141061380 status=cleaned name=Miles_GetClassMember subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_GetClassMember_141061380(Class* cls, const Value* key, Value* result)
{
    if (!Get_140B373C0(cls->members, key, result))
        return false;
    unsigned member = static_cast<volatile Value*>(result)->integer;
    size_t offset = sizeof(Member) * (member & 0xffffff);
    Member* entries = (member & 0x2000000) ? cls->fields : cls->methods;
    Assign_140B1D2D0(result, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(entries))) + offset));
    return true;
}
