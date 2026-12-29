// Server CCascadeLight cascade light key value.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace CascadeLight
{
struct Globals { byte pad[0x78]; short* flags; };
extern Globals* globals;
struct Vector
{
    float x, y, z;
    bool operator!=(const Vector& rhs) const
    {
        return x != rhs.x || y != rhs.y || z != rhs.z;
    }
};
extern Vector zero;
struct Light
{
    byte pad[0x58];
    short index;
    byte gap[0xb10 - 0x5a];
    Vector direction;
    byte gap2[0xb2b - 0xb1c];
    byte color[4];

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(globals->flags + index + 32, 0x200);
    }

    FORCEINLINE void Set(byte& channel, byte value)
    {
        if (channel != value)
        {
            Changed();
            channel = value;
        }
    }
};
extern int Compare_140466D30(const char*, const char*);
extern void Parse_140C428D0(float*, int, const char*);
extern void AngleVectors_14042C150(const Vector*, Vector*);
extern bool KeyValue_140B5B2E0(Light*, const char*, const char*);

// @decomp va=0x140d462a0 symbol=CascadeLightKeyValue_140D462A0 status=cleaned name=CCascadeLight::vfunc_27 subsys=server_and_world
extern "C" bool CascadeLightKeyValue_140D462A0(Light* light, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "color"))
    {
        float rgba[4];
        Parse_140C428D0(rgba, 4, value);
        light->Set(light->color[0], byte(rgba[0]));
        light->Set(light->color[1], byte(rgba[1]));
        light->Set(light->color[2], byte(rgba[2]));
        light->Set(light->color[3], byte(rgba[3]));
    }
    else if (!Compare_140466D30(key, "angles"))
    {
        Vector angles, dir;
        Parse_140C428D0(&angles.x, 3, value);
        if (!(zero != angles))
            angles = {50, 43, 0};
        AngleVectors_14042C150(&angles, &dir);
        if (dir != light->direction)
        {
            light->Changed();
            light->direction.x = dir.x;
            light->direction.y = dir.y;
            light->direction.z = dir.z;
        }
        return true;
    }
    return KeyValue_140B5B2E0(light, key, value);
}
}
