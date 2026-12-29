// Server CBaseHelicopter datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140D2ACF0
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
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_1417270B0;
extern "C" Map g_Map_141728540;
extern "C" void Input_140D88B4C();
extern "C" void Input_140D2D4C0();
extern "C" void Input_140D2ABC0();
extern "C" void Input_140D88B58();
extern "C" void Input_140D88B40();
extern "C" Map g_Map_14172BE60;
extern "C" Map g_Map_14172BE20;
extern "C" Map g_Map_14172BDA0;
extern "C" Map g_Map_14172BEA0;
}
using namespace EntityFields_140D2ACF0;

// @decomp va=0x140d2acf0 symbol=GetBaseHelicopterDataMap status=cleaned name=GetBaseHelicopterDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetBaseHelicopterDataMap(char* storage)
{
    static Names names = { "CBaseHelicopter", 15, nullptr, 0, 0, 0 };
    g_Map_141728540.parent = &g_Map_1417270B0;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "HelicopterThink"), 0, 1, 32, nullptr, nullptr, Input_140D88B4C },
        { 0, names.Get(storage, "RotorWashThink"), 0, 1, 32, nullptr, nullptr, Input_140D2D4C0 },
        { 0, names.Get(storage, "CallDyingThink"), 0, 1, 32, nullptr, nullptr, Input_140D2ABC0 },
        { 0, names.Get(storage, "CrashTouch"), 0, 1, 32, nullptr, nullptr, Input_140D88B58 },
        { 0, names.Get(storage, "FlyTouch"), 0, 1, 32, nullptr, nullptr, Input_140D88B40 },
        { 1, "m_flForce", 0x6730, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecAngAcceleration", 0x6734, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fMaxAngAcceleration", 0x6740, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vMaxAngVelocity", 0x6744, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecDesiredFaceDir", 0x6750, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_distToNext", 0x675c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastSeen", 0x6760, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flPrevSeen", 0x6764, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecTargetPosition", 0x6768, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flGoalSpeed", 0x6774, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flRandomOffsetTime", 0x6778, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecRandomOffset", 0x677c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_facingEntity", 0x6788, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_AssaultBehavior", 0x6790, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BE60, 232, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_FollowBehavior", 0x6878, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BE20, 312, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_SearchBehavior", 0x69b0, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BDA0, 80, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_PatrolBehavior", 0x6a00, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BEA0, 80, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_cullBoxMins", 0x6a50, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_cullBoxMaxs", 0x6a5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141728540.count = 24;
    g_Map_141728540.fields = fields + 1;
    return &g_Map_141728540;
}
