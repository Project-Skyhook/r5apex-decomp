// Server EventAction datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140D0CA20
{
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

static FORCEINLINE void* SaveOps(void* ops)
{
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_141727680;
extern "C" byte g_SaveOps_14238F3F8[];
extern "C" void CleanupMap_141284650();

struct Registration
{
    Registration() { atexit(CleanupMap_141284650); }
};
}
using namespace EntityFields_140D0CA20;

// @decomp va=0x140d0ca20 symbol=GetEventActionDataMap status=cleaned name=GetEventActionDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEventActionDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727680.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_type", 0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTarget", 0x8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTargetInput", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iParameter", 0x18, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_scriptEnt", 0x20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_scriptFunc", 0x28, 1, 2, nullptr, SaveOps(g_SaveOps_14238F3F8), nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDelay", 0x38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nTimesToFire", 0x3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iIDStamp", 0x40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNext", 0x48, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727680.count = 10;
    g_Map_141727680.fields = fields + 1;
    return &g_Map_141727680;
}
