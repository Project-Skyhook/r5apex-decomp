// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GetNPC_SentryTurretDataMap implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_1410382C0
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
extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_14172CF30;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_14103B350();
extern "C" void Input_14103B470();
extern "C" void Input_14103B880();
extern "C" void Input_14103C3D0();
extern "C" void Input_14103C700();
extern "C" void Input_14103C820();
}
using namespace EntityFields_1410382C0;

// @decomp va=0x1410382c0 symbol=GetNPC_SentryTurretDataMap status=cleaned name=GetNPC_SentryTurretDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetNPC_SentryTurretDataMap(char* storage)
{
    static Names names = { "CNPC_SentryTurret", 17, nullptr, 0, 0, 0 };
    g_Map_14172CF30.parent = &g_Map_14172AF80;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_preScriptAnimTurretState", 0x6650, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_turretState", 0x6654, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_killCount", 0x6658, 1, 6, "killCount", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_titanKillCount", 0x665c, 1, 6, "titanKillCount", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_eyeAttach", 0x6660, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_controlPanel", 0x6664, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bActive", 0x6668, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bEnabled", 0x6669, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_wantsReload", 0x666a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPitchSound", 0x666b, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bYawSound", 0x666c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_firstMuzzleAttachment", 0x6670, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numMuzzles", 0x6674, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lobShotPos", 0x6678, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecGoalAngles", 0x6684, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecLastEnemyAngles", 0x6690, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecLastDir", 0x669c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDeploy", 0x66a8, 1, 22, "OnDeploy", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnRetire", 0x66d0, 1, 22, "OnRetire", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTurretStateChange", 0x66f8, 1, 22, "OnTurretStateChange", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_MaxYaw", 0x6720, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "RetireThink"), 0, 1, 32, nullptr, nullptr, Input_14103B350 },
        { 0, names.Get(storage, "DeployThink"), 0, 1, 32, nullptr, nullptr, Input_14103B470 },
        { 0, names.Get(storage, "ActiveThink"), 0, 1, 32, nullptr, nullptr, Input_14103B880 },
        { 0, names.Get(storage, "SearchThink"), 0, 1, 32, nullptr, nullptr, Input_14103C3D0 },
        { 0, names.Get(storage, "AutoSearchThink"), 0, 1, 32, nullptr, nullptr, Input_14103C700 },
        { 0, names.Get(storage, "DeathThink"), 0, 1, 32, nullptr, nullptr, Input_14103C820 },
    };
    g_Map_14172CF30.count = 27;
    g_Map_14172CF30.fields = fields + 1;
    return &g_Map_14172CF30;
}
