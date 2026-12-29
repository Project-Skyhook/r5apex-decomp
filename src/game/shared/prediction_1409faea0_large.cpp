// @decomp-remove-flags /GT
// @decomp-flags /GA
// Prediction typedescription map for vortex sphere state (12 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_1409FAEA0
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

extern "C" DataMap g_DataMap_141723D50;
extern "C" void CleanupMap_1412685C0();
extern "C" DataMap g_DataMap_14171FAE0;
struct MapRegistration
{
    MapRegistration() { atexit(CleanupMap_1412685C0); }
};
}
using namespace Prediction_1409FAEA0;

// @decomp va=0x1409faea0 symbol=GetPredictionMap_1409FAEA0 status=cleaned name=VortexSphere_GetPredictionMap_1409FAEA0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409FAEA0()
{
    static MapRegistration registration;
    g_DataMap_141723D50.parent = &g_DataMap_14171FAE0;
    static TypeDesc fields[] = {
        {},
        { 6, "m_enabled", 0xa00, 1, 0x6, nullptr, 1, 1, 0, "enabled" },
        { 1, "m_radius", 0xa04, 1, 0x6, nullptr, 4, 4, 0, "radius" },
        { 1, "m_height", 0xa08, 1, 0x6, nullptr, 4, 4, 0, "height" },
        { 1, "m_bulletFov", 0xa0c, 1, 0x6, nullptr, 4, 4, 0, "bullet_fov" },
        { 5, "m_bulletAbsorbedCount", 0xa10, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_projectileAbsorbedCount", 0xa14, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_ownerWeapon", 0xa18, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_vortexEffect", 0xa1c, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_vortexLocalAngles", 0xa20, 1, 0x2, nullptr, 12, 4 },
        { 2, "m_gunAttachment", 0xa30, 1, 0x2, nullptr, 8, 8 },
        { 31, "m_listPrev", 0xa38, 1, 0x0, nullptr, 8, 8 },
        { 31, "m_listNext", 0xa40, 1, 0x0, nullptr, 8, 8 },
    };
    g_DataMap_141723D50.dataNumFields = 12;
    g_DataMap_141723D50.dataDesc = fields + 1;
    return &g_DataMap_141723D50;
}
