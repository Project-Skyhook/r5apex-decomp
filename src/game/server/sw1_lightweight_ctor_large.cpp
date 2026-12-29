// Server construct script mover lightweight.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace LightweightMover
{
struct Globals
{
    u8 pad[0x78];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
extern "C" Globals* g_globals_14D4EC368;
struct Vector { float x, y, z; void Init() { x = y = z = 0; } };
template<class T, int Offset, class Owner>
struct NetworkVar
{
    volatile T data;
    FORCEINLINE void Init(T value)
    {
        auto* owner = reinterpret_cast<Owner*>(reinterpret_cast<u8*>(this) - Offset);
        owner->Changed();
        data = value;
    }
};
struct ScriptMoverLightweight
{
    void* methods;
    u8 pad[0x50];
    short index;
    u8 gap[0x4e6];
    int cellWidth;
    u8 gap2[0xcac];
    void* moverMethods;
    u8 gap3[0x1b8];
    void* doorMethods;
    u8 gap4[0x228];
    NetworkVar<bool, 0x15e0, ScriptMoverLightweight> useNonPhysicsMoveInterpolation;
    NetworkVar<int, 0x15e4, ScriptMoverLightweight> cellX;
    NetworkVar<int, 0x15e8, ScriptMoverLightweight> cellY;
    NetworkVar<int, 0x15ec, ScriptMoverLightweight> cellZ;
    Vector localOrigin, linearVelocity, localAngles, angularVelocity;

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
    }
    static FORCEINLINE int Cell(float pos, int width)
    {
        int value;
        if (pos < 0)
            value = int(pos + 65536.0f) / width;
        else
            value = int(pos) / width + 65536 / width;
        return value;
    }
};
extern "C" void ConstructScriptMover_140C21900(ScriptMoverLightweight*);
extern "C" void* g_methods_1414EF018[];
extern "C" void* g_moverMethods_1414F6630[];
extern "C" void* g_doorMethods_1414F6620[];
}
using namespace LightweightMover;

// @decomp va=0x140c1eec0 symbol=ConstructScriptMoverLightweight_140C1EEC0 status=cleaned name=ConstructScriptMoverLightweight subsys=server_and_world
extern "C" DECOMP_NOINLINE ScriptMoverLightweight* ConstructScriptMoverLightweight_140C1EEC0(ScriptMoverLightweight* self)
{
    ConstructScriptMover_140C21900(self);
    self->methods = g_methods_1414EF018;
    self->moverMethods = g_moverMethods_1414F6630;
    self->doorMethods = g_doorMethods_1414F6620;
    self->localOrigin.Init();
    self->linearVelocity.Init();
    self->localAngles.x = 0;
    self->localAngles.y = 0;
    self->localAngles.z = 0;
    self->angularVelocity.Init();
    self->useNonPhysicsMoveInterpolation.Init(true);
    int width = int(float(self->cellWidth));
    self->cellX.Init(self->Cell(self->localOrigin.x, width));
    self->cellY.Init(self->Cell(self->localOrigin.y, width));
    self->cellZ.Init(self->Cell(self->localOrigin.z, width));
    return self;
}
