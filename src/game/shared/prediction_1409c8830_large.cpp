// @decomp-flags /GA
// Prediction typedescription map for base entity transform, velocity, and sequence state (6 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_1409C8830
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

extern "C" DataMap g_DataMap_141723CD0;
extern "C" DataMap g_DataMap_141722E60;
}
using namespace Prediction_1409C8830;

// @decomp va=0x1409c8830 symbol=GetPredictionMap_1409C8830 status=cleaned name=BaseEntityMotion_GetPredictionMap_1409C8830 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409C8830()
{
    static TypeDesc fields[] = {
        {},
        { 3, "m_localOrigin", 0x158, 1, 0x680, nullptr, 12, 4 },
        { 3, "m_localAngles", 0x164, 1, 0x680, nullptr, 12, 4 },
        { 3, "m_angNetworkAngles", 0x428, 1, 0x680, nullptr, 12, 4 },
        { 3, "m_vecVelocity", 0x41c, 1, 0x680, nullptr, 12, 4 },
        { 10, "m_SequenceTransitioner", 0xbc0, 1, 0x684, &g_DataMap_141722E60 },
        { 5, "m_camoIndex", 0xe54, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_141723CD0.dataNumFields = 6;
    g_DataMap_141723CD0.dataDesc = fields + 1;
    return &g_DataMap_141723CD0;
}
