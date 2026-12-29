// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for weapon projectile metadata and mod state (37 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_1409E1830
{
struct FieldBinding
{
    u64 first, second;
    int index;
};

static FORCEINLINE FieldBinding MakeBinding(bool initial = false)
{
    if (initial) _ReadWriteBarrier();
    FieldBinding value;
    value.first = 0;
    value.second = 0;
    value.index = -1;
    return value;
}

struct __declspec(align(16)) TypeDesc
{
    s32         fieldType;
    const char* fieldName;
    s32         fieldOffset;
    u16         fieldSize;
    s32         flags;
    const char* externalName;
    void*       pSaveOps;
    FieldBinding binding;
    void*       embedded;
    s32         fieldSizeInBytes;
    u8          packed;
    s32         alignment;
    u64         operations;
    int         reserved1;
    float       tolerance;
    int         reserved2, reserved3;
    u16         tag;
    TypeDesc()
        : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0), alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map)
    {
        memset(&fieldSizeInBytes, 0, sizeof(TypeDesc) - offsetof(TypeDesc, fieldSizeInBytes));
    }

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int alignment, float error = 0, const char* external = nullptr)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(external), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(alignment), operations(0), reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}

};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
    byte reserved[28];
    DataMap* parent;
};

extern "C" DataMap g_DataMap_141723B10;
extern "C" void CleanupMap_141267D70();
extern "C" DataMap g_DataMap_14171FAE0;
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_141267D70); }
};
}
using namespace Prediction_1409E1830;

// @decomp va=0x1409e1830 symbol=GetPredictionMap_1409E1830 status=cleaned name=Projectile_GetPredictionMap_1409E1830 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409E1830()
{
    static MapRegistration registration;
    g_DataMap_141723B10.parent = &g_DataMap_14171FAE0;
    static TypeDesc fields[] = {
        {},
        { 6, "m_weaponDataIsSet", 0x1300, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_forceAdjustToGunBarrelDisabled", 0x1301, 1, 0x2, nullptr, 1, 1 },
        { 5, "m_weaponClassIndex", 0x1304, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_destructionDistance", 0x1308, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_passThroughDepthTotal", 0x130c, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_modBitfield", 0x1310, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_overrideMods", 0x1314, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_projectileTrailIndex", 0x1318, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_impactEffectTable", 0x131c, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_reducedEffects", 0x1320, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_projectileCreationTimeServer", 0x1324, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_weaponSource", 0x1328, 1, 0x2, nullptr, 4, 4 },
        { 31, "m_wpnData", 0x1330, 1, 0x0, nullptr, 8, 8 },
        { 7, "m_hWeaponFileInfo", 0x1338, 1, 0x0, nullptr, 2, 2 },
        { 5, "m_weaponChargeLevel", 0x133c, 1, 0x2, nullptr, 4, 4 },
        { 0, "m_modVars", 0x1340, 1, 0x0, nullptr, 4432, 8 },
        { 6, "m_modVarsAreValid", 0x2490, 1, 0x0, nullptr, 1, 1 },
        { 3, "m_launchOrigin", 0x2494, 1, 0x2, nullptr, 12, 4 },
        { 0, "m_scriptCB", 0x24a0, 1, 0x0, nullptr, 40, 8 },
        { 6, "m_hasPlayedTrailEffect", 0x24c8, 1, 0x2, nullptr, 1, 1 },
        { 17, "m_projectileLifeTimeEndTick", 0x24cc, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_projectileCreationTime", 0x24d0, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_isVortexRefired", 0x24d4, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_damageAliveOnly", 0x24d5, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_usesPositionFunction", 0x24d6, 1, 0x2, nullptr, 1, 1 },
        { 3, "m_lastCollisionNormal", 0x24d8, 1, 0x2, nullptr, 12, 4 },
        { 5, "m_bounceIndex", 0x24e4, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_randomInt", 0x24e8, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_thrownByAI", 0x24ec, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_perPolyRadius", 0x24f0, 2, 0x2, nullptr, 8, 4 },
        { 3, "m_posBeforePhysicsSimulate", 0x24f8, 1, 0x2, nullptr, 12, 4 },
        { 6, "m_hasIgnited", 0x2504, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_inLagCompensation", 0x2505, 1, 0x2, nullptr, 1, 1 },
        { 13, "m_passEntities", 0x2508, 1, 0x0, nullptr, 104, 8 },
        { 1, "m_projectileSpeed", 0x2570, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_wantStartTrailEffect", 0x2590, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_hasCalledPostDataUpdate", 0x2592, 1, 0x2, nullptr, 1, 1 },
    };
    g_DataMap_141723B10.dataNumFields = 37;
    g_DataMap_141723B10.dataDesc = fields + 1;
    return &g_DataMap_141723B10;
}
