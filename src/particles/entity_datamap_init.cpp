// Entity datamap descriptor initializers.
// @decomp-flags /GA
// @decomp-remove-flag /GT

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// entity datamap initializers


namespace ParticlesDatamaps_W12
{
struct __declspec(align(16)) TypeDesc
{
    s32 fieldType;
    const char* fieldName;
    s32 fieldOffset;
    u16 fieldSize;
    s32 flags;
    const char* externalName;
    void* pSaveOps;
    u64 bindingFirst;
    u64 bindingSecond;
    s32 fieldSizeInBytes;
    u8 packed;
    s32 alignment;
    u64 operations;
    int reserved1;
    float tolerance;
    int reserved2, reserved3;
    u16 tag;

    constexpr TypeDesc(int type, const char* name, int offset, u16 count, int options, const char* ext, void* ops,
                       u64 b0, u64 b1, int bytes, u8 pk, int align, u64 op, u64 r1, u64 r2, u16 tg)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(ext), pSaveOps(ops), bindingFirst(b0), bindingSecond(b1),
          fieldSizeInBytes(bytes), packed(pk), alignment(align), operations(op),
          reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(tg) {}

    FORCEINLINE TypeDesc(int type, const char* name, int offset, u16 count, int options, const char* ext, void* ops, int bytes, int align, bool barrier = false)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(ext), pSaveOps(barrier ? (_ReadWriteBarrier(), ops) : ops), bindingFirst(0), bindingSecond(0),
          fieldSizeInBytes(bytes), packed(1), alignment(align), operations(0),
          reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}

    FORCEINLINE TypeDesc(int type, const char* name, int offset, u16 count, int options, int bytes, int align, u8 pk = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), bindingFirst(0), bindingSecond(0),
          fieldSizeInBytes(bytes), packed(pk), alignment(align), operations(0),
          reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}
};
static_assert(sizeof(TypeDesc) == 0x70, "TypeDesc layout");

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
    u8 pad0c[0x1c];
    DataMap* baseMap;
};

template <void (*Dtor)()>
struct StaticDtor
{
    DataMap* p;
    StaticDtor() : p(nullptr) {}
    ~StaticDtor() { Dtor(); }
};

extern "C" void Dtor_14126BAD0();
extern "C" u8 g_SaveOps_14238CE08[];
extern "C" DataMap g_DataMap_141725A00;

} // namespace ParticlesDatamaps_W12

using namespace ParticlesDatamaps_W12;

// @decomp va=0x140b87970 symbol=DataMapInit_140B87970 status=cleaned name=sub_140b87970 subsys=particles
extern "C" DECOMP_NOINLINE DataMap* DataMapInit_140B87970()
{
    static StaticDtor<Dtor_14126BAD0> s_guard;
    (void)&s_guard;
    g_DataMap_141725A00.baseMap = nullptr;
    static TypeDesc fields[34] = {
        { 1, "m_flStartTime", 0x008, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iWindSeed", 0x00c, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iMinWind", 0x010, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iMaxWind", 0x014, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_windRadius", 0x018, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iMinGust", 0x01c, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iMaxGust", 0x020, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 1, "m_flMinGustDelay", 0x024, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 1, "m_flMaxGustDelay", 0x028, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 1, "m_flGustDuration", 0x02c, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iGustDirChange", 0x030, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 3, "m_location", 0x034, 1, 0x02, nullptr, nullptr, 0, 0, 12, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iszGustSound", 0x040, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iWindDir", 0x044, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 1, "m_flWindSpeed", 0x048, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 3, "m_currentWindVector", 0x04c, 1, 0x02, nullptr, nullptr, 0, 0, 12, 0, 4, 0, 0, 0, 0 },
        { 3, "m_CurrentSwayVector", 0x058, 1, 0x02, nullptr, nullptr, 0, 0, 12, 0, 4, 0, 0, 0, 0 },
        { 3, "m_PrevSwayVector", 0x064, 1, 0x02, nullptr, nullptr, 0, 0, 12, 0, 4, 0, 0, 0, 0 },
        { 5, "m_iInitialWindDir", 0x070, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 1, "m_flInitialWindSpeed", 0x074, 1, 0x02, nullptr, nullptr, 0, 0, 4, 0, 4, 0, 0, 0, 0 },
        { 11, "m_OnGustStart", 0x078, 1, 0x16, "OnGustStart", g_SaveOps_14238CE08, 40, 8, true },
        { 11, "m_OnGustEnd", 0x0a0, 1, 0x16, "OnGustEnd", g_SaveOps_14238CE08, 40, 8 },
        { 1, "m_flVariationTime", 0x0c8, 1, 0x02, 4, 4 },
        { 1, "m_flSimTime", 0x0cc, 1, 0x02, 4, 4 },
        { 1, "m_flSwitchTime", 0x0d0, 1, 0x02, 4, 4 },
        { 1, "m_flAveWindSpeed", 0x0d4, 1, 0x02, 4, 4 },
        { 6, "m_bGusting", 0x0d8, 1, 0x02, 1, 1 },
        { 1, "m_flWindAngleVariation", 0x0dc, 1, 0x02, 4, 4 },
        { 1, "m_flWindSpeedVariation", 0x0e0, 1, 0x02, 4, 4 },
        { 5, "m_iEntIndex", 0x0e4, 1, 0x02, 4, 4 },
        { 0, "m_Stream", 0x0e8, 1, 0x00, 56, 8, 1 },
        { 0, "m_WindVariationStream", 0x120, 1, 0x00, 56, 8, 1 },
        { 0, "m_WindAveQueue", 0x158, 1, 0x00, 56, 8 },
        { 0, "m_WindVariationQueue", 0x190, 1, 0x00, 56, 8 },
    };
    g_DataMap_141725A00.dataDesc = fields;
    g_DataMap_141725A00.dataNumFields = 34;
    return &g_DataMap_141725A00;
}
