// @decomp-flags /GA
// Prediction typedescription map for zipline geometry and attached entity state (10 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_140A09530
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

extern "C" DataMap g_DataMap_1417239D0;
extern "C" DataMap g_DataMap_141723910;
extern "C" DataMap g_DataMap_141723A50;
}
using namespace Prediction_140A09530;

// @decomp va=0x140a09530 symbol=GetPredictionMap_140A09530 status=cleaned name=ZiplineState_GetPredictionMap_140A09530 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A09530()
{
    static TypeDesc fields[] = {
        {},
        { 5, "m_ziplineType", 0xc, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_ziplineStart", 0x10, 1, 0x100, nullptr, 12, 4, 0.1f },
        { 3, "m_ziplineEnd", 0x1c, 1, 0x100, nullptr, 12, 4, 0.1f },
        { 10, "m_nodes", 0x28, 16, 0x6, &g_DataMap_141723A50 },
        { 5, "m_numNodes", 0x228, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_springDistance", 0x22c, 1, 0x100, nullptr, 4, 4, 0.1f },
        { 1, "m_remainingUnsimulatedTime", 0x234, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 10, "m_attachedEntities", 0x240, 8, 0x6, &g_DataMap_141723910 },
        { 5, "m_numAttachedEntities", 0x340, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_ziplineOwner", 0x344, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_1417239D0.dataNumFields = 10;
    g_DataMap_1417239D0.dataDesc = fields + 1;
    return &g_DataMap_1417239D0;
}
