// @decomp-flags /fp:precise
// Server temporary-entity recipient filter and Test() dispatch methods.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace TempEntityTests
{
struct Vector { float x, y, z; };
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
extern "C" bool g_eraseRecipients_1423A2C38;

extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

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
using namespace TempEntityTests;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_1414DC080[];
extern "C" int g_model_14D4EE890;

inline TempEntityTests::Filter::~Filter()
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

static FORCEINLINE void Broadcast(u8* self)
{
    Filter filter;
    filter.methods = g_methods_1414DC080;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    using Create = void (*)(u8*, Filter*);
    (*reinterpret_cast<Create**>(self))[4](self, &filter);
}

template<class T>
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
        field = value;
}

static FORCEINLINE Vector& SetPoint(u8* self, int offset, const Vector& v)
{
    Vector& point = *reinterpret_cast<Vector*>(self + offset);
    if (v.x != point.x || v.y != point.y || v.z != point.z)
    {
        point.x = v.x;
        point.y = v.y;
        point.z = v.z;
    }
    return point;
}

extern "C" void Forward_14042C150(const Vector*, Vector*);
extern "C" float g_epsilon_163FEA524;

static FORCEINLINE Vector NormalizeXY(Vector forward)
{
    forward.z = 0.0f;
    float xSquared = forward.x * forward.x;
    float squared = xSquared + forward.y * forward.y + forward.z * forward.z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_epsilon_163FEA524)));
    forward.x *= scale;
    forward.y *= scale;
    forward.z *= scale;
    return forward;
}

struct Effects
{
    struct Methods
    {
        void* reserved;
        bool (*Blocked)(Effects*, Filter*);
    }* methods;
};

extern "C" Effects g_effects_1427B2890;
extern "C" u8* g_setting_1427AD0E8;
extern "C" void* g_models_14D4ECBF8;
extern "C" u8 g_event_1427B7890[];
extern "C" void CopyEffect_140E1F310(void*, const u8*);
extern "C" void Dispatch_140D0C790(u8*, Filter*);

// @decomp va=0x140e1d1b0 symbol=CTEBeamEnts_Test_140E1D1B0 status=cleaned name=CTEBeamEnts::Test subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTEBeamEnts_Test_140E1D1B0(u8* self, const Vector*, const Vector*)
{
    Set(self, 0x58, 1);
    Set(self, 0x5c, 0);
    Set(self, 0x18, g_model_14D4EE890);
    Set(self, 0x20, 0);
    Set(self, 0x24, 10);
    Set(self, 0x28, 2.0f);
    Set(self, 0x2c, 1.0f);
    Set(self, 0x38, 1.0f);
    Set(self, 0x3c, 127);
    Set(self, 0x40, 63);
    Set(self, 0x44, 0);
    Set(self, 0x48, 150);
    Set(self, 0x4c, 1);
    Broadcast(self);
}

// @decomp va=0x140e1d940 symbol=CTEBeamRing_Test_140E1D940 status=cleaned name=CTEBeamRing::Test subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTEBeamRing_Test_140E1D940(u8* self, const Vector*, const Vector*)
{
    Set(self, 0x58, 1);
    Set(self, 0x5c, 0);
    Set(self, 0x18, g_model_14D4EE890);
    Set(self, 0x20, 0);
    Set(self, 0x24, 2);
    Set(self, 0x28, 10.0f);
    Set(self, 0x2c, 2.0f);
    Set(self, 0x38, 1.0f);
    Set(self, 0x3c, 255);
    Set(self, 0x40, 255);
    Set(self, 0x44, 0);
    Set(self, 0x48, 127);
    Set(self, 0x4c, 5);
    Broadcast(self);
}

// @decomp va=0x140e1dc10 symbol=CTEBeamRingPoint_Test_140E1DC10 status=cleaned name=CTEBeamRingPoint::Test subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTEBeamRingPoint_Test_140E1DC10(u8* self, const Vector* origin, const Vector*)
{
    SetPoint(self, 0x58, *origin);
    Set(self, 0x68, 256.0f);
    Set(self, 0x64, 16.0f);
    Set(self, 0x18, g_model_14D4EE890);
    Set(self, 0x20, 0);
    Set(self, 0x24, 2);
    Set(self, 0x28, 10.0f);
    Set(self, 0x2c, 2.0f);
    Set(self, 0x38, 1.0f);
    Set(self, 0x3c, 255);
    Set(self, 0x40, 255);
    Set(self, 0x44, 0);
    Set(self, 0x48, 127);
    Set(self, 0x4c, 5);
    Broadcast(self);
}

// @decomp va=0x140e1eeb0 symbol=DispatchTempEffect_140E1EEB0 status=cleaned name=CTempEntsSystem::DispatchEffect subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchTempEffect_140E1EEB0(const char* model, const u8* data, u64 mask)
{
    Filter filter;
    filter.methods = g_methods_1414DC080;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    if (*reinterpret_cast<int*>(g_setting_1427AD0E8 + 0x6c))
        filter.reliable = true;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            if (*reinterpret_cast<u64*>(player + 0xae8) & mask)
                AddRecipient(&filter, player);
    }
    if (*reinterpret_cast<const u32*>(data + 0x30) & 0x200)
        filter.delay = true;
    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        CopyEffect_140E1F310(g_event_1427B7890 + 0x18, data);
        int index;
        if (model != nullptr)
        {
            using Lookup = int (*)(void*, const char*);
            index = (*reinterpret_cast<Lookup**>(g_models_14D4ECBF8))[9](g_models_14D4ECBF8, model);
            if (index == 0xffff)
                index = 0;
        }
        else
            index = 0;
        *reinterpret_cast<int*>(g_event_1427B7890 + 0x9c) = index;
        Dispatch_140D0C790(g_event_1427B7890, &filter);
    }
}

// @decomp va=0x140e1f410 symbol=CTEExplosion_Test_140E1F410 status=cleaned name=CTEExplosion::Test subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTEExplosion_Test_140E1F410(u8* self, const Vector* origin, const Vector* angles)
{
    Set(self, 0x28, 0.5f);
    Set(self, 0x2c, 15);
    Set(self, 0x30, 0);
    Set(self, 0x18, origin->x);
    Set(self, 0x1c, origin->y);
    Set(self, 0x20, origin->z);
    auto& point = *reinterpret_cast<Vector*>(self + 0x18);
    point.z += 24.0f;
    Vector forward;
    Forward_14042C150(angles, &forward);
    Vector direction = NormalizeXY(forward);
    Vector offset = {direction.x * 50.0f + point.x, direction.y * 50.0f + point.y, direction.z * 50.0f + point.z};
    Set(self, 0x18, offset.x);
    Set(self, 0x1c, offset.y);
    Set(self, 0x20, offset.z);
    Broadcast(self);
}
