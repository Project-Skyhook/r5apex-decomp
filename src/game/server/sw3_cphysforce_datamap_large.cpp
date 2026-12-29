// Server CPhysForce datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CPhysForceDataMap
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
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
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
extern "C" Map g_Map_14172A050;
extern "C" Map g_Map_14172A5D0;
extern "C" void Input_140D8E380();
extern "C" void Input_140D8E390();
extern "C" void Input_140D8E3A0();
extern "C" void Input_140D8E5A0();

// @decomp va=0x140d8dce0 symbol=GetPhysForceDataMap status=cleaned name=GetPhysForceDataMap subsys=server_and_world
extern "C" Map* GetPhysForceDataMap(char* storage)
{
    static Names names = { "CPhysForce", 10, nullptr, 0, 0, 0 };
    g_Map_14172A050.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pController", 0xb10, 1, 2, nullptr, MotionOps(), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_nameAttach", 0xb18, 1, 6, "attach1", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_force", 0xb20, 1, 6, "force", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_forceTime", 0xb24, 1, 6, "forcetime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_attachedObject", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_integrator", 0xb30, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172A5D0, 64, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputActivate", 0x0, 1, 8, "Activate", nullptr, Input_140D8E380 },
        { 0, "InputDeactivate", 0x0, 1, 8, "Deactivate", nullptr, Input_140D8E390 },
        { 1, "InputForceScale", 0x0, 1, 8, "scale", nullptr, Input_140D8E3A0 },
        { 0, names.Get(storage, "ForceOff"), 0x0, 1, 32, nullptr, nullptr, Input_140D8E5A0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172A050.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172A050.fields = &fields[1];
    }
    else
    {
        g_Map_14172A050.count = 1;
        g_Map_14172A050.fields = fields;
    }
    return &g_Map_14172A050;
}
}
