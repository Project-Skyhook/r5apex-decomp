// @decomp-flags /GA
// @decomp-remove-flag /GT
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace ClientSharedPredMaps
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
        : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0),
          alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map)
    {
        memset(&fieldSizeInBytes, 0, sizeof(TypeDesc) - offsetof(TypeDesc, fieldSizeInBytes));
    }

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0),
          reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, u8 isPacked, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(isPacked), alignment(align), operations(0),
          reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}
};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
    u8 pad0c[0x1c];
    void* pExtra28;
};

struct InitGuard { ~InitGuard(); };
extern "C" void InitGuard_Dtor_14124DDD0(void*);
InitGuard::~InitGuard() { InitGuard_Dtor_14124DDD0(this); }

extern "C" DataMap g_DataMap_1417227B0;
extern "C" DataMap g_DataMap_141722A00;
extern "C" DataMap g_DataMap_141722B60;
extern "C" DataMap g_DataMap_141722C00;
} // namespace ClientSharedPredMaps

using namespace ClientSharedPredMaps;

// @decomp va=0x1408026e0 symbol=PredMapInit_1408026E0 status=cleaned name=PredMapInit<CEnvWindShared> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1408026E0()
{
    static InitGuard guard;
    g_DataMap_1417227B0.pExtra28 = nullptr;
    static TypeDesc fields[] = {
        {},
        { 1, "m_flStartTime", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iWindSeed", 0xc, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMinWind", 0x10, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMaxWind", 0x14, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_windRadius", 0x18, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMinGust", 0x1c, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMaxGust", 0x20, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMinGustDelay", 0x24, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMaxGustDelay", 0x28, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flGustDuration", 0x2c, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iGustDirChange", 0x30, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_location", 0x34, 1, 0x2, nullptr, 12, 4 },
        { 5, "m_iszGustSound", 0x40, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iWindDir", 0x44, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flWindSpeed", 0x48, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_currentWindVector", 0x4c, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_CurrentSwayVector", 0x58, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_PrevSwayVector", 0x64, 1, 0x2, nullptr, 12, 4 },
        { 5, "m_iInitialWindDir", 0x70, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flInitialWindSpeed", 0x74, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flVariationTime", 0x78, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flSimTime", 0x7c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flSwitchTime", 0x80, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flAveWindSpeed", 0x84, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_bGusting", 0x88, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_flWindAngleVariation", 0x8c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flWindSpeedVariation", 0x90, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iEntIndex", 0x94, 1, 0x2, nullptr, 4, 4 },
        { 0, "m_Stream", 0x98, 1, 0x0, nullptr, 56, u8(1), 8 },
        { 0, "m_WindVariationStream", 0xd0, 1, 0x0, nullptr, 56, u8(1), 8 },
        { 0, "m_WindAveQueue", 0x108, 1, 0x0, nullptr, 56, 8 },
        { 0, "m_WindVariationQueue", 0x140, 1, 0x0, nullptr, 56, 8 },
    };
    g_DataMap_1417227B0.dataNumFields = 32;
    g_DataMap_1417227B0.dataDesc = fields + 1;
    return &g_DataMap_1417227B0;
}

// @decomp va=0x1408a1030 symbol=PredMapInit_1408A1030 status=cleaned name=PredMapInit<CTakeDamageInfo> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1408A1030()
{
    static InitGuard guard;
    g_DataMap_141722B60.pExtra28 = nullptr;
    static TypeDesc fields[] = {
        {},
        { 1, "m_vecDamageForceMagnitude", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_vecDamageForceDirection", 0x4, 1, 0x2, nullptr, 12, 4 },
        { 15, "m_vecDamagePosition", 0x10, 1, 0x2, nullptr, 12, 4 },
        { 15, "m_vecReportedPosition", 0x1c, 1, 0x2, nullptr, 12, 4 },
        { 13, "m_hInflictor", 0x28, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_hAttacker", 0x2c, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_hWeapon", 0x30, 1, 0x2, nullptr, 4, 4 },
        { 7, "m_hWeaponFileInfo", 0x34, 1, 0x2, nullptr, 2, 2 },
        { 6, "m_forceKill", 0x36, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_flDamage", 0x38, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_damageCriticalScale", 0x3c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_damageShieldScale", 0x40, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMaxDamage", 0x44, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flHeavyArmorDamageScale", 0x48, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_bitsDamageType", 0x4c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flRadius", 0x50, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_hitGroup", 0x54, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_hitBox", 0x58, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_deathPackage", 0x64, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_distanceFromAttackOrigin", 0x68, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_distanceFromExplosionCenter", 0x6c, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_doDeathForce", 0x70, 1, 0x2, nullptr, 1, 1 },
        { 5, "m_damageFlags", 0x74, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_projectilePredictableId", 0x78, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_flinchDirection", 0x7c, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141722B60.dataNumFields = 25;
    g_DataMap_141722B60.dataDesc = fields + 1;
    return &g_DataMap_141722B60;
}

// @decomp va=0x140899d90 symbol=PredMapInit_140899D90 status=cleaned name=PredMapInit<C_Sprite> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140899D90()
{
    static TypeDesc fields[] = {
        {},
        { 13, "m_hAttachedToEntity", 0xa18, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nAttachment", 0xa1c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flScaleDuration", 0xa3c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flSpriteScale", 0xa38, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flSpriteFramerate", 0xa20, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flFrame", 0xa24, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flBrightnessDuration", 0xa34, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nBrightness", 0xa30, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flLastTime", 0xa4c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMaxFrame", 0xa50, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flDieTime", 0xa28, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141722A00.dataNumFields = 11;
    g_DataMap_141722A00.dataDesc = fields + 1;
    return &g_DataMap_141722A00;
}

// @decomp va=0x1408985d0 symbol=PredMapInit_1408985D0 status=cleaned name=PredMapInit<SequenceTransitionerLayer> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1408985D0()
{
    static TypeDesc fields[] = {
        {},
        { 6, "m_sequenceTransitionerLayerActive", 0x18, 1, 0x500, nullptr, 1, 1 },
        { 1, "m_sequenceTransitionerLayerStartCycle", 0x1c, 1, 0x500, nullptr, 4, 4 },
        { 5, "m_sequenceTransitionerLayerSequence", 0x20, 1, 0x500, nullptr, 4, 4 },
        { 1, "m_weight", 0x24, 1, 0x0, nullptr, 4, 4 },
        { 1, "m_sequenceTransitionerLayerPlaybackRate", 0x28, 1, 0x500, nullptr, 4, 4 },
        { 16, "m_sequenceTransitionerLayerStartTime", 0x2c, 1, 0x500, nullptr, 4, 4 },
        { 1, "m_sequenceTransitionerLayerFadeOutDuration", 0x30, 1, 0x500, nullptr, 4, 4 },
    };
    g_DataMap_141722C00.dataNumFields = 7;
    g_DataMap_141722C00.dataDesc = fields + 1;
    return &g_DataMap_141722C00;
}
