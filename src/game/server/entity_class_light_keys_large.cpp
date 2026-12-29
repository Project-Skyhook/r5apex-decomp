// Server CLight and CCascadeLight key-value parsing and client-class check.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <cstring>

namespace ServerClassAndLightNames
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct Angles
{
    float pitch, yaw, roll;
};

extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" bool ReadKey_140B5C3C0(u8*, const char*, char*, int);
extern "C" void RefreshAngles_140D00790(u8*);
extern "C" void SetAngles_140D018F0(u8*, const Angles*);
extern "C" double ToDouble_1411B2F0C(const char*);
extern "C" bool BaseKeyValue_140D03DA0(u8*, const char*, const char*);
extern "C" const char* g_clientClasses_141524920[12];
}
using namespace ServerClassAndLightNames;

// @decomp va=0x140c94c80 symbol=CLight_KeyValue_140C94C80 status=cleaned name=CLight::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CLight_KeyValue_140C94C80(u8* entity, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "pitch"))
    {
        if (u8(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
            RefreshAngles_140D00790(entity);
        Angles angles = *reinterpret_cast<Angles*>(entity + 0x45c);
        angles.pitch = float(ToDouble_1411B2F0C(value));
        SetAngles_140D018F0(entity, &angles);
        return true;
    }
    return BaseKeyValue_140D03DA0(entity, key, value);
}

// @decomp va=0x140d46500 symbol=CCascadeLight_ReadKey_140D46500 status=cleaned name=CCascadeLight::ReadKey subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CCascadeLight_ReadKey_140D46500(u8* entity, const char* key, char* text, int length)
{
    if (!Compare_140466D30(key, "color"))
    {
        Format_14047CBE0(text, length, "%d %d %d %d",
                        entity[0xb2b], entity[0xb2c], entity[0xb2d], entity[0xb2e]);
        return true;
    }
    return ReadKey_140B5C3C0(entity, key, text, length);
}

// @decomp va=0x140d54fe0 symbol=IsClientClass_140D54FE0 status=cleaned name=IsClientClass subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsClientClass_140D54FE0(const char* name)
{
    for (unsigned i = 0; i < 12; ++i)
        if (!Compare_140466D30(name, g_clientClasses_141524920[i]))
            return true;
    if (!Compare_140466D30(name, "trigger_soundscape"))
        return true;
    s64 pos = s64(strlen(name)) - 11;
    if (pos < 0 || Compare_140466D30(name + pos, "_clientside"))
        pos = -1;
    return pos >= 0;
}
