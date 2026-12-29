// @decomp-flags /GA
// Prediction typedescription map for per-frame smart-ammo target fractions (12 fields).
#include <intrin.h>
#include "tier0/platform.h"

namespace Prediction_1409F2040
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

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int alignment, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(alignment), operations(0), reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}

};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
};

extern "C" DataMap g_DataMap_141723B90;
}
using namespace Prediction_1409F2040;

// @decomp va=0x1409f2040 symbol=GetPredictionMap_1409F2040 status=cleaned name=SmartAmmoFrame_GetPredictionMap_1409F2040 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409F2040()
{
    static TypeDesc fields[] = {
        {},
        { 5, "numTargetEntities", 0x8, 1, 0x100, nullptr, 4, 4 },
        { 13, "targetEntities", 0xc, 8, 0x100, nullptr, 32, 4 },
        { 1, "currentFrameSmartAmmoFractions", 0x2c, 8, 0x2000, nullptr, 32, 4, 0.050000001f },
        { 5, "visiblePoints", 0x8c, 8, 0x100, nullptr, 32, 4 },
        { 16, "lastVisibleTimes", 0xac, 8, 0x100, nullptr, 32, 4, 0.050000001f },
        { 16, "lastFullLockTimes", 0xcc, 8, 0x100, nullptr, 32, 4, 0.050000001f },
        { 13, "storedTargets", 0xec, 8, 0x100, nullptr, 32, 4 },
        { 16, "lastNewTargetTime", 0x10c, 1, 0x100, nullptr, 4, 4, 0.050000001f },
        { 5, "trackerCount", 0x110, 1, 0x100, nullptr, 4, 4 },
        { 13, "trackerEntities", 0x114, 8, 0x100, nullptr, 32, 4 },
        { 5, "trackerLocks", 0x134, 8, 0x100, nullptr, 32, 4 },
        { 16, "trackerTimes", 0x154, 8, 0x100, nullptr, 32, 4, 0.050000001f },
    };
    g_DataMap_141723B90.dataNumFields = 12;
    g_DataMap_141723B90.dataDesc = fields + 1;
    return &g_DataMap_141723B90;
}
