// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// @decomp-ltcg
#include "tier0/platform.h"
#include "rson_type_name.h"

namespace
{
struct Number
{
    u32 type;
    union
    {
        double real;
        u64 positive;
        s64 integer;
    };
};
struct Field
{
    const char* name;
    Number number;
};
extern "C" const char* Format_140437B60(const char*, ...);
extern "C" bool RSON_ReportErrorLocation_140444DF0(void*, const Number*, const char*);

static DECOMP_NOINLINE const char* Json_GetTypeName_1404449E0(u32 mask)
{
    return Rson::TypeName(mask);
}
}

// @decomp va=0x140447490 symbol=RSON_ReadBoundedFloat status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE bool RSON_ReadBoundedFloat(void* ctx, const Field* field, float lower, float upper, float* out)
{
    const Number* number = &field->number;
    const char* name = field->name;
    const char* error;
    if ((number->type & 0x1e0) && !(number->type & 0x1000))
    {
        float value;
        if (number->type == 0x100)
            value = float(number->real);
        else if (number->type == 0x80)
            value = float(number->positive);
        else
            value = float(number->integer);
        if (!(value < lower || value > upper))
        {
            *out = value;
            return true;
        }
        error = Format_140437B60("\"%s\" (%g) should be in the range %g to %g.\n", name, value, lower, upper);
    }
    else
        error = Format_140437B60("\"%s\" is %s; it must be %s.\n", name, Json_GetTypeName_1404449E0(number->type), Json_GetTypeName_1404449E0(0x100));
    return RSON_ReportErrorLocation_140444DF0(ctx, number, error);
}
