// @decomp-ltcg
#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

extern "C" void* g_Models_14D413E20;
extern "C" void SetModel_1407DBE00(u8*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" bool BaseKeyValue_1407D59C0(u8*, const char*, const char*);

// @decomp va=0x1406d9840 symbol=ClientTriggerKeyValue_1406D9840 status=cleaned name=ClientTriggerKeyValue subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientTriggerKeyValue_1406D9840(u8* self, const char* key, const char* value)
{
    if (!Compare_140466D30("model", key))
    {
        int index = 0;
        if (value && *value)
        {
            using Find = int (*)(void*, const char*);
            index = (*reinterpret_cast<Find**>(g_Models_14D413E20))[2](g_Models_14D413E20, value);
            if (index < 0)
                index = 0;
        }
        SetModel_1407DBE00(self, index);
        return true;
    }
    if (!Compare_140466D30("script_flag", key))
    {
        char* destination = reinterpret_cast<char*>(self + 0xa80);
        CopyText_1411BD6D0(destination, value, 64);
        destination[63] = 0;
        return true;
    }
    return BaseKeyValue_1407D59C0(self, key, value);
}
