// @decomp-flags /GA
// Prediction typedescription map for C_Zipline per-frame physics arrays (6 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_140A0C460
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

extern "C" DataMap g_DataMap_141723A90;
extern "C" DataMap g_DataMap_1417239D0;
}
using namespace Prediction_140A0C460;

// @decomp va=0x140a0c460 symbol=GetPredictionMap_140A0C460 status=cleaned name=PredMapInit<C_Zipline> subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A0C460()
{
    static TypeDesc fields[] = {
        {},
        { 10, "m_ziplinePhysics", 0xa00, 1, 0x6, &g_DataMap_1417239D0 },
        { 6, "m_detachEndOnUse", 0xd54, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_currentFrameZipline.numZiplinePoints", 0xe40, 1, 0x2000, nullptr, 4, 4 },
        { 3, "m_currentFrameZipline.ziplinePositions", 0xe44, 16, 0x2000, nullptr, 192, 4, 0.1f },
        { 3, "m_currentFrameZipline.ziplinePreviousPositions", 0xf04, 16, 0x2000, nullptr, 192, 4, 0.1f },
        { 1, "m_currentFrameZipline.ziplineDistances", 0xfc4, 15, 0x2000, nullptr, 60, 4, 0.1f },
    };
    g_DataMap_141723A90.dataNumFields = 6;
    g_DataMap_141723A90.dataDesc = fields + 1;
    return &g_DataMap_141723A90;
}
