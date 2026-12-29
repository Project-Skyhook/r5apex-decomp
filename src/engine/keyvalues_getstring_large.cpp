// Source Engine: KeyValues::GetString lookup with numeric/color/wide-string formatting fallback.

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


extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void SetValue_140474FD0(Key*, const char*);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned long, const wchar_t*, int, char*, int, const char*, int*);

static FORCEINLINE void SetString(Key* key, const char* name, const char* value)
{
    Key* target = FindKey_1404744E0(key, name, true);
    if (target)
        SetValue_140474FD0(target, value);
}

// @decomp va=0x140474ae0 symbol=GetString_140474AE0 status=cleaned name=GetString_140474AE0 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* GetString_140474AE0(Key* key, const char* name, const char* fallback)
{
    Key* field = FindKey_1404744E0(key, name, false);
    if (field)
    {
        char buffer[64];
        switch (field->type)
        {
        case 3:
            Format_14047CBE0(buffer, sizeof(buffer), "%f", field->number);
            SetString(key, name, buffer);
            break;
        case 2:
        case 4:
            Format_14047CBE0(buffer, sizeof(buffer), "%d", field->integer);
            SetString(key, name, buffer);
            break;
        case 7:
            Format_14047CBE0(buffer, sizeof(buffer), "%lld", *reinterpret_cast<const long long*>(field->string));
            SetString(key, name, buffer);
            break;
        case 5:
        {
            char utf8[512];
            utf8[0] = 0;
            int result = WideCharToMultiByte(65001, 0, field->wideString, -1, utf8, sizeof(utf8), nullptr, nullptr);
            utf8[511] = 0;
            if (!result)
                return fallback;
            SetString(key, name, utf8);
            break;
        }
        case 1:
            break;
        default:
            return fallback;
        }
        return field->string;
    }
    return fallback;
}
