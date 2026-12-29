// @decomp-flags /GA
// Source Engine: Returns the lazily initialized prediction data map descriptor.
#include <intrin.h>
#include "tier0/platform.h"

namespace Prediction_140A09260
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

extern "C" DataMap g_DataMap_141723910;
}
using namespace Prediction_140A09260;

// @decomp va=0x140a09260 symbol=GetPredictionMap_140A09260 status=cleaned name=GetPredictionDataMap_140A09260 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A09260()
{
    static TypeDesc fields[] = {
        {},
        { 13, "entity", 0x8, 1, 0x100, nullptr, 4, 4 },
        { 3, "attachAcceleration", 0xc, 1, 0x100, nullptr, 12, 4 },
        { 1, "attachTime", 0x18, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_141723910.dataNumFields = 3;
    g_DataMap_141723910.dataDesc = fields + 1;
    return &g_DataMap_141723910;
}
