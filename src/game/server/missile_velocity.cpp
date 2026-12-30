// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte data[0x10];
    int tick;
    int lastTick;
};

struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
namespace ag_u16 { namespace AgW4nPartB5CCB0 { struct Table; } }
extern "C" int ParticleTable_FindName_140B5CCB0(ag_u16::AgW4nPartB5CCB0::Table*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void UpdateThink_140B5D0B0(byte*, bool);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    auto* table = reinterpret_cast<ag_u16::AgW4nPartB5CCB0::Table*>(self);
    int index = ParticleTable_FindName_140B5CCB0(table, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x98)[index].callback = callback;
    float time = g_ThinkGlobals_14D4EC368->time;
    int tick = time == -1.0f ? -1 : int(0.5f + time / g_ThinkGlobals_14D4EC368->interval);
    index = GetIndex(self, name);
    if (Field<ThinkSlot*>(self, 0x98)[index].tick != tick)
        Field<ThinkSlot*>(self, 0x98)[index].tick = tick;
    UpdateThink_140B5D0B0(self, tick != -1);
}

extern "C" void MissileVelocityThink_140FCA470(byte*);

// @decomp va=0x140fcaf60 symbol=ConfigureMissileVelocity_140FCAF60 status=cleaned name=ConfigureMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConfigureMissileVelocity_140FCAF60(byte* self, const Vector& first,
    const Vector& second, float a, float b, float c, float d, const Vector& third, bool enabled)
{
    self[0x24f1] = 1;
    Field<float>(self, 0x2518) = first.x;
    Field<float>(self, 0x251c) = first.y;
    Field<float>(self, 0x2520) = first.z;
    Field<float>(self, 0x2524) = second.x;
    Field<float>(self, 0x2528) = second.y;
    Field<volatile float>(self, 0x252c) = second.z;
    Field<volatile float>(self, 0x2534) = b;
    Field<float>(self, 0x2530) = a;
    Field<float>(self, 0x2538) = c;
    Field<float>(self, 0x253c) = d;
    Field<float>(self, 0x2540) = third.x;
    Field<float>(self, 0x2544) = third.y;
    Field<float>(self, 0x2548) = third.z;
    self[0x254c] = enabled;
    Schedule(self, "MissileVelocityThink", MissileVelocityThink_140FCA470);
}
