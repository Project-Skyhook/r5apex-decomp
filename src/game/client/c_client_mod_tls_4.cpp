// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA /fp:precise
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}


namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct Plane
{
    float height;
    unsigned short flags[2];
};
struct Water
{
    char pad[0x50988];
    void* data;
    unsigned long long reserved;
    float sign, distance;
    int index;
    unsigned short flags;
    unsigned char side;
};
extern "C" Plane* g_Planes_1693B4C38;
extern "C" void** g_Data_1693B4C30;
extern "C" ConVar *g_Disable_1423305E8, *g_Force_142330688, *g_Reflect_142330868, *g_Extra_142330A48;
}

// @decomp va=0x140917b00 symbol=WaterSetup_140917B00 status=cleaned name=SetupWaterPlane subsys=client_entities
extern "C" __declspec(noinline) void WaterSetup_140917B00(Water* self)
{
    Plane& plane = g_Planes_1693B4C38[self->index];
    self->flags = plane.flags[self->side];
    self->data = g_Data_1693B4C30[self->index * 2 + self->side];
    self->sign = self->side ? -1.0f : 1.0f;
    self->reserved = 0;
    self->distance = (plane.height + 2.0f) * self->sign;
    static ConVarRef refract("r_WaterDrawRefraction");
    bool disabled = g_Disable_1423305E8->value || (self->flags & 64) || !refract.variable->value;
    bool force = !disabled && (g_Force_142330688->value || (self->flags & 128));
    bool extra = g_Extra_142330A48->value != 0;
    if (disabled)
    {
        self->flags = 32;
        return;
    }
    if (force)
        self->flags |= 3;
    if (!refract.variable->value)
        self->flags &= ~1;
    if (!g_Reflect_142330868->value)
        self->flags &= ~2;
    if (extra)
        self->flags |= 4;
    self->flags &= ~2;
}

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Vec
{
    float x, y, z;
    void operator=(const Vec& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
struct Particle
{
    char header[0x18];
    u16 handle;
    char pad[0x4a];
    Vec mins, maxs, lastMins, lastMaxs;
    char state[12];
    Object* owner;
    void* extra;
    unsigned flags;
};
struct Node
{
    Particle* effect;
    u16 prev, next;
};
struct Manager
{
    char header[0x6a];
    bool updating;
    Node* nodes;
    char pad[16];
    u16 head;
};
struct Config
{
    char header[0x2a4];
    volatile u32 fallbackBaseBits;
    float multiplier;
    float nearDist;
    float farDist;
    int cpu, detail;

    void Update(u32 b, float m, float n, float f)
    {
        multiplier = m;
        nearDist = n;
        farDist = f;
        fallbackBaseBits = b;
    }
    void SetLevel(int cpuLevel, int detailLevel)
    {
        cpu = cpuLevel;
        detail = detailLevel;
    }
};
struct Entity
{
    unsigned data, flags;
    void* ptr;
};
struct EntityList
{
    char pad[0x2c40];
    Entity entities[65536];
    char data[0x126cc8 - 0x102c40];
    u16 dirty[8192];
    long count;
};
extern "C" EntityList g_Entities_16434FF20;
extern "C" Object g_Frame_1423170F0, *g_Queue_14D414730;
extern "C" Config* g_Config_14D4E6D68;
extern "C" ConVar *g_Near_1422E2FA8, * volatile g_Far_1422D8E18, * volatile g_Detail_1422E3D38;
extern "C" bool g_Fixed_14D46CBDA;
extern "C" bool Check_14072E240(Particle*);
extern "C" void Tick_14072D0E0(Particle*, float);
extern "C" void Simulate_140730810(Manager*, float, bool);
extern "C" void Remove_14072F3B0(Manager*, Particle*);
static FORCEINLINE bool Different(const Vec& a, const Vec& b)
{
    return a.x != b.x || a.y != b.y || a.z != b.z;
}
static FORCEINLINE void UpdateBounds(Particle* particle, EntityList& list)
{
    u16 handle = particle->handle;
    if (handle == 0xffff)
        return;
    if (Different(particle->lastMins, particle->mins) || Different(particle->lastMaxs, particle->maxs))
    {
        unsigned& flags = list.entities[handle].flags;
        if (!(flags & 0x200000))
        {
            flags |= 0x200000;
            long index = _InterlockedExchangeAdd(&g_Entities_16434FF20.count, 1);
            g_Entities_16434FF20.dirty[index] = handle;
        }
        particle->lastMins = particle->mins;
        particle->lastMaxs = particle->maxs;
    }
}
}

// @decomp va=0x140731b00 symbol=AdvanceParticles_140731B00 status=cleaned name=AdvanceParticles subsys=client_entities
extern "C" DECOMP_NOINLINE void AdvanceParticles_140731B00(Manager* self, float dt, bool skip)
{
    self->updating = true;
    Call<0x130, void>(&g_Frame_1423170F0);
    static ConVarRef cpu("particle_cpu_level");
    static ConVarRef base("cl_particle_fallback_base");
    static ConVarRef multiplier("cl_particle_fallback_multiplier");
    dt = 0.1f < dt ? 0.1f : dt;
    const float farDistance = g_Far_1422D8E18->number;
    auto* config = g_Config_14D4E6D68;
    const float nearDistance = g_Near_1422E2FA8->number;
    const float scale = static_cast<const volatile ConVar*>(multiplier.variable)->number;
    u32 baseBits;
    std::memcpy(&baseBits, &base.variable->number, sizeof(baseBits));
    config->Update(baseBits, scale, nearDistance, farDistance);

    config->SetLevel(cpu.variable->value, g_Detail_1422E3D38->value);
    if (!skip)
    {
        for (u16 i = self->head; i != 0xffff; i = self->nodes[i].next)
        {
            Particle* particle = self->nodes[i].effect;
            if (particle->flags & 1)
                continue;
            if ((particle->flags & 4) && (!(particle->flags & 8) || Check_14072E240(particle)))
                particle->flags &= ~4;
            particle->flags &= ~32;
            Call<8, void>(particle->owner, dt);
            if (particle->flags & 0x800)
                particle->flags &= ~0x800;
            else
                Tick_14072D0E0(particle, dt);
            auto& list = *reinterpret_cast<EntityList*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)&g_Entities_16434FF20)));
            UpdateBounds(particle, list);
        }
    }
    if (g_Fixed_14D46CBDA)
    {
        for (float time = 0; time <= dt; time += 0.01f)
            Simulate_140730810(self, 0.01f, skip);
    }
    else
        Simulate_140730810(self, dt, skip);
    self->updating = false;
    if (!skip)
    {
        for (unsigned i = self->head; i != 0xffff; )
        {
            Particle* particle = self->nodes[i].effect;
            i = self->nodes[i].next;
            if (particle->flags & 1)
                Remove_14072F3B0(self, particle);
        }
        Call<0x138, void>(&g_Frame_1423170F0);
        Call<8, void>(g_Queue_14D414730);
    }
}
