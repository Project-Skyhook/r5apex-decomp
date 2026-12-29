// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for projectile whizby and homing state (19 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_140A03BA0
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

extern "C" DataMap g_DataMap_141723B50;
extern "C" DataMap g_DataMap_141723A10;
extern "C" void CleanupMap_141268690();
extern "C" DataMap g_DataMap_141723B10;
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_141268690); }
};
}
using namespace Prediction_140A03BA0;

// @decomp va=0x140a03ba0 symbol=GetPredictionMap_140A03BA0 status=cleaned name=ProjectileWhizby_GetPredictionMap_140A03BA0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A03BA0()
{
    static MapRegistration registration;
    g_DataMap_141723B50.parent = &g_DataMap_141723B10;
    static TypeDesc fields[] = {
        {},
        { 6, "m_hasPlayedWhizby", 0x2800, 1, 0x2, nullptr, 1, 1 },
        { 3, "m_whizByStart", 0x2804, 1, 0x2, nullptr, 12, 4 },
        { 8, "m_whizBySoundName", 0x2810, 64, 0x2, nullptr, 64, 1 },
        { 1, "m_homingSpeed", 0x2850, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_homingSpeedDodgingPlayer", 0x2854, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_launchDir", 0x2858, 1, 0x2, nullptr, 12, 4 },
        { 13, "m_hSpecificTarget", 0x2864, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_targetOffset", 0x2868, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_targetPosition", 0x2874, 1, 0x2, nullptr, 12, 4 },
        { 6, "m_useTargetPosition", 0x2880, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_postIgnitionSpeed", 0x2884, 1, 0x2, nullptr, 4, 4 },
        { 16, "m_flGracePeriodEndsAt", 0x2888, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_pathSettingsInitialized", 0x288c, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_expandContractMissile", 0x288d, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_spiralMissile", 0x288e, 1, 0x2, nullptr, 1, 1 },
        { 0, "m_spiralSettings", 0x2890, 1, 0x0, nullptr, 36, 4 },
        { 10, "m_expandContractSettings", 0x28b4, 1, 0x2, &g_DataMap_141723A10, 56, 4 },
        { 16, "m_lastThinkTime", 0x28ec, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_explosionIgnoreEntity", 0x28f0, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141723B50.dataNumFields = 19;
    g_DataMap_141723B50.dataDesc = fields + 1;
    return &g_DataMap_141723B50;
}
