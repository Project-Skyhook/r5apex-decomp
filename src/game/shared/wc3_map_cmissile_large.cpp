// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GetMissileDataMap implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140FC7A80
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
extern "C" Map g_Map_14172C330;
extern "C" Map g_Map_14172C6F0;
extern "C" Map g_Map_14172C6B0;
extern "C" void Input_140FC8DC0();
extern "C" void Input_140FCA470();
extern "C" void Input_140FCA5F0();
extern "C" void Input_140FC8DB0();
extern "C" void Input_140FC8720();
extern "C" void Input_140FC9010();
extern "C" void Input_140FC9BE0();
}
using namespace EntityFields_140FC7A80;

// @decomp va=0x140fc7a80 symbol=GetMissileDataMap status=cleaned name=GetMissileDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetMissileDataMap(char* storage)
{
    static Names names = { "CMissile", 8, nullptr, 0, 0, 0 };
    g_Map_14172C6F0.parent = &g_Map_14172C330;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flAugerTime", 0x24a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flMarkDeadTime", 0x24a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamage", 0x24a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fExplosionInnerRadius", 0x24ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fExplosionOuterRadius", 0x24b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_homingSpeed", 0x24b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_homingSpeedDodgingPlayer", 0x24b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_launchDir", 0x24bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSpecificTarget", 0x24c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_targetOffset", 0x24cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_targetPosition", 0x24d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_useTargetPosition", 0x24e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_postIgnitionSpeed", 0x24e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flGracePeriodEndsAt", 0x24ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_pathSettingsInitialized", 0x24f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_expandContractMissile", 0x24f1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_spiralMissile", 0x24f2, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_spiralSettings", 0x24f4, 1, 0, nullptr, nullptr, nullptr, nullptr, 36, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_expandContractSettings", 0x2518, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172C6B0, 56, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastThinkTime", 0x2550, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_explosionIgnoreEntity", 0x2554, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptDamageInfo.m_damageSourceIdentifier", 0x247c, 1, 12, "damageSourceId", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "MissileTouch"), 0, 1, 32, nullptr, nullptr, Input_140FC8DC0 },
        { 0, names.Get(storage, "MissileVelocityThink"), 0, 1, 32, nullptr, nullptr, Input_140FCA470 },
        { 0, names.Get(storage, "MissilePositionThink"), 0, 1, 32, nullptr, nullptr, Input_140FCA5F0 },
        { 0, names.Get(storage, "MissileExplodeThink"), 0, 1, 32, nullptr, nullptr, Input_140FC8DB0 },
        { 0, names.Get(storage, "AugerThink"), 0, 1, 32, nullptr, nullptr, Input_140FC8720 },
        { 0, names.Get(storage, "IgniteThink"), 0, 1, 32, nullptr, nullptr, Input_140FC9010 },
        { 0, names.Get(storage, "SeekThink"), 0, 1, 32, nullptr, nullptr, Input_140FC9BE0 },
    };
    g_Map_14172C6F0.count = 29;
    g_Map_14172C6F0.fields = fields + 1;
    return &g_Map_14172C6F0;
}
