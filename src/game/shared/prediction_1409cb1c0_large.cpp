// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for window hint basis vectors and half-extents (5 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_1409CB1C0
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

extern "C" DataMap g_DataMap_141723990;
extern "C" void CleanupMap_1412676D0();
extern "C" DataMap g_DataMap_141723890;
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_1412676D0); }
};
}
using namespace Prediction_1409CB1C0;

// @decomp va=0x1409cb1c0 symbol=GetPredictionMap_1409CB1C0 status=cleaned name=WindowHint_GetPredictionMap_1409CB1C0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409CB1C0()
{
    static MapRegistration registration;
    g_DataMap_141723990.parent = &g_DataMap_141723890;
    static TypeDesc fields[] = {
        {},
        { 3, "normal", 0xa40, 1, 0xe, nullptr, 12, 4, 0, "normal" },
        { 3, "right", 0xa4c, 1, 0xe, nullptr, 12, 4, 0, "right" },
        { 1, "halfSize", 0xa58, 2, 0x2, nullptr, 8, 4 },
        { 1, "halfSize[0]", 0xa58, 1, 0xc, nullptr, 4, 4, 0, "halfwidth" },
        { 1, "halfSize[1]", 0xa5c, 1, 0xc, nullptr, 4, 4, 0, "halfheight" },
    };
    g_DataMap_141723990.dataNumFields = 5;
    g_DataMap_141723990.dataDesc = fields + 1;
    return &g_DataMap_141723990;
}
