#include "tier0/pointer_bits.h"
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <cstddef>
#include <intrin.h>

namespace ServerHitVelocity
{
struct BeamVector { float x, y, z; };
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
    u8 padding[4];
    bool useExclusion;
    bool delay;
};
extern "C" bool g_EraseRecipients_1423A2C38;

extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_ExclusionDepth_1423A2C3C;
extern "C" u8* g_ExcludedPlayer_1423A2C30;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_Globals_14D4EC368;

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

extern "C" void Destroy_140E012D0(Filter*);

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
    if (g_EraseRecipients_1423A2C38)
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
        if (filter->useExclusion && (g_ExclusionDepth_1423A2C3C > 0 ? nullptr : g_ExcludedPlayer_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

extern "C" void* g_RecipientMethods_141544DD0[];
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" u8* Entity_GetValidatedWeapon_140B52E60(u8*);
extern "C" bool IsValidTitanTarget_140CD75D0(u8*, u8*);
extern "C" void UTIL_Remove_140e37010(void*);
extern "C" void Ent_AddFlagsC8_140B59DB0(u8*, int);
extern "C" void SetCollisionFlags_140B72A90(u8*, unsigned);
extern "C" void Ent_ZeroHealthAndRemove_140E0FF80(u8*);
extern "C" void SetNextThink_140B5CEC0(u8*, float, const char*);
extern "C" void Dispatch_140D0C790(u8*, Filter*);
extern "C" unsigned g_VelocityEventHandle_14239E4A0;
extern "C" BeamVector g_VelocityEventVector_14239E4A4;
extern "C" u8 g_VelocityEvent_14239E488[];
extern "C" u8* g_MaxHitVelocity_14231BBB8;

struct Inventory
{
    u8 pad[0x44];
    unsigned active;
};

struct ServerEntitySlot
{
    u8* entity;
    unsigned serial;
    u8 rest[36];
};
extern "C" ServerEntitySlot g_ServerEntities_14241F1A8[];

static FORCEINLINE u8* Resolve(unsigned handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    const ServerEntitySlot& entry = g_ServerEntities_14241F1A8[static_cast<u16>(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

template<class T>
static FORCEINLINE T& Field(u8* data, int offset)
{
    return *reinterpret_cast<T*>(data + offset);
}

template<class Ret, class... Args>
static FORCEINLINE Ret Call(u8* self, int method, Args... args)
{
    using Fn = Ret (*)(u8*, Args...);
    return (*reinterpret_cast<Fn**>(self))[method](self, args...);
}

static FORCEINLINE void BuildRecipients(Filter& filter, void* methods)
{
    filter.methods = methods;
    filter.growSize = 0;
    static_assert(offsetof(Filter, growSize) - offsetof(Filter, players) == 16, "Recipient storage layout");
    auto* storage = reinterpret_cast<u8*>(&filter) + offsetof(Filter, players);
    _mm_storeu_si128(reinterpret_cast<__m128i*>(storage), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int index = 1; index <= g_Globals_14D4EC368->clientCount; ++index)
    {
        if (u8* player = GetPlayer(g_Globals_14D4EC368, index))
            AddRecipient(&filter, player);
    }
}

// @decomp va=0x140d63820 symbol=ApplyHitVelocity_140D63820 status=cleaned name=ApplyHitVelocity subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyHitVelocity_140D63820(u8* self, const BeamVector* velocity)
{
    u8* target = Call<u8*>(self, 72);
    if (target)
    {
        u8* weapon = Entity_GetValidatedWeapon_140B52E60(target);
        if (IsValidTitanTarget_140CD75D0(target, weapon))
        {
            const float y = velocity->y;
            const float x = velocity->x;
            const float z = velocity->z;
            const float square = (x * x + y * y) + z * z;
            const auto* setting = &Field<float>(g_MaxHitVelocity_14231BBB8, 104);
            if (square > *setting * *setting)
                Warning_1408DDB70("Hit velocity (%f %f %f) > %f", x, y, z, *setting);
            Call<void>(target, 320, weapon, u64(0), velocity, u64(0), u64(0));
        }
        else if (weapon)
        {
            Call<void>(target, 319, target + 5768, weapon);
            UTIL_Remove_140e37010(weapon + 64);
        }
        const unsigned related = Call<Inventory*>(target, 331)->active;
        if (u8* entity = Resolve(related))
            Ent_AddFlagsC8_140B59DB0(entity, 32);
    }
    Ent_AddFlagsC8_140B59DB0(self, 32);
    u8* collision = self + 808;
    SetCollisionFlags_140B72A90(collision, Field<unsigned>(collision, 40) | 4);
    if (!Call<bool>(self, 93))
    {
        Field<void (*)(u8*)>(self, 56) = Ent_ZeroHealthAndRemove_140E0FF80;
        const float now = Field<float>(reinterpret_cast<u8*>(g_Globals_14D4EC368), 16);
        SetNextThink_140B5CEC0(self, now + 1.0f, nullptr);
    }

    Filter filter;
    BuildRecipients(filter, g_RecipientMethods_141544DD0);
    filter.reliable = true;

    // Avoid changing the event owner when its serial still resolves to this entity.
    const unsigned handle = static_cast<volatile unsigned&>(g_VelocityEventHandle_14239E4A0);
    u8* owner = nullptr;
    if (handle != ~0u)
    {
        const auto& entry = *PointerOps::ThroughSimd(&g_ServerEntities_14241F1A8[handle & 0xffff]);
        u16 serial;
        memcpy(&serial, reinterpret_cast<const u8*>(&g_VelocityEventHandle_14239E4A0) + 2, sizeof(serial));
        if (entry.serial == serial) owner = entry.entity;
    }
    if (owner != self)
        g_VelocityEventHandle_14239E4A0 = Field<unsigned>(self, 8);

    const BeamVector sample = *velocity;
    const float x = sample.x;
    const float y = sample.y;
    const float z = sample.z;
    BeamVector& event = g_VelocityEventVector_14239E4A4;
    if (x != event.x || y != event.y || z != event.z)
    {
        event.x = x;
        event.y = y;
        event.z = z;
    }
    Dispatch_140D0C790(g_VelocityEvent_14239E488, &filter);
    Destroy_140E012D0(&filter);
}

} // namespace ServerHitVelocity
