// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for missile drift and speed-decay parameters (8 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_140A03070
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

extern "C" DataMap g_DataMap_1417238D0;
extern "C" void CleanupMap_141268670();
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_141268670); }
};
}
using namespace Prediction_140A03070;

// @decomp va=0x140a03070 symbol=GetPredictionMap_140A03070 status=cleaned name=MissileDrift_GetPredictionMap_140A03070 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A03070()
{
    static MapRegistration registration;
    g_DataMap_1417238D0.parent = nullptr;
    static TypeDesc fields[] = {
        {},
        { 1, "randomFloat", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 1, "drift_windiness", 0x4, 1, 0x2, nullptr, 4, 4 },
        { 1, "drift_intensity", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 1, "straight_time_min", 0xc, 1, 0x2, nullptr, 4, 4 },
        { 1, "straight_time_max", 0x10, 1, 0x2, nullptr, 4, 4 },
        { 1, "straight_radius_min", 0x14, 1, 0x2, nullptr, 4, 4 },
        { 1, "straight_radius_max", 0x18, 1, 0x2, nullptr, 4, 4 },
        { 1, "speed_decay", 0x1c, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_1417238D0.dataNumFields = 8;
    g_DataMap_1417238D0.dataDesc = fields + 1;
    return &g_DataMap_1417238D0;
}
