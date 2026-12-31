// Source Engine: KeyValues::GetWString lookup with numeric/narrow string widening fallback.

#include "keyvalues_storage.h"
#include <string.h>
#include <wchar.h>

using namespace KeyValueStorage;

extern "C" int FormatWide_14046D020(wchar_t*, int, const wchar_t*, ...);
extern "C" long long Convert_1405A0560(const char*, wchar_t*, size_t);

// @decomp va=0x140474c80 symbol=GetWString_140474C80 status=cleaned name=GetWString_140474C80 subsys=engine_core
extern "C" DECOMP_NOINLINE const wchar_t* GetWString_140474C80(Key* key, const char* name, const wchar_t* fallback)
{
    Key* field = KeyValueTree::FindKey<Key>(key, name, false);
    if (field)
    {
        wchar_t buffer[64];
        switch (field->type)
        {
        case 3:
            FormatWide_14046D020(buffer, 64, L"%f", field->number);
            SetWString_1404750F0(key, name, buffer);
            break;
        case 2:
        case 4:
            FormatWide_14046D020(buffer, 64, L"%d", field->integer);
            SetWString_1404750F0(key, name, buffer);
            break;
        case 7:
            FormatWide_14046D020(buffer, 64, L"%lld", *reinterpret_cast<const long long*>(field->string));
            SetWString_1404750F0(key, name, buffer);
            break;
        case 1:
        {
            size_t n = strlen(field->string) + 1;
            wchar_t* text = new (StringAllocation{}) wchar_t[n];
            if (field->string && Convert_1405A0560(field->string, text, n * sizeof(wchar_t)) < 0)
            {
                Release(text);
                return fallback;
            }
            SetWString_1404750F0(key, name, text);
            Release(text);
            break;
        }
        case 5:
            break;
        default:
            return fallback;
        }
        return field->wideString;
    }
    return fallback;
}
