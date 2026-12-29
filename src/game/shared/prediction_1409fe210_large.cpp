// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for projectile bounce and growth state (10 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_1409FE210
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

extern "C" DataMap g_DataMap_141723C50;
extern "C" void CleanupMap_141268600();
extern "C" DataMap g_DataMap_141723B10;
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_141268600); }
};
}
using namespace Prediction_1409FE210;

// @decomp va=0x1409fe210 symbol=GetPredictionMap_1409FE210 status=cleaned name=ProjectileBounce_GetPredictionMap_1409FE210 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409FE210()
{
    static MapRegistration registration;
    g_DataMap_141723C50.parent = &g_DataMap_141723B10;
    static TypeDesc fields[] = {
        {},
        { 5, "m_bounceCount", 0x2800, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_maxBounceCount", 0x2804, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_doesGrow", 0x2808, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_growStartSize", 0x280c, 1, 0x2, nullptr, 4, 4 },
        { 17, "m_growStage1Tick", 0x2810, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_growStage1Size", 0x2814, 1, 0x2, nullptr, 4, 4 },
        { 17, "m_growStage2Tick", 0x2818, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_growStage2Size", 0x281c, 1, 0x2, nullptr, 4, 4 },
        { 17, "m_growStageFinalTick", 0x2820, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_growStageFinalSize", 0x2824, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141723C50.dataNumFields = 10;
    g_DataMap_141723C50.dataDesc = fields + 1;
    return &g_DataMap_141723C50;
}
