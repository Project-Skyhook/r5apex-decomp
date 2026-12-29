// Server apply radius.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity;
struct Vector { float x, y, z; };
struct Source { int type; int id; };
struct Effects
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual int Lookup(bool, const char*, int, void*) = 0;
};
struct Settings
{
    byte pad[0xa8];
    char effect[0x60];
    float force;
    int flags;
    int type;
};
extern "C" Effects* g_Effects_14D4EC398;
extern "C" Settings* GetSettings_140C38C30(int);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void ApplyRadius_140D48BA0(const Vector*, Entity*, Entity*, float, float, float, float,
                                      int, Entity*, float, const Source*, int);

}

// @decomp va=0x140d49ae0 symbol=ApplyRadius_140D49AE0 status=cleaned name=ApplyRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyRadius_140D49AE0(const Vector* origin, Entity* attacker, Entity* inflictor,
    float damage, float outerDamage, float innerRadius, float outerRadius, int flags, Entity* ignore,
    float force, int type, int id, const char* effect)
{
    if (innerRadius < 0.0f)
        return Error_1408DDB70("innerRadius must be greater than or equal to 0");
    if (outerRadius <= 0.0f)
        return Error_1408DDB70("outerRadius must be greater than 0");
    if (innerRadius > outerRadius)
        return Error_1408DDB70("innerRadius must be less than or equal to outerRadius");
    Source source = {type, id};
    int index = -1;
    if (effect && *effect)
        index = g_Effects_14D4EC398->Lookup(true, effect, -1, nullptr);
    ApplyRadius_140D48BA0(origin, attacker, inflictor, damage, outerDamage, innerRadius, outerRadius,
                          flags, ignore, force, &source, index);
}
