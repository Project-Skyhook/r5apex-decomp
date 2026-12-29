#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: ComparePing.
// ---------------------------------------------------------------------------

namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);

static FORCEINLINE int GetInt(Key* settings, const char* name)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
    {
        switch (key->type)
        {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            break;
        default:
            return key->integer;
        }
    }
    return 0;
}
}

// @decomp va=0x14092dc70 symbol=ComparePing_14092DC70 status=cleaned name=ComparePing subsys=client_entities
extern "C" DECOMP_NOINLINE int ComparePing_14092DC70(void*, Key* const* left, Key* const* right)
{
    const int firstPing = GetInt(*left, "ping");
    const int secondPing = GetInt(*right, "ping");
    if (firstPing < 0)
        return 1;
    if (secondPing < 0)
        return -1;
    if (firstPing != secondPing)
        return firstPing - secondPing;
    const char* firstName = GetString_140474AE0(*left, "displayName", "");
    const char* secondName = GetString_140474AE0(*right, "displayName", "");
    return strcmp(firstName, secondName);
}
