// Server CWorld world key value.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace WorldKeys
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

struct Vector { float x, y, z; };
struct Globals { byte pad[0x78]; byte* changes; };
extern Globals* globals_14D4EC368;
extern bool BaseKeyValue_140B5B2E0(byte*, const char*, const char*);
extern int Scan_1401DBD60(const char*, const char*, ...);
extern byte* cvar_14D40B348;
extern byte empty_141F0A360[];
extern bool warn_1427D7D3F;

static FORCEINLINE void SetBounds(byte* self, Vector& dest, const Vector& value)
{
    if (value.x != dest.x || value.y != dest.y || value.z != dest.z)
    {
        short index = *reinterpret_cast<short*>(self + 0x58);
        if (index != -1)
            _InterlockedOr16(reinterpret_cast<short*>(globals_14D4EC368->changes + 64) + index, 0x200);
        dest.x = value.x;
        dest.y = value.y;
        dest.z = value.z;
    }
}
}
using namespace WorldKeys;

// @decomp va=0x140e55e40 symbol=WorldKeyValue_140E55E40 status=cleaned name=CWorld::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool WorldKeyValue_140E55E40(byte* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "solid"))
    {
    }
    else if (!Compare_140466D30(key, "skyname"))
    {
        using Lookup = byte* (*)(byte*, const char*);
        using Set = void (*)(byte*, const char*);
        byte* var = cvar_14D40B348 ? (*reinterpret_cast<Lookup**>(cvar_14D40B348))[16](cvar_14D40B348, "sv_skyname") : empty_141F0A360;
        byte* setter = var ? var + 64 : nullptr;
        if (!setter)
            setter = empty_141F0A360 + 64;
        if (setter == empty_141F0A360 + 64 && (cvar_14D40B348 || warn_1427D7D3F))
            warn_1427D7D3F = false;
        (*reinterpret_cast<Set**>(setter))[3](setter, value);
    }
    else if (!Compare_140466D30(key, "world_mins"))
    {
        Vector mins;
        Scan_1401DBD60(value, "%f %f %f", &mins.x, &mins.y, &mins.z);
        SetBounds(self, *reinterpret_cast<Vector*>(self + 0xb10), mins);
    }
    else if (!Compare_140466D30(key, "world_maxs"))
    {
        Vector maxs;
        Scan_1401DBD60(value, "%f %f %f", &maxs.x, &maxs.y, &maxs.z);
        SetBounds(self, *reinterpret_cast<Vector*>(self + 0xb1c), maxs);
    }
    else
        return BaseKeyValue_140B5B2E0(self, key, value);
    return true;
}
