// Server PointTemplate datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140DEDA30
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

extern "C" void CleanupMap_141286CD0();

struct Registration
{
    Registration() { atexit(CleanupMap_141286CD0); }
};

extern "C" byte g_EntityMethods_141543A60[];
struct EntityOps
{
    void* methods;
    EntityOps() { _ReadWriteBarrier(); methods = g_EntityMethods_141543A60; }
};

static FORCEINLINE void* GetEntityOps()
{
    static EntityOps ops;
    _ReadWriteBarrier();
    return &ops;
}

extern "C" byte g_TemplateMethods_141547B40[];
struct TemplateOps
{
    void* methods;
    TemplateOps() { _ReadWriteBarrier(); methods = g_TemplateMethods_141547B40; }
};

static FORCEINLINE void* GetTemplateOps()
{
    static TemplateOps ops;
    _ReadWriteBarrier();
    return &ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172ABC0;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140DEE490();
}
using namespace EntityFields_140DEDA30;

// @decomp va=0x140deda30 symbol=GetPointTemplateDataMap status=cleaned name=GetPointTemplateDataMap subsys=server_and_world
extern "C" Map* GetPointTemplateDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172ABC0.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[0]", 0xb10, 1, 6, "Template01", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[1]", 0xb18, 1, 6, "Template02", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[2]", 0xb20, 1, 6, "Template03", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[3]", 0xb28, 1, 6, "Template04", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[4]", 0xb30, 1, 6, "Template05", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[5]", 0xb38, 1, 6, "Template06", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[6]", 0xb40, 1, 6, "Template07", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[7]", 0xb48, 1, 6, "Template08", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[8]", 0xb50, 1, 6, "Template09", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[9]", 0xb58, 1, 6, "Template10", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[10]", 0xb60, 1, 6, "Template11", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[11]", 0xb68, 1, 6, "Template12", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[12]", 0xb70, 1, 6, "Template13", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[13]", 0xb78, 1, 6, "Template14", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[14]", 0xb80, 1, 6, "Template15", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTemplateEntityNames[15]", 0xb88, 1, 6, "target", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_hTemplateEntities", 0xb90, 1, 2, nullptr, GetEntityOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_hTemplates", 0xbb0, 1, 2, nullptr, GetTemplateOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputForceSpawn", 0x0, 1, 8, "ForceSpawn", nullptr, Input_140DEE490 },
        { 11, "m_pOutputOnSpawned", 0xbd0, 1, 22, "OnEntitySpawned", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172ABC0.fields = fields + 1;
    g_Map_14172ABC0.count = 20;
    return &g_Map_14172ABC0;
}
