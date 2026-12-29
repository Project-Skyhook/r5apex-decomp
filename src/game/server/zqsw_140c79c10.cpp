// Server: reads a field value from a KeyValues record.
#include "tier0/platform.h"
struct FieldValue { u64 data; u32 extra; u32 flags; };
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" void Read_140C47290(void*, FieldValue*);

// @decomp va=0x140c79c10 symbol=ReadField_140C79C10 status=cleaned name=ReadField subsys=server_and_world
extern "C" DECOMP_NOINLINE FieldValue* ReadField_140C79C10(FieldValue* out, byte* self, const char* key)
{
    out->flags = 0;
    out->data = 0;
    void* entry = FindKey_1404744E0(*reinterpret_cast<void**>(self + 0x4578), key, false);
    if (entry)
        Read_140C47290(entry, out);
    return out;
}
