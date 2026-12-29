// Server PrioritizedEvent datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140D0EE10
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
extern "C" Map g_Map_141727D10;
extern "C" byte g_SaveOps_14238F3F8[];
extern "C" byte g_SaveOps_14238F1C8[];
extern "C" void CleanupMap_141284840();

struct Registration
{
    Registration() { atexit(CleanupMap_141284840); }
};
}
using namespace EntityFields_140D0EE10;

// @decomp va=0x140d0ee10 symbol=GetPrioritizedEventDataMap status=cleaned name=GetPrioritizedEventDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetPrioritizedEventDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727D10.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_type", 0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flFireTime", 0x4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTarget", 0x8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTargetInput", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pActivator", 0x18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pCaller", 0x1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iOutputID", 0x20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pEntTarget", 0x24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_scriptFunc", 0x28, 1, 2, nullptr, SaveOps(g_SaveOps_14238F3F8), nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_VariantValue", 0x38, 1, 2, nullptr, g_SaveOps_14238F1C8, nullptr, nullptr, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_VariantScriptValue", 0x50, 1, 2, nullptr, g_SaveOps_14238F1C8, nullptr, nullptr, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNext", 0x68, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pPrev", 0x70, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727D10.count = 13;
    g_Map_141727D10.fields = fields + 1;
    return &g_Map_141727D10;
}
