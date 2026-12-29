// Server AI CAI_NetworkManager datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <string.h>

namespace EntityFields_140B62F30
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141725840;
extern "C" Map g_Map_141725940;
extern "C" Map g_Map_14172C330;
extern "C" void GrenadeDetonate_140B66650();
extern "C" void GrenadeTouch_140B666A0();
extern "C" void GrenadeThink_140B66F90();
}
using namespace EntityFields_140B62F30;

// @decomp va=0x140b62f30 symbol=GetBaseGrenadeDataMap_140B62F30 status=matched name=sub_140b62f30 subsys=particles
extern "C" DECOMP_NOINLINE Map* GetBaseGrenadeDataMap_140B62F30(char* storage)
{
    static Names names = { "CBaseGrenade", 12, nullptr, 0, 0, 0 };
    g_Map_141725940.parent = &g_Map_14172C330;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasExploded", 0x24a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 6, "m_doesExplode", 0x24a1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 1, "m_DmgRadius", 0x24a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_detonateLifespan", 0x24a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_igniteDuration", 0x24ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 6, "m_hasGrenadeIgnited", 0x24b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 1, "m_grenadeCreationTime", 0x24b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_grenadeCreationOrigin", 0x24b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 10, "m_magneticData", 0x24c4, 1, 2, nullptr, nullptr, nullptr, &g_Map_141725840, 8, 0, 4 },
        { 6, "m_inSolid", 0x24cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 6, "m_alreadyImpacted", 0x24cd, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 3, "m_prevPos", 0x24d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeInitialPosition", 0x24dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeInitialVelocity", 0x24e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 5, "m_ziplineGrenadeState", 0x24f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_ziplineGrenadeAgeDelay", 0x24f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustInitialPosition", 0x24fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustInitialVelocity", 0x2508, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 1, "m_ziplineGrenadeAdjustHitTime", 0x2514, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustHitPosition", 0x2518, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustHitNormal", 0x2524, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeExpectedEndPosition", 0x2530, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 31, "m_collisionCallbackTrace", 0x2540, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 1, "m_flDamage", 0x2548, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_hThrower", 0x254c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_hOriginalThrower", 0x2550, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_parentAttachmentType", 0x2f8, 1, 4, "parent_attachment_type", nullptr, nullptr, nullptr, 4, 0, 4 },
        { 6, "m_useScriptOnDamaged", 0x2554, 1, 6, "UseScriptOnDamaged", nullptr, nullptr, nullptr, 1, 0, 1 },
        { 13, "m_launcherOwner", 0x2558, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 0, names.Get(storage, "GrenadeDetonate"), 0, 1, 32, nullptr, nullptr, GrenadeDetonate_140B66650 },
        { 0, names.Get(storage, "GrenadeTouch"), 0, 1, 32, nullptr, nullptr, GrenadeTouch_140B666A0 },
        { 0, names.Get(storage, "GrenadeThink"), 0, 1, 32, nullptr, nullptr, GrenadeThink_140B66F90 },
    };
    g_Map_141725940.count = 32;
    g_Map_141725940.fields = fields + 1;
    return &g_Map_141725940;
}
