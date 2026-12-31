// @decomp-flags /fp:precise
// @decomp-ltcg
#include "mathlib/vector.h"
#include <cstring>
#include <intrin.h>

namespace BreakableGlass
{
namespace CombatRecipients
{
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
struct SoundFilter : Filter
{
    bool missing;
    u64 hash;
    float duration;
};
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

extern "C" bool g_eraseRecipients_1423A2C38;


struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace CombatRecipients;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_1415B3F68[];


inline CombatRecipients::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}


static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

struct EventData;
extern "C" EventData* LookupEvent_14103E210(const char*, u64*, float*);
extern "C" void BuildFilter_14103E3D0(SoundFilter*, const Vector*, EventData*);

struct EventSystem
{
    virtual void Dispatch(bool, int, u64, int, int, const Vector*, float, bool, Filter*) = 0;
};
extern "C" EventSystem* g_events_14D4EC4C0;
extern "C" u8* g_state_1427D6EE8;

static DECOMP_NOINLINE float DispatchToPhase_14103E640(void*, const Vector* origin, const char* name, u64 phase)
{
    alignas(16) SoundFilter filter;
    filter.methods = g_methods_1415B3F68;
    filter.growSize = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.duration = 0.f;
    EventData* event = LookupEvent_14103E210(name, &filter.hash, &filter.duration);
    BuildFilter_14103E3D0(&filter, origin, event);
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (player && (*reinterpret_cast<u64*>(player + 0xae8) & phase))
            AddRecipient(&filter, player);
    }
    if (filter.missing)
        return 0.f;
    if (!*reinterpret_cast<int*>(g_state_1427D6EE8 + 0x6c))
        g_events_14D4EC4C0->Dispatch(true, 0, filter.hash, 0, 0, origin, 0.f, filter.duration <= 0.f || filter.duration >= 5.f, &filter);
    return filter.duration;
}


__declspec(dllexport) float EmitGlassEvent(const Vector* origin, const char* name, u64 phase)
{
    return DispatchToPhase_14103E640(nullptr, origin, name, phase);
}

namespace GlassEffects
{
struct Glass
{
    char pad[0xae8];
    u64 phase;
    char gap[0xc48 - 0xaf0];
    int material;
};
struct Effects
{
    struct Methods
    {
        void* pad[12];
        void (*Break)(Effects*, Filter*, const Vector*, const Vector*, const Vector*, const Vector*, float, float, float, int);
    };
    Methods* methods;
};
extern Effects g_Effects_1427B2890;
extern void* g_methods_1414DC080[];
}
using namespace GlassEffects;

// @decomp va=0x140d514d0 symbol=BreakGlass status=cleaned name=BreakGlass subsys=server_and_world
extern "C" void BreakGlass(Glass* self, const Vector& origin, const Vector& angles,
    const Vector& velocity, const Vector& force, float width, float height, int)
{
    Vector position = origin;
    Vector speed = velocity;
    Filter filter;
    filter.methods = g_methods_1414DC080;
    filter.players = nullptr;
    filter.capacity = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    filter.delay = true;
    g_Effects_1427B2890.methods->Break(&g_Effects_1427B2890, &filter, &position, &angles, &speed, &force,
        width, height, 4.0f, self->material);
    DispatchToPhase_14103E640(nullptr, &origin, "Breakable.MatGlass", self->phase);
}

