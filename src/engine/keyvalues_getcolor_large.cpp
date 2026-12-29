// Source Engine: Reads a Color field from a KeyValues node with fallback default.
#include "tier0/platform.h"

namespace KeyValueRead
{
struct Color
{
    byte r, g, b, a;
};
struct Key
{
    u64 symbol;
    const char* string;
    const wchar_t* wideString;
    union { int integer; float number; Color color; };
    byte reserved[12];
    signed char type;
};
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
}
using namespace KeyValueRead;

extern "C" int Scan_1401DBD60(const char*, const char*, ...);

// @decomp va=0x140474eb0 symbol=KeyValues_GetColor_140474EB0 status=cleaned name=KeyValues_GetColor subsys=engine_core
extern "C" DECOMP_NOINLINE Color* KeyValues_GetColor_140474EB0(Key* key, Color* out, const char* name, const Color& fallback)
{
    *out = fallback;
    Key* field = FindKey_1404744E0(key, name, false);
    if (field)
    {
        if (field->type == 6)
        {
            out->r = field->color.r;
            out->g = field->color.g;
            byte blue = field->color.b;
            out->a = field->color.a;
            out->b = blue;
        }
        else if (field->type == 3)
            out->r = byte(int(field->number));
        else if (field->type == 2)
            out->r = byte(field->integer);
        else if (field->type == 1)
        {
            // The parser expects all four components to be present.
            float r, g, b, a;
            Scan_1401DBD60(field->string, "%f %f %f %f", &r, &g, &b, &a);
            out->r = byte(int(r));
            out->g = byte(int(g));
            out->b = byte(int(b));
            out->a = byte(int(a));
        }
        return out;
    }
    return out;
}
