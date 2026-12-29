// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for player melee attack state (11 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_1409DF2B0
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

extern "C" DataMap g_DataMap_141723D10;
extern "C" void CleanupMap_141267D20();
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_141267D20); }
};
}
using namespace Prediction_1409DF2B0;

// @decomp va=0x1409df2b0 symbol=GetPredictionMap_1409DF2B0 status=cleaned name=PlayerMelee_GetPredictionMap_1409DF2B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409DF2B0()
{
    static MapRegistration registration;
    g_DataMap_141723D10.parent = nullptr;
    static TypeDesc fields[] = {
        {},
        { 5, "meleeAttackParity", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 6, "attackActive", 0xc, 1, 0x2, nullptr, 1, 1 },
        { 6, "attackRecoveryShouldBeQuick", 0xd, 1, 0x2, nullptr, 1, 1 },
        { 6, "isSprintAttack", 0xe, 1, 0x2, nullptr, 1, 1 },
        { 16, "attackStartTime", 0x10, 1, 0x2, nullptr, 4, 4 },
        { 13, "attackHitEntity", 0x14, 1, 0x2, nullptr, 4, 4 },
        { 16, "attackHitEntityTime", 0x18, 1, 0x2, nullptr, 4, 4 },
        { 16, "attackLastHitNonWorldEntity", 0x1c, 1, 0x2, nullptr, 4, 4 },
        { 5, "scriptedState", 0x20, 1, 0x2, nullptr, 4, 4 },
        { 6, "pendingMeleePress", 0x24, 1, 0x2, nullptr, 1, 1 },
        { 3, "lungeBoost", 0x28, 1, 0x2, nullptr, 12, 4 },
    };
    g_DataMap_141723D10.dataNumFields = 11;
    g_DataMap_141723D10.dataDesc = fields + 1;
    return &g_DataMap_141723D10;
}
