// Server EnvShake datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140D44050
{
struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

struct PhysicsSaveOps
{
    void* vtable;
    int index;
};
extern "C" PhysicsSaveOps g_PhysicsOps_142392EB0[3];
extern "C" bool g_PhysicsOpsReady_16A31D900;

static FORCEINLINE void* SaveOps()
{
    if (!g_PhysicsOpsReady_16A31D900)
    {
        g_PhysicsOpsReady_16A31D900 = true;
        for (int i = 0; i < 3; ++i)
            g_PhysicsOps_142392EB0[i].index = i;
    }
    _ReadWriteBarrier();
    return &g_PhysicsOps_142392EB0[2];
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141727F10;
extern "C" Map g_Map_141728310;
extern "C" void Input_140D450C0();
extern "C" void Input_140D450F0();
extern "C" void Input_140D45100();
extern "C" void Input_140D45130();
extern "C" void CleanupMap_141285290();

struct Registration
{
    Registration() { atexit(CleanupMap_141285290); }
};
}
using namespace EntityFields_140D44050;

// @decomp va=0x140d44050 symbol=GetEnvShakeDataMap status=cleaned name=GetEnvShakeDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvShakeDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727F10.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Amplitude", 0xb10, 1, 6, "amplitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Frequency", 0xb14, 1, 6, "frequency", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Duration", 0xb18, 1, 6, "duration", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Radius", 0xb1c, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_stopTime", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextShake", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_currentAmp", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_maxForce", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pShakeController", 0xb38, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_shakeCallback", 0xb40, 1, 2, nullptr, nullptr, nullptr, &g_Map_141728310, 24, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputStartShake", 0, 1, 8, "StartShake", nullptr, Input_140D450C0 },
        { 0, "InputStopShake", 0, 1, 8, "StopShake", nullptr, Input_140D450F0 },
        { 1, "InputAmplitude", 0, 1, 8, "Amplitude", nullptr, Input_140D45100 },
        { 1, "InputFrequency", 0, 1, 8, "Frequency", nullptr, Input_140D45130 },
    };
    g_Map_141727F10.count = 14;
    g_Map_141727F10.fields = fields + 1;
    return &g_Map_141727F10;
}
