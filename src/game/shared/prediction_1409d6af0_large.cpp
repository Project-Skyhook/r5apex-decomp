// @decomp-flags /GA
// Prediction typedescription map for grapple hook transform and parent attachment state (8 fields).
#include <intrin.h>
#include "tier0/platform.h"

namespace Prediction_1409D6AF0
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
    s32         n50;
    u8          b54;
    s32         n58;
    u64         u60;
    u64         u68;
    u64         u70;
    u16         w78;
    TypeDesc()
        : binding(MakeBinding(true)), embedded(nullptr), n50(0), b54(0), n58(-1), u60(0), u68(0), u70(0), w78(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int alignment)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          n50(bytes), b54(0), n58(alignment), u60(0), u68(0), u70(0), w78(0) {}

};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
};

extern "C" DataMap g_DataMap_141723AD0;
}
using namespace Prediction_1409D6AF0;

// @decomp va=0x1409d6af0 symbol=GetPredictionMap_1409D6AF0 status=cleaned name=GrappleHook_GetPredictionMap_1409D6AF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_1409D6AF0()
{
    static TypeDesc fields[] = {
        {},
        { 3, "m_localOrigin", 0x158, 1, 0x6400, nullptr, 12, 4 },
        { 3, "m_localAngles", 0x164, 1, 0x6400, nullptr, 12, 4 },
        { 13, "m_pMoveParent", 0x118, 1, 0x6000, nullptr, 4, 4 },
        { 5, "m_parentAttachmentType", 0x7ec, 1, 0x6000, nullptr, 4, 4 },
        { 5, "m_parentAttachmentIndex", 0x7f0, 1, 0x4100, nullptr, 4, 4 },
        { 5, "m_parentAttachmentHitbox", 0x7f4, 1, 0x4100, nullptr, 4, 4 },
        { 5, "m_visibilityFlags", 0x3e8, 1, 0x4100, nullptr, 4, 4 },
        { 13, "m_grappleZipline", 0x1300, 1, 0x4100, nullptr, 4, 4 },
    };
    g_DataMap_141723AD0.dataNumFields = 8;
    g_DataMap_141723AD0.dataDesc = fields + 1;
    return &g_DataMap_141723AD0;
}
