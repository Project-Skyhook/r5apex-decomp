// @decomp-flags /GA
// @decomp-remove-flag /GT
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace ClientPredMaps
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
        : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0),
          alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0),
          reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}
};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
    u8 pad0c[0x1c];
    void* pBaseMap;
};

template <void (*Dtor)()>
struct StaticDtor
{
    DataMap* p;
    StaticDtor() : p(nullptr) {}
    ~StaticDtor() { Dtor(); }
};

extern "C" void Dtor_14124B610();
extern "C" void Dtor_14124DDE0();
extern "C" DataMap g_DataMap_141722A40;
extern "C" DataMap g_DataMap_141722AC0;
extern "C" DataMap g_DataMap_141722B60;
extern "C" DataMap g_DataMap_141723560;
} // namespace ClientPredMaps

using namespace ClientPredMaps;

// @decomp va=0x1408525d0 symbol=PredMapInit_PropSpawnData status=cleaned name=PredMapInit<PropSpawnData> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_PropSpawnData()
{
    static StaticDtor<Dtor_14124B610> s_guard;
    (void)&s_guard;
    g_DataMap_141722AC0.pBaseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 5, "type", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 13, "hEntity", 0x4, 1, 0x2, nullptr, 4, 4 },
        { 2, "fieldName", 0x8, 1, 0x2, nullptr, 8, 8 },
        { 2, "modelName", 0x10, 1, 0x2, nullptr, 8, 8 },
        { 24, "positionAndOrientation", 0x18, 1, 0x2, nullptr, 48, 4 },
        { 3, "velocity", 0x48, 1, 0x2, nullptr, 12, 4 },
        { 3, "angularVelocity", 0x54, 1, 0x2, nullptr, 12, 4 },
    };
    g_DataMap_141722AC0.dataNumFields = 7;
    g_DataMap_141722AC0.dataDesc = fields + 1;
    return &g_DataMap_141722AC0;
}

// @decomp va=0x1408a2230 symbol=PredMapInit_ReflectDamage status=cleaned name=PredMapInit<ReflectDamage> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_ReflectDamage()
{
    static StaticDtor<Dtor_14124DDE0> s_guard;
    (void)&s_guard;
    g_DataMap_141722A40.pBaseMap = &g_DataMap_141722B60;
    static TypeDesc fields[] = {
        {},
        { 6, "m_reflectDamage", 0x80, 1, 0x2, nullptr, 1, 1 },
        { 3, "m_damageForceDirections", 0x84, 1, 0x2, nullptr, 12, 4 },
        { 13, "m_hTarget", 0x90, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141722A40.dataNumFields = 3;
    g_DataMap_141722A40.dataDesc = fields + 1;
    return &g_DataMap_141722A40;
}

// @decomp va=0x140853dd0 symbol=PredMapInit_VelocityWindow status=cleaned name=PredMapInit<VelocityWindow> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_VelocityWindow()
{
    static TypeDesc fields[] = {
        {},
        { 3, "velocity", 0x8, 1, 0x100, nullptr, 12, 4 },
        { 16, "beginTime", 0x14, 1, 0x100, nullptr, 4, 4 },
        { 16, "endTime", 0x18, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_141723560.dataNumFields = 3;
    g_DataMap_141723560.dataDesc = fields + 1;
    return &g_DataMap_141723560;
}
