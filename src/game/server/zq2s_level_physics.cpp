#include <intrin.h>
namespace ServerPhysics
{
struct Hook { char pad[0x6c]; bool ready; };
struct Physics
{
    struct Methods { void* pad[8]; void* (*Create)(Physics*); };
    Methods* methods;
};
struct Material
{
    char pad[0x3c];
    unsigned short first;
    int firstId;
    unsigned short second;
    int secondId;
};
struct SurfaceProps
{
    struct Methods
    {
        void* pad[2];
        int (*Count)(SurfaceProps*);
        void* gap[2];
        bool (*Valid)(SurfaceProps*, int);
        Material* (*Get)(SurfaceProps*, int);
        const char* (*Name)(SurfaceProps*, unsigned short);
    };
    Methods* methods;
};
struct Strings
{
    struct Methods { void* pad[8]; int (*Add)(Strings*, bool, const char*, int, const void*); };
    Methods* methods;
};
struct State { char pad[0x20]; float x, y, z; };
struct ConVar { char pad[0x68]; float value; };
struct Queue { int count; void* head; };
struct Allocator
{
    struct Methods { void* unused; Queue* (*Allocate)(Allocator*, size_t); };
    Methods* methods;
};
extern Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern Physics* physics_14D4EB688;
extern void* g_Environment_14D4EA6B0;
extern void Init_140F5F320();
extern char g_Config_1427C5680, g_First_169587400, g_Second_165E28E20;
extern void Load_140AA2CD0(void*);
extern void Reset_140F69CD0(void*);
extern void Reset_140F6A590(void*);
extern SurfaceProps* g_SurfaceProps_14171F278;
extern Strings* g_Strings_14D4EC398;
extern float g_Step_165DB1CA8;
struct Step { float x, y; };
extern Step g_Time_165DB1CA0;
extern int g_Tick_165DB1CAC, g_Count_169582EE0;
extern bool g_Active_14D4ECF95, g_Ready_14D4ECF96;
extern char g_Callback_14241E1D0;
extern void* g_Handler_165DB1CB8;
extern ConVar* g_Gravity_14231ED78;
extern State** g_State_14172C018;
extern Queue* g_Queue_14D4ECBC0;
inline int Lookup(unsigned short id)
{
    const char* name = g_SurfaceProps_14171F278->methods->Name(g_SurfaceProps_14171F278, id);
    return g_Strings_14D4EC398->methods->Add(g_Strings_14D4EC398, true, name, -1, nullptr);
}
}
using namespace ServerPhysics;

// @decomp va=0x140d77200 symbol=InitLevelPhysics status=cleaned name=CPhysicsHook::vfunc_4 subsys=server_and_world
extern "C" void InitLevelPhysics(Hook* self)
{
    g_Environment_14D4EA6B0 = physics_14D4EB688->methods->Create(physics_14D4EB688);
    Init_140F5F320();
    Load_140AA2CD0(&g_Config_1427C5680);
    Reset_140F69CD0(&g_First_169587400);
    Reset_140F6A590(&g_Second_165E28E20);
    g_Time_165DB1CA0.x = g_Time_165DB1CA0.y = 0;
    g_Step_165DB1CA8 = 1.0f / 60;
    g_Tick_165DB1CAC = 0;
    auto* surfaces = g_SurfaceProps_14171F278;
    auto* methods = surfaces->methods;
    g_Active_14D4ECF95 = false;
    g_Ready_14D4ECF96 = false;
    int count = methods->Count(surfaces);
    for (int i = 0; i < count; ++i)
    {
        if (!g_SurfaceProps_14171F278->methods->Valid(g_SurfaceProps_14171F278, i))
            continue;
        Material* mat = g_SurfaceProps_14171F278->methods->Get(g_SurfaceProps_14171F278, i);
        mat->firstId = mat->first ? Lookup(mat->first) : 0;
        _ReadWriteBarrier();
        if (mat->second)
            mat->secondId = Lookup(mat->second);
        else
            mat->secondId = 0;
    }
    g_Handler_165DB1CB8 = &g_Callback_14241E1D0;
    g_Ready_14D4ECF96 = true;
    g_Count_169582EE0 = 0;
    float gravity = -g_Gravity_14231ED78->value;

    State* state = *g_State_14172C018;
    auto* alloc = g_Allocator_14D40B538;
    state->x = state->y = 0;
    state->z = gravity;
    if (!alloc)
        g_Allocator_14D40B538 = alloc = CreateGlobalMemAlloc();
    Queue* queue = alloc->methods->Allocate(alloc, sizeof(Queue));
    if (queue)
    {
        queue->head = nullptr;
        queue->count = 0;
        self->ready = true;
        g_Queue_14D4ECBC0 = queue;
    }
    else
    {
        self->ready = true;
        g_Queue_14D4ECBC0 = nullptr;
    }
}
