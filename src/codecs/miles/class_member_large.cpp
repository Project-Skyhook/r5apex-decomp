// Source Engine vscript (codecs/miles): Miles_GetClassMember implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Entry { Value key, value; };
static FORCEINLINE Entry* At(Entry* data, u64 index)
{
    u64 address;
    _addcarry_u64(0, index * sizeof(Entry), reinterpret_cast<u64>(data), &address);
    return reinterpret_cast<Entry*>(address);
}
struct Class
{
    u8 reserved[0x40];
    void* members;
    u8 pad[0x10];
    Entry* methods;
    u8 gap[0x10];
    Entry* fields;
};
extern "C" bool Lookup_140B373C0(void*, const Value*, Value*);
}

// @decomp va=0x141068520 symbol=Miles_GetClassMember_141068520 status=cleaned name=Miles_GetClassMember subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_GetClassMember_141068520(Class* self, const Value* key, Value* value)
{
    Value member;
    member.tag = 0x01000001;
    std::memset(&member.object, 0, sizeof(member.object));
    bool found = Lookup_140B373C0(self->members, key, &member);
    RefCounted* object = member.object;
    if (found)
    {
        u64 bits = reinterpret_cast<u64>(object);
        u64 index = bits & 0xffffff;
        Entry* entry = u32(bits) & 0x02000000 ? At(self->methods, index) : At(self->fields, index);
        if (entry->value.type & 0x08000000)
            ++entry->value.object->refs;
        if (value->type & 0x08000000)
        {
            RefCounted* old = value->object;
            *value = entry->value;
            if (--old->refs == 0)
                old->Release();
        }
        else
            *value = entry->value;
        found = true;
    }
    else
        found = false;
    if ((member.type & 0x08000000) && --object->refs == 0)
        object->Release();
    return found;
}
