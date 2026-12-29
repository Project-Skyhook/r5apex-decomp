// Server CPhysicsProp datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140DFC500
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141728E30;
extern "C" Map g_Map_14172ACC0;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D8BB50();
extern "C" void Input_140D8BB70();
extern "C" void Input_140DFF030();
extern "C" void Input_140DFF050();
extern "C" void Input_140DFF070();
extern "C" void Input_140DFF640();
}
using namespace EntityFields_140DFC500;

// @decomp va=0x140dfc500 symbol=GetCPhysicsPropDataMap status=cleaned name=GetCPhysicsPropDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCPhysicsPropDataMap(char* storage)
{
    static Names names = { "CPhysicsProp", 12, nullptr, 0, 0, 0 };
    g_Map_14172ACC0.parent = &g_Map_141728E30;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IMultiplayerPhysics", 0x12f0, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_MotionEnabled", 0x12f8, 1, 22, "OnMotionEnabled", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnAwakened", 0x1320, 1, 22, "OnAwakened", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunPunt", 0x1348, 1, 22, "OnPhysGunPunt", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunOnlyPickup", 0x1370, 1, 22, "OnPhysGunOnlyPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerPickup", 0x1398, 1, 22, "OnPlayerPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnOutOfWorld", 0x13c0, 1, 22, "OnOutOfWorld", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_massScale", 0x13e8, 1, 6, "massscale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_gravityScale", 0x13ec, 1, 6, "GravityScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_angularDamping", 0x13f0, 1, 6, "AngularDamping", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_linearDamping", 0x13f4, 1, 6, "LinearDamping", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_inertiaScale", 0x13f8, 1, 6, "inertiascale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageType", 0x13fc, 1, 6, "Damagetype", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszOverrideScript", 0x1400, 1, 6, "overridescript", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageToEnableMotion", 0x1408, 1, 6, "damagetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flForceToEnableMotion", 0x140c, 1, 6, "forcetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bThrownByPlayer", 0x1410, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bFirstCollisionAfterLaunch", 0x1411, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iExploitableByPlayer", 0x1414, 1, 6, "ExploitableByPlayer", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bHasBeenAwakened", 0x1418, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_fNextCheckDisableMotionContactsTime", 0x141c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastRollingCollisionTime", 0x1420, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAwake", 0x1424, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ignoresCollisionWithPlayers", 0x1425, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isRolling", 0x1426, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_networkTableRollSoundId", 0x1428, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fMass", 0x142c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_usingCustomCollisionBounds", 0x1430, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_collisionMins", 0x1434, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_collisionMaxs", 0x1440, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAllowPortalFunnel", 0x144c, 1, 6, "allowfunnel", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iPhysicsMode", 0x1278, 1, 4, "physicsmode", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnableMotion", 0x0, 1, 8, "EnableMotion", nullptr, Input_140DFF070 },
        { 0, "InputDisableMotion", 0x0, 1, 8, "DisableMotion", nullptr, Input_140D8BB50 },
        { 0, "InputWake", 0x0, 1, 8, "Wake", nullptr, Input_140DFF030 },
        { 0, "InputSleep", 0x0, 1, 8, "Sleep", nullptr, Input_140DFF050 },
        { 0, "InputDisableFloating", 0x0, 1, 8, "DisableFloating", nullptr, Input_140D8BB70 },
        { 0, names.Get(storage, "ClearFlagsThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DFF640 },
    };
    g_Map_14172ACC0.count = 38;
    g_Map_14172ACC0.fields = fields + 1;
    return &g_Map_14172ACC0;
}
