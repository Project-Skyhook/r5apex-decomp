#include "tier0/platform.h"

namespace
{
struct StringField
{
    byte pad00[0x18];
    s32 size;
};
struct FieldReader
{
    byte pad00[0x20];
    const char* value;
    byte pad28[0x10];
    StringField* field;
};
}

// @decomp va=0x1405a7e30 symbol=CopyStringField status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void CopyStringField(FieldReader* reader, void*, char* out)
{
    if (reader->field->size <= 0)
        return;
    for (int i = 0; i < reader->field->size - 1; ++i)
    {
        if (!(out[i] = reader->value[i]))
            break;
    }
    out[reader->field->size - 1] = 0;
}
