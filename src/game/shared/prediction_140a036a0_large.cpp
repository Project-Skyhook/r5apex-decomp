// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for projectile input/orientation state (6 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_140A036A0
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

extern "C" DataMap g_DataMap_141723950;
extern "C" void CleanupMap_141268680();
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_141268680); }
};
}
using namespace Prediction_140A036A0;

// @decomp va=0x140a036a0 symbol=GetPredictionMap_140A036A0 status=cleaned name=ProjectileInput_GetPredictionMap_140A036A0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A036A0()
{
    static MapRegistration registration;
    g_DataMap_141723950.parent = nullptr;
    static TypeDesc fields[] = {
        {},
        { 1, "timeScale", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 5, "index", 0x4, 1, 0x2, nullptr, 4, 4 },
        { 6, "adsPressed", 0x8, 1, 0x2, nullptr, 1, 1 },
        { 6, "afterBurn", 0x9, 1, 0x2, nullptr, 1, 1 },
        { 1, "up", 0xc, 3, 0x2, nullptr, 12, 4 },
        { 1, "right", 0x18, 3, 0x2, nullptr, 12, 4 },
    };
    g_DataMap_141723950.dataNumFields = 6;
    g_DataMap_141723950.dataDesc = fields + 1;
    return &g_DataMap_141723950;
}
