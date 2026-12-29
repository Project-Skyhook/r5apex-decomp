// Server Motion datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140D89640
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

struct PhysicsOps
{
    void* methods;
    int type;
};
extern "C" bool g_OpsReady_16A31D900;
extern "C" PhysicsOps g_Ops_142392EB0[3];

static FORCEINLINE PhysicsOps* MotionOps()
{
    if (!g_OpsReady_16A31D900)
    {
        g_OpsReady_16A31D900 = true;
        g_Ops_142392EB0[0].type = 0;
        g_Ops_142392EB0[1].type = 1;
        g_Ops_142392EB0[2].type = 2;
    }
    _ReadWriteBarrier();
    return &g_Ops_142392EB0[2];
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A150;
extern "C" void CleanupMap_141286590();

struct Registration
{
    Registration() { atexit(CleanupMap_141286590); }
};
}
using namespace EntityFields_140D89640;

// @decomp va=0x140d89640 symbol=GetMotionDataMap_140D89640 status=cleaned name=GetMotionDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetMotionDataMap_140D89640(void* entity)
{
    static Registration registration;
    g_Map_14172A150.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IMotionEvent", 0xb10, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pNext", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hNPC", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hEntity", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pController", 0xb28, 1, 2, nullptr, MotionOps(), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_separationDuration", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_cancelTime", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_allowIntersection", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172A150.fields = fields + 1;
    g_Map_14172A150.count = 8;
    return &g_Map_14172A150;
}
