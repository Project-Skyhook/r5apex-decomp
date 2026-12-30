// Read numeric KeyValues fields.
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

extern "C" double WideToDouble_1411B2F04(const wchar_t*);
extern "C" double StringToDouble_1411B2F0C(const char*);

// @decomp va=0x140474a20 symbol=KeyValues_GetFloat_140474A20 status=cleaned name=KeyValues_GetFloat subsys=engine_core
extern "C" DECOMP_NOINLINE float KeyValues_GetFloat_140474A20(Key* key, const char* name, float fallback)
{
    Key* field = FindKey_1404744E0(key, name, false);
    if (field)
    {
        switch (field->type)
        {
        case 1: return float(StringToDouble_1411B2F0C(field->string));
        case 2: return float(field->integer);
        case 3: return field->number;
        case 5: return float(WideToDouble_1411B2F04(field->wideString));
        case 7: return float(*reinterpret_cast<const u64*>(field->string));
        default: return 0.0f;
        }
    }
    return fallback;
}

extern "C" int* ErrorNumber_1411BF6AC();
extern "C" u64 ParseWide_1411ADE0C(const wchar_t*, wchar_t**, int);
extern "C" u64 Parse_1411ADDDC(const char*, char**, int);

// @decomp va=0x140474960 symbol=KeyValues_GetUint64_140474960 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u64 KeyValues_GetUint64_140474960(Key* key, const char* name)
{
    Key* field = FindKey_1404744E0(key, name, false);
    if (field)
    {
        u64 result;
        switch (field->type)
        {
        case 1:
            *ErrorNumber_1411BF6AC() = 0;
            result = Parse_1411ADDDC(field->string, nullptr, 0);
            return *ErrorNumber_1411BF6AC() ? 0 : result;
        case 3:
            return int(field->number);
        case 5:
            *ErrorNumber_1411BF6AC() = 0;
            result = ParseWide_1411ADE0C(field->wideString, nullptr, 0);
            return *ErrorNumber_1411BF6AC() ? 0 : result;
        case 7:
            return *reinterpret_cast<const u64*>(field->string);
        default:
            return field->integer;
        }
    }
    return 0;
}
