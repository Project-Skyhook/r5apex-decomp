// @decomp-flags /GA
// Prediction typedescription map for grapple motion and swing state (18 fields).
#include <intrin.h>
#include "tier0/platform.h"

namespace Prediction_1409D0360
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
    u64         reserved1;
    u64         reserved2;
    u16         tag;
    TypeDesc()
        : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0), alignment(-1), operations(0), reserved1(0), reserved2(0), tag(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int alignment)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(alignment), operations(0), reserved1(0), reserved2(0), tag(0) {}

};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
};

extern "C" DataMap g_DataMap_141723D90;
}
using namespace Prediction_1409D0360;

// @decomp va=0x1409d0360 symbol=GetPredictionMap_1409D0360 status=cleaned name=Grapple_GetPredictionMap_1409D0360 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409D0360()
{
    static TypeDesc fields[] = {
        {},
        { 3, "m_grappleVel", 0x8, 1, 0x4100, nullptr, 12, 4 },
        { 3, "m_grapplePoints", 0x14, 4, 0x4100, nullptr, 48, 4 },
        { 5, "m_grapplePointCount", 0x44, 1, 0x4100, nullptr, 4, 4 },
        { 6, "m_grappleAttached", 0x48, 1, 0x4100, nullptr, 1, 1 },
        { 6, "m_grapplePulling", 0x49, 1, 0x4100, nullptr, 1, 1 },
        { 6, "m_grappleSwinging", 0x4a, 1, 0x4100, nullptr, 1, 1 },
        { 6, "m_grappleRetracting", 0x4b, 1, 0x4100, nullptr, 1, 1 },
        { 6, "m_grappleForcedRetracting", 0x4c, 1, 0x4100, nullptr, 1, 1 },
        { 6, "m_grappleGracePeriodFinished", 0x4d, 1, 0x4100, nullptr, 1, 1 },
        { 1, "m_grappleUsedPower", 0x50, 1, 0x4100, nullptr, 4, 4 },
        { 16, "m_grappleActivateTime", 0x54, 1, 0x4100, nullptr, 4, 4 },
        { 16, "m_grapplePullTime", 0x58, 1, 0x4100, nullptr, 4, 4 },
        { 16, "m_grappleAttachTime", 0x5c, 1, 0x4100, nullptr, 4, 4 },
        { 13, "m_grappleMeleeTarget", 0x64, 1, 0x4100, nullptr, 4, 4 },
        { 13, "m_grappleAutoAimTarget", 0x68, 1, 0x4100, nullptr, 4, 4 },
        { 16, "m_grappleDetachTime", 0x60, 1, 0x4100, nullptr, 4, 4 },
        { 1, "m_grappleSwingDetachLowSpeed", 0x74, 1, 0x4100, nullptr, 4, 4 },
        { 16, "m_grappleSwingHoldTime", 0x78, 1, 0x4100, nullptr, 4, 4 },
    };
    g_DataMap_141723D90.dataNumFields = 18;
    g_DataMap_141723D90.dataDesc = fields + 1;
    return &g_DataMap_141723D90;
}
