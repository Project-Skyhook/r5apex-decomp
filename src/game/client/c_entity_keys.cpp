// @decomp-ltcg
#include "tier0/platform.h"
#include "tier1/stricmp.h"
#include "tier1/string_to_int4.h"

extern "C"
{
static DECOMP_NOINLINE int Compare_140466D30(const char* a, const char* b)
{
    return V_stricmp_Unrolled(a, b);
}

static DECOMP_NOINLINE void StringToInt4_14047D7F0(int* values, int, const char* input)
{
    ParseInt4(values, input);
}

bool BaseKeyValue_1407D59C0(u8*, const char*, const char*);
}

// @decomp va=0x1407eb630 symbol=SetFriendlyColor_1407EB630 status=cleaned name=SetFriendlyColor subsys=animation
extern "C" DECOMP_NOINLINE bool SetFriendlyColor_1407EB630(u8* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "rendercolorFriendly"))
    {
        int color[4];
        StringToInt4_14047D7F0(color, 4, value);
        self[0xa08] = static_cast<u8>(color[0]);
        self[0xa09] = static_cast<u8>(color[1]);
        self[0xa0a] = static_cast<u8>(color[2]);
        return true;
    }
    return BaseKeyValue_1407D59C0(self, key, value);
}

extern "C"
{
void Format_14047CBE0(char*, size_t, const char*, ...);
bool GetEntityKey_1407D65C0(void*, const char*, char*, int);
}

// @decomp va=0x1406d98f0 symbol=GetScriptFlag_1406D98F0 status=cleaned name=GetScriptFlag subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetScriptFlag_1406D98F0(char* self, const char* name, char* value, int size)
{
    if (!Compare_140466D30("script_flag", name))
    {
        Format_14047CBE0(value, size, "%s", self + 0xa80);
        return true;
    }
    return GetEntityKey_1407D65C0(self, name, value, size);
}
