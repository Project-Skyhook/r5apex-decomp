// Server CEnvExplosion datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140D46BE0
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

extern "C" byte g_IgnoreEntsOpsVtable_141518210[];

struct IgnoreEntsOps
{
    void* vtable;
    IgnoreEntsOps()
    {
        _ReadWriteBarrier();
        vtable = g_IgnoreEntsOpsVtable_141518210;
    }
};

static FORCEINLINE void* SaveOps()
{
    static IgnoreEntsOps ops;
    _ReadWriteBarrier();
    return &ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_1417288F0;
extern "C" Map g_Map_141727ED0;
extern "C" void Input_140D485E0();
extern "C" void Input_140D47D90();
}
using namespace EntityFields_140D46BE0;

// @decomp va=0x140d46be0 symbol=GetEnvExplosionDataMap status=cleaned name=GetEnvExplosionDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvExplosionDataMap(char* storage)
{
    static Names names = { "CEnvExplosion", 13, nullptr, 0, 0, 0 };
    g_Map_1417288F0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMagnitude", 0xb10, 1, 6, "iMagnitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMagnitudeHeavyArmor", 0xb14, 1, 6, "iMagnitudeHeavyArmor", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iRadiusOverride", 0xb18, 1, 6, "iRadiusOverride", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInnerRadius", 0xb1c, 1, 6, "iInnerRadius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_spriteScale", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamageForce", 0xb24, 1, 6, "DamageForce", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszFireballSprite", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_sFireballSprite", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hInflictor", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iCustomDamageType", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_scriptDamageInfo", 0xb3c, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727ED0, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_impactEffectTableIndex", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_surfaceProp", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_hWeaponFileInfo", 0xb4c, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iClassIgnore", 0xb50, 1, 6, "ignoredClass", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_ignoreEnts", 0xb58, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_projectileLaunchOrigin", 0xb70, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_criticalHitScale", 0xb7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_shieldDamageScale", 0xb80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "Smoke"), 0, 1, 32, nullptr, nullptr, Input_140D485E0 },
        { 0, "InputExplode", 0, 1, 8, "Explode", nullptr, Input_140D47D90 },
        { 5, "m_scriptDamageInfo.m_scriptDamageType", 0xb3c, 1, 12, "scriptDamageType", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptDamageInfo.m_damageSourceIdentifier", 0xb40, 1, 12, "damageSourceId", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_1417288F0.count = 23;
    g_Map_1417288F0.fields = fields + 1;
    return &g_Map_1417288F0;
}
