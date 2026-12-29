// Source Engine networksystem: parses persistence definition ID strings (INVALID/LEGACY/DG).
#include "tier0/platform.h"

namespace PersistenceIDs
{
extern "C" u64 ParseNumber_14047C4B0(const char*);
extern "C" u64 ParseHex_1411ADDDC(const char*, char**, int);

static FORCEINLINE bool StartsWith(const char* value, const char* prefix, size_t length)
{
    while (length--)
    {
        int a = *value++;
        int b = *prefix++;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    }
    return true;
}
}
using namespace PersistenceIDs;

// @decomp va=0x14035d4a0 symbol=ParseDefinitionID_14035D4A0 status=cleaned name=ParseDefinitionID subsys=network
extern "C" DECOMP_NOINLINE bool ParseDefinitionID_14035D4A0(u64* out, const char* text)
{
    u64 id;
    if (StartsWith(text, "INVALID-", 8))
    {
        id = ParseNumber_14047C4B0(text + 8);
        if (id)
            return false;
    }
    else if (StartsWith(text, "LEGACY-", 7))
    {
        id = ParseNumber_14047C4B0(text + 7);
        if (!id || id > 0xffff)
            return false;
    }
    else if (StartsWith(text, "DG-", 3))
    {
        char* end = nullptr;
        id = ParseHex_1411ADDDC(text + 3, &end, 16);
        if (id < 0x10000)
            return false;
    }
    else
        return false;
    *out = id;
    return true;
}
