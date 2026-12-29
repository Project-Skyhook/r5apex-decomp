// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for smart-ammo target tracking state (16 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_1409EF4B0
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

extern "C" DataMap g_DataMap_141723C90;
extern "C" void CleanupMap_141268070();
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_141268070); }
};
}
using namespace Prediction_1409EF4B0;

// @decomp va=0x1409ef4b0 symbol=GetPredictionMap_1409EF4B0 status=cleaned name=SmartAmmo_GetPredictionMap_1409EF4B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409EF4B0()
{
    static MapRegistration registration;
    g_DataMap_141723C90.parent = nullptr;
    static TypeDesc fields[] = {
        {},
        { 5, "numTargetEntities", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 13, "targetEntities", 0xc, 8, 0x2, nullptr, 32, 4 },
        { 1, "previousFractions", 0x4c, 8, 0x2, nullptr, 32, 4 },
        { 1, "currentFractions", 0x6c, 8, 0x2, nullptr, 32, 4 },
        { 5, "visiblePoints", 0x8c, 8, 0x2, nullptr, 32, 4 },
        { 1, "lastVisibleTimes", 0xac, 8, 0x2, nullptr, 32, 4 },
        { 1, "lastFullLockTimes", 0xcc, 8, 0x2, nullptr, 32, 4 },
        { 13, "storedTargets", 0xec, 8, 0x2, nullptr, 32, 4 },
        { 1, "lastNewTargetTime", 0x10c, 1, 0x2, nullptr, 4, 4 },
        { 5, "trackerCount", 0x110, 1, 0x2, nullptr, 4, 4 },
        { 13, "trackerEntities", 0x114, 8, 0x2, nullptr, 32, 4 },
        { 5, "trackerLocks", 0x134, 8, 0x2, nullptr, 32, 4 },
        { 1, "trackerTimes", 0x154, 8, 0x2, nullptr, 32, 4 },
        { 13, "previousTargetEntities", 0x178, 8, 0x0, nullptr, 40, 8 },
        { 13, "previousTrackerEntities", 0x1a0, 8, 0x0, nullptr, 40, 8 },
        { 5, "previousTrackerLocks", 0x1c8, 8, 0x0, nullptr, 40, 8 },
    };
    g_DataMap_141723C90.dataNumFields = 16;
    g_DataMap_141723C90.dataDesc = fields + 1;
    return &g_DataMap_141723C90;
}