namespace WindowPane
{
struct Glass
{
    char pad[0xae8];
    u64 phase;
    char gap[0xc10 - 0xaf0];
    int width, height;
    float paneWidth, paneHeight;
    char gap2[0x30];
    float cells[16][16];
    char gap3[0x38];
    Vector normal, up, right, origin;
};
struct Pane
{
    struct Methods { void* pad[23]; void (*Spawn)(Pane*); };
    Methods* methods;
    char pad[0x50];
    short index;
    char gap[0x490 - 0x5a];
    void (*touch)(void*, u8*);
    char gap2[0xb34 - 0x498];
    int style;
};
struct Created { void* methods; Pane* entity; };
struct Dictionary
{
    virtual void Unknown() = 0;
    virtual Created* Create(const char*) = 0;
};
struct Random
{
    struct Methods { void* pad[2]; float (*Uniform)(Random*, float, float); int (*Integer)(Random*, int, int); };
    Methods* methods;
    float Uniform(float a, float b) { return methods->Uniform(this, a, b); }
    int Integer(int a, int b) { return methods->Integer(this, a, b); }
};
struct ConVar { char pad[0x68]; float value; };
extern "C"
{
extern ConVar* g_Speed_14241D398;
extern Random g_Random_14241D000;
extern Dictionary* GetFactoryDictionary_140E36520();
extern short g_forcedIndex_141725748;
extern void RegisterEntity_140D37B30(int, Pane*);
extern void Entity_ScheduleGridStep_140D51090(Glass*, int, int);
extern void VectorAngles_14042C710(const Vector&, const Vector&, Vector&);
extern void SetLocalTransform_140D02400(Pane*, const Vector&, const Vector&);
void Ent_DispatchIfStateNot7_SEO2(void*, u8*);
extern void Angular_140D026B0(Pane*, const Vector&);
extern void Velocity_140D01D90(Pane*, const Vector&);
}

static FORCEINLINE void Spin(Pane* pane, float rate)
{
    Vector v;
    v.x = g_Random_14241D000.Uniform(-rate, rate);
    v.y = g_Random_14241D000.Uniform(-rate, rate);
    v.z = g_Random_14241D000.Uniform(-rate, rate);
    Angular_140D026B0(pane, v);
}

// @decomp va=0x140d510f0 size=980 symbol=SpawnWindowPane status=cleaned name=SpawnWindowPane subsys=server_and_world
extern "C" void SpawnWindowPane(Glass* self, int x, int y)
{
    if (x < 0 || x >= self->width || y < 0 || y >= self->height || self->cells[x][y] == -1)
        return;
    Entity_ScheduleGridStep_140D51090(self, x, y);
    Vector pos, angles;
    {
        Vector right = self->right;
        Vector up = self->up;
        float xOffset = x + 0.5f;
        float yOffset = y + 0.5f;
        float height = self->paneHeight;
        float width = self->paneWidth;
        pos.x = self->origin.x + right.x * xOffset * width + up.x * yOffset * height;
        pos.y = self->origin.y + right.y * xOffset * width + up.y * yOffset * height;
        pos.z = self->origin.z + right.z * xOffset * width + up.z * yOffset * height;
    }
    VectorAngles_14042C710(self->normal, self->up, angles);
    DispatchToPhase_14103E640(nullptr, &pos, "Breakable.MatGlass", self->phase);
    Created* created = GetFactoryDictionary_140E36520()->Create("window_pane");
    g_forcedIndex_141725748 = -1;
    if (created)
    {
        Pane* pane = created->entity;
        RegisterEntity_140D37B30(-1, pane);
        if (!pane)
            return;
        if (pane->index != -1)
        {
            SetLocalTransform_140D02400(pane, pos, angles);
            pane->methods->Spawn(pane);
            pane->touch = Ent_DispatchIfStateNot7_SEO2;
            Spin(pane, 50.0f);
            int style = g_Random_14241D000.Integer(0, 2);
            if (pane->style != style)
            {
                if (pane->index != -1)
                    _InterlockedOr16(reinterpret_cast<short*>(g_globals_14D4EC368->data + 0x40) + pane->index, 0x200);
                pane->style = style;
            }
        }
        Spin(pane, 120.0f);
        float speed = g_Speed_14241D398->value;
        float sy = g_Random_14241D000.Uniform(speed * -1.0f, speed);
        float sx = g_Random_14241D000.Uniform(speed * -1.0f, speed);
        Vector velocity = {sx, sy, 0};
        Velocity_140D01D90(pane, velocity);
    }
}
} // namespace WindowPane
} // namespace BreakableGlass
