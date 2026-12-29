// Consolidated Source Engine decompilation unit.
#include "vscript/script_numeric.h"
#include <intrin.h>
#include "tier0/platform.h"
#include <emmintrin.h>

// --- Merged from wc3_missile_velocity_large.cpp ---
namespace src_u0 {
// Source Engine game/shared: ScriptMissileVelocity implementation.
using namespace ScriptNumeric;

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct Vector { float x, y, z; };
struct VectorValue { u32 type; Vector vector; };

extern "C" void UpdateVelocity_140D00F10(byte*);
extern "C" __declspec(noalias) void ComputeVelocity_140FCA990(byte*, Vector*, float, float, float*);

static FORCEINLINE float ReadNumber(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

// @decomp va=0x140fe0940 symbol=ScriptMissileVelocity_140FE0940 status=cleaned name=ScriptMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptMissileVelocity_140FE0940(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    float second = ReadNumber(vm->args[2]);
    float first = ReadNumber(vm->args[1]);
    byte* missile = static_cast<byte*>(receiver);
    Vector velocity;
    if (Resolve(*reinterpret_cast<u32*>(missile + 0x24c8)))
    {
        if (byte(*reinterpret_cast<u32*>(missile + 0x230) >> 12) & 1)
            UpdateVelocity_140D00F10(missile);
        velocity = *reinterpret_cast<Vector*>(missile + 0x3dc);
    }
    else
        ComputeVelocity_140FCA990(missile, &velocity, first, second, reinterpret_cast<float*>(missile + 0x24f4));

    VectorValue result;
    result.vector.x = velocity.x;
    result.vector.y = velocity.y;
    result.vector.z = velocity.z;
    result.type = 0x40000;
    return Push(vm, reinterpret_cast<Value&>(result));
}
} // namespace src_u0

// --- Merged from wc3_missile_velocity_query_large.cpp ---
namespace src_u1 {
// Source Engine game/shared: GetMissileVelocity implementation.

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140D00F10(byte*);
extern "C" __declspec(noalias) void ComputeVelocity_140FCA990(byte*, Vector*, float, float, float*);

// @decomp va=0x140fcaec0 symbol=GetMissileVelocity_140FCAEC0 status=cleaned name=GetMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* GetMissileVelocity_140FCAEC0(byte* self, Vector* result, float first, float second)
{
    if (Resolve(*reinterpret_cast<u32*>(self + 0x24c8)))
    {
        if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
            UpdateVelocity_140D00F10(self);
        *result = *reinterpret_cast<Vector*>(self + 0x3dc);
    }
    else
        ComputeVelocity_140FCA990(self, result, first, second, reinterpret_cast<float*>(self + 0x24f4));
    return result;
}
} // namespace src_u1

// --- Merged from wc3_play_weapon_sounds_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: PlayWeaponSounds implementation.

namespace
{
struct Weapon
{
    byte pad0[0x1224];
    int ammo;
    byte pad1[0x1564 - 0x1228];
    int mode;
    byte pad2[0x1814 - 0x1568];
    int threshold;
    byte pad3[0x1fb0 - 0x1818];
    bool suppressExtra;
    byte pad4[0x1fc8 - 0x1fb1];
    const char* sounds[4][4];
    const char* lowAmmo[2];
    const char* stageSounds[4][3];
    byte pad5[0x2967 - 0x20b8];
    bool suppressStage, skipStage;
};
extern "C" void PlayWeaponSound_141010CF0(Weapon*, const char*, const char*, const char*, const char*);

static FORCEINLINE void Play(Weapon* w, int i)
{
    PlayWeaponSound_141010CF0(w, w->sounds[0][i], w->sounds[1][i], w->sounds[2][i], w->sounds[3][i]);
}

static FORCEINLINE void PlayStage(Weapon* w, int i)
{
    PlayWeaponSound_141010CF0(w, w->stageSounds[0][i], w->stageSounds[1][i],
        w->stageSounds[2][i], w->stageSounds[3][i]);
}
}

// @decomp va=0x141010e30 symbol=PlayWeaponSounds_141010E30 status=cleaned name=PlayWeaponSounds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayWeaponSounds_141010E30(Weapon* w, int stage)
{
    Play(w, 0);
    Play(w, 1);
    Play(w, 2);
    if (!w->mode)
        Play(w, 3);
    if (w->suppressExtra)
        return;
    if (*w->lowAmmo[0] && w->ammo < w->threshold)
        PlayWeaponSound_141010CF0(w, "", "", w->lowAmmo[0], w->lowAmmo[1]);
    else if (!w->suppressStage && !w->skipStage)
    {
        switch (stage)
        {
        case 1: PlayStage(w, 0); break;
        case 2: PlayStage(w, 1); break;
        case 3: PlayStage(w, 2); break;
        }
    }
}
} // namespace src_u2

// --- Merged from wc3_projectile_fire_large.cpp ---
namespace src_u3 {
// Source Engine game/shared: FireWeaponProjectile implementation.

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        int (*GetSeed)(RandomStream*);
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;

extern "C" bool Predicted_140FFD790(void*);
extern "C" void FireProjectile_140FC59C0(void*, void*, void*);

// @decomp va=0x1410115d0 symbol=FireWeaponProjectile_1410115D0 status=cleaned name=FireWeaponProjectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FireWeaponProjectile_1410115D0(void* self, void* first, void* second)
{
    if (!Predicted_140FFD790(self))
    {
        int seed = g_Random_14241D000.methods->GetSeed(&g_Random_14241D000);
        FireProjectile_140FC59C0(self, first, second);
        g_Random_14241D000.methods->Seed(&g_Random_14241D000, seed);
        g_Random_14241D000.methods->RandomInt(&g_Random_14241D000, 0, 1);
    }
}
} // namespace src_u3

// --- Merged from wc3_realtime_mods_large.cpp ---
namespace src_u4 {
// Source Engine game/shared: ScriptRealtimeModAdd and ScriptRealtimeModRemove helpers.

extern "C" __declspec(noalias) bool FindMod_140C77910(const char*, void*, int*);
extern "C" u32 GetModBits_141002860(byte*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void AddMod_1410019B0(byte*, int);
extern "C" void RemoveMod_141001BB0(byte*, int);

// @decomp va=0x141001db0 symbol=ScriptRealtimeModAdd_141001DB0 status=cleaned name=ScriptRealtimeModAdd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptRealtimeModAdd_141001DB0(byte* weapon, const char* name)
{
    int index;
    if (!FindMod_140C77910(name, *reinterpret_cast<void**>(weapon + 0x15a8), &index))
        return Error_1408DDB70("%s: Invalid mod %s specified for weapon type %s.", "CWeaponX::Script_RealtimeMod_Add", name, weapon + 0x15b0);
    if (GetModBits_141002860(weapon) & (1u << index))
        return Error_1408DDB70("%s: Weapon already has mod %s. Cannot add duplicate weapon mods.", "CWeaponX::Script_RealtimeMod_Add", name);
    AddMod_1410019B0(weapon, index);
}

// @decomp va=0x141001e50 symbol=ScriptRealtimeModRemove_141001E50 status=cleaned name=ScriptRealtimeModRemove subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptRealtimeModRemove_141001E50(byte* weapon, const char* name)
{
    int index;
    if (!FindMod_140C77910(name, *reinterpret_cast<void**>(weapon + 0x15a8), &index))
        return Error_1408DDB70("%s: Invalid mod %s specified for weapon %s.", "CWeaponX::Script_RealtimeMod_Remove", name, weapon + 0x15b0);
    if (!(GetModBits_141002860(weapon) & (1u << index)))
        return Error_1408DDB70("%s: Weapon does not have mod %s to remove.", "CWeaponX::Script_RealtimeMod_Remove", name);
    RemoveMod_141001BB0(weapon, index);
}
} // namespace src_u4

// --- Merged from wc3_refresh_mods_large.cpp ---
namespace src_u5 {
// Source Engine game/shared: RefreshWeaponMods implementation.

extern "C" int* g_Globals_14D4EC368;
extern "C" void ResetMods_1410105E0(byte*);
extern "C" bool ApplyMods_140C76CE0(u32, void*, byte*, bool, bool, int);
extern "C" void Rebuild_14101B2D0(byte*);

// @decomp va=0x14101b6b0 symbol=RefreshWeaponMods_14101B6B0 status=cleaned name=RefreshWeaponMods subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool RefreshWeaponMods_14101B6B0(byte* weapon)
{
    ResetMods_1410105E0(weapon);
    void* info = *reinterpret_cast<void**>(weapon + 0x15a8);
    int mode = g_Globals_14D4EC368[0x3c / 4];
    bool changed = ApplyMods_140C76CE0(*reinterpret_cast<u32*>(weapon + 0x157c),
        info, weapon + 0x17e0, mode == 3, mode == 2, 0);
    if (changed)
        Rebuild_14101B2D0(weapon);
    return changed;
}
} // namespace src_u5

// --- Merged from wc3_resolve_zipline_large.cpp ---
namespace src_u6 {
// Source Engine game/shared: ResolveZiplineEntity implementation.

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x140fd8910 symbol=ResolveZiplineEntity_140FD8910 status=cleaned name=ResolveZiplineEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entity* ResolveZiplineEntity_140FD8910(byte* entity)
{
    using Check = bool (*)(byte*);
    if ((*reinterpret_cast<Check**>(entity))[0x310 / 8](entity))
        return Resolve(*reinterpret_cast<u32*>(entity + 0xe64));
    if ((*reinterpret_cast<Check**>(entity))[0x318 / 8](entity))
        return Resolve(*reinterpret_cast<u32*>(entity + 0xb18));
    if ((*reinterpret_cast<Check**>(entity))[0x320 / 8](entity))
        return Resolve(*reinterpret_cast<u32*>(entity + 0xc98));
    return nullptr;
}
} // namespace src_u6

// --- Merged from wc3_sample_kick_large.cpp ---
namespace src_u7 {
// Source Engine game/shared: SampleKick implementation.

struct Kick
{
    float pitch, yaw;
    float pitchRange, yawRange;
};

struct KickPattern
{
    byte pad[0x24];
    Kick kicks[1];
};

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        void* unused;
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;

// @decomp va=0x14100d530 symbol=SampleKick_14100D530 status=cleaned name=SampleKick subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SampleKick_14100D530(const KickPattern* pattern, float scale, int index, int seed, float* yaw, float* pitch)
{
    const Kick kick = pattern->kicks[index];
    RandomStream* rng = &g_Random_14241D000;
    rng->methods->Seed(rng, seed);
    const float yawSign = rng->methods->RandomInt(rng, 0, 1) == 0 ? -1.f : 1.f;
    *yaw = (rng->methods->RandomFloat(rng, 0.f, kick.yawRange * 0.5f) * yawSign + kick.yaw) * scale;
    const float pitchSign = rng->methods->RandomInt(rng, 0, 1) == 0 ? -1.f : 1.f;
    *pitch = (rng->methods->RandomFloat(rng, 0.f, kick.pitchRange * 0.5f) * pitchSign + kick.pitch) * scale;
}
} // namespace src_u7

// --- Merged from wc3_sentry_visibility_large.cpp ---
namespace src_u8 {
// Source Engine game/shared: CNPC_SentryTurret::SentryVisible implementation.

namespace
{
struct Blocker
{
    struct Methods
    {
        void* reserved[0x240 / 8];
        void* (*GetCombatCharacter)(Blocker*);
    }* methods;
};
}

extern "C" __declspec(noalias) bool BaseVisible_140CD4190(void*, void*, int, Blocker**);
extern "C" int Relationship_140CDB7F0(void*, Blocker*);

// @decomp va=0x14103b2c0 symbol=SentryVisible_14103B2C0 status=cleaned name=CNPC_SentryTurret::SentryVisible subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SentryVisible_14103B2C0(void* self, void* target, int mask, Blocker** out)
{
    Blocker* blocker = nullptr;
    if (BaseVisible_140CD4190(self, target, mask, &blocker))
        return true;
    if (blocker && blocker->methods->GetCombatCharacter(blocker) && Relationship_140CDB7F0(self, blocker) == 1)
        return true;
    if (out)
        *out = blocker;
    return false;
}
} // namespace src_u8

// --- Merged from wc3_titan_flags_large.cpp ---
namespace src_u9 {
// Source Engine game/shared: CNPC_Titan::ClearTitanFlags implementation.

struct Globals
{
    byte pad[0x78];
    short* flags;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void Init_140CFAA40(byte*);
extern "C" void Refresh_140D649B0(byte*);

static FORCEINLINE void ClearFlag(byte* self, short mask)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    _InterlockedAnd16(g_Globals_14D4EC368->flags + 32 + index, ~mask);
    Refresh_140D649B0(self);
}

// @decomp va=0x14102d6e0 symbol=ClearTitanFlags_14102D6E0 status=cleaned name=CNPC_Titan::ClearTitanFlags subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearTitanFlags_14102D6E0(byte* self)
{
    Init_140CFAA40(self);
    ClearFlag(self, 16);
    ClearFlag(self, 32);
    ClearFlag(self, 32);
}
} // namespace src_u9

// --- Merged from wc3_turret_destroy_large.cpp ---
namespace src_u10 {
// Source Engine game/shared: CTurret::DestroyTurret implementation.

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct TurretList
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* g_TurretTable_1415A4978[];
extern "C" void* g_BaseTable_14150EED8[];
extern "C" TurretList g_Turrets_1427CFF18;
extern "C" void Cleanup_140CD4580(byte*);
extern "C" void DestroyBase_140CC5120(byte*);
extern "C" void FreeSized_1401B3280(byte*, size_t);

static FORCEINLINE void Unlink(TurretList& list, u16 index)
{
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (!linked)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
}

// @decomp va=0x140fbcb00 symbol=DestroyTurret_140FBCB00 status=cleaned name=CTurret::DestroyTurret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* DestroyTurret_140FBCB00(byte* self, int flags)
{
    *reinterpret_cast<void***>(self) = g_TurretTable_1415A4978;
    TurretList& list = g_Turrets_1427CFF18;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        Unlink(list, index);
        list.nodes[index].next = list.freeHead;
        list.freeHead = index;
    }
    *reinterpret_cast<void***>(self) = g_BaseTable_14150EED8;
    Cleanup_140CD4580(self);
    *reinterpret_cast<u64*>(self + 0x5900) = 0;
    DestroyBase_140CC5120(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self);
        }
        else
            FreeSized_1401B3280(self, 0x59c0);
    }
    return self;
}
} // namespace src_u10

// --- Merged from wc3_turret_settings_large.cpp ---
namespace src_u11 {
// Source Engine game/shared: LoadTurretSetting implementation.

struct TurretSettings
{
    char names[3][80];
    float values[10];
};

extern "C" int g_SettingCount_14D4ED1EC;
extern "C" TurretSettings g_Settings_1696683F0[];
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Load_140FBD980(TurretSettings*, const void*);

// @decomp va=0x140fbdf90 symbol=LoadTurretSetting_140FBDF90 status=cleaned name=LoadTurretSetting subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void LoadTurretSetting_140FBDF90(const void* data, const char* fileName)
{
    if (g_SettingCount_14D4ED1EC >= 20)
        Error_140464C60("Can't load turret setting file '%s' - already using %d of %d slots.", fileName, g_SettingCount_14D4ED1EC, 20);
    int index = g_SettingCount_14D4ED1EC;
    ++g_SettingCount_14D4ED1EC;
    TurretSettings& settings = g_Settings_1696683F0[index];
    settings.values[0] = 0.f;
    settings.values[1] = 1.f;
    settings.values[2] = 1.f;
    settings.values[3] = 1.f;
    settings.values[4] = 1.f;
    settings.values[5] = 0.f;
    settings.values[6] = 0.5f;
    settings.values[7] = 2.f;
    settings.values[8] = 0.1f;
    settings.values[9] = 0.f;
    settings.names[0][0] = 0;
    settings.names[1][0] = 0;
    settings.names[2][0] = 0;
    Load_140FBD980(&settings, data);
}
} // namespace src_u11

// --- Merged from wc3_weapon_attachment_lookup_large.cpp ---
namespace src_u12 {
// Source Engine game/shared: LookupViewAttachment and LookupWorldAttachment helpers.

namespace WeaponAttachmentLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    int (*Index)(Models*, const char*);
    void* pad2;
    const char* (*Name)(Models*, int);
    void* gap[31];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, Context*);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D4EC360;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            cache->methods->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" void* Model_LookupStudioHdr_Sv_140ffd970(int);
extern "C" int FindAttachment_1401D7070(Context*, const char*);

static FORCEINLINE int Lookup(const char* model, const char* attachment)
{
    if (!model || !*model)
        return -1;
    int index = g_models_14D4EC360->methods->Index(g_models_14D4EC360, model);
    void* header = Model_LookupStudioHdr_Sv_140ffd970(index);
    if (!header)
        return -1;
    Context context;
    Init_14033D8B0(&context, 1, header, g_cache_14D40B328);
    return FindAttachment_1401D7070(&context, attachment) + 1;
}
}
using namespace WeaponAttachmentLookup;

// @decomp va=0x140ffd9d0 symbol=LookupViewAttachment_140FFD9D0 status=cleaned name=LookupViewAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int LookupViewAttachment_140FFD9D0(byte* weapon, const char* attachment)
{
    int slot = *reinterpret_cast<int*>(weapon + 0x1324);
    const char* data = *reinterpret_cast<const char**>(weapon + 0x15a8);
    const char* model;
    if (slot < 0 || !*(model = data + 0x570a4 + 256LL * slot))
        model = data + 0x6f8 + *reinterpret_cast<u16*>(weapon + 0x2774);
    return Lookup(model, attachment);
}

// @decomp va=0x140ffdbb0 symbol=LookupWorldAttachment_140FFDBB0 status=cleaned name=LookupWorldAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int LookupWorldAttachment_140FFDBB0(byte* weapon, const char* attachment)
{
    const char* data = *reinterpret_cast<const char**>(weapon + 0x15a8);
    int index = *reinterpret_cast<int*>(weapon + 0x1204);
    const char* model = index > 0 ? g_models_14D4EC360->methods->Name(g_models_14D4EC360, index)
                                 : data + 0x6f8 + *reinterpret_cast<u16*>(weapon + 0x2776);
    return Lookup(model, attachment);
}
} // namespace src_u12

// --- Merged from wc3_weapon_collision_large.cpp ---
namespace src_u13 {
// Source Engine game/shared: SetWeaponCollision implementation.

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" void SetFlags_140B72A90(byte*, int);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

// @decomp va=0x14101f1d0 symbol=SetWeaponCollision_14101F1D0 status=cleaned name=SetWeaponCollision subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponCollision_14101F1D0(byte* weapon)
{
    byte* collision = weapon + 0x328;
    SetFlags_140B72A90(collision, *reinterpret_cast<int*>(collision + 0x28) | 8);
    int& group = *reinterpret_cast<int*>(weapon + 0x3a4);
    if (group != 13)
    {
        MarkChanged(weapon);
        group = 13;
    }
    *reinterpret_cast<int*>(weapon + 0x29e0) = -1;
    *reinterpret_cast<void* volatile*>(weapon + 0x38) = nullptr;
}
} // namespace src_u13

// --- Merged from wc3_weapon_effects_large.cpp ---
namespace src_u14 {
// Source Engine game/shared: ResetWeaponEffects implementation.

extern "C" void ResetProperty_140C79FD0(byte*, u16);
extern "C" bool Predicted_140FFD790(byte*);
extern "C" void UpdateEffects_141010310(byte*, const char*, const char*, bool);

// @decomp va=0x1410105e0 symbol=ResetWeaponEffects_1410105E0 status=cleaned name=ResetWeaponEffects subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetWeaponEffects_1410105E0(byte* weapon)
{
    if (!weapon[0x1fb0])
        return;

    const char* first = "";
    const char* second = "";
    *reinterpret_cast<float*>(weapon + 0x296c) = 0.f;
    *reinterpret_cast<float*>(weapon + 0x2970) = 0.f;
    if (weapon[0x2967])
    {
        ResetProperty_140C79FD0(weapon, 0x22c);
        first = *reinterpret_cast<const char**>(weapon + 0x2098);
        weapon[0x2967] = 0;
    }
    if (weapon[0x2968])
    {
        ResetProperty_140C79FD0(weapon, !weapon[0x2969] ? 0x22f : 0x229);
        second = weapon[0x2969] ? *reinterpret_cast<const char**>(weapon + 0x2080)
                                : *reinterpret_cast<const char**>(weapon + 0x20b0);
        weapon[0x2968] = 0;
    }
    if (*first || *second)
        UpdateEffects_141010310(weapon, first, second, !Predicted_140FFD790(weapon));
}
} // namespace src_u14

// --- Merged from wc3_weapon_lerp2_large.cpp ---
namespace src_u15 {
// Source Engine game/shared: InterpolateWeaponSetting implementation.

struct Entity;
struct OwnerMethods
{
    void* other[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
};

struct Entity
{
    OwnerMethods* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
}

extern "C" float GetAimFraction_140BEE700(Entity*);

static FORCEINLINE float Value(const byte* weapon, int offset)
{
    return *reinterpret_cast<const float*>(weapon + offset);
}

static FORCEINLINE float Interpolate(const byte* weapon, int offset, float fraction)
{
    float start = Value(weapon, offset);
    return start + (Value(weapon, offset + 4) - start) * fraction;
}

extern "C" bool UsesWeaponTransition_14101C430(byte*);
extern "C" float WeaponTransitionFraction_14101C4A0(byte*);

// @decomp va=0x14101be50 symbol=InterpolateWeaponSetting_14101BE50 status=cleaned name=InterpolateWeaponSetting subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float InterpolateWeaponSetting_14101BE50(byte* self)
{
    Entity* owner = Resolve(*reinterpret_cast<u32*>(self + 0x11f0));
    if (owner && owner->methods->IsPlayer(owner))
    {
        if (self[0x1808])
            return Interpolate(self, 0x17f8, GetAimFraction_140BEE700(owner));
        if (UsesWeaponTransition_14101C430(self))
            return Interpolate(self, 0x17f8, WeaponTransitionFraction_14101C4A0(self));
    }
    return Value(self, 0x17f8);
}
} // namespace src_u15

// --- Merged from wc3_weapon_owner_proxies_large.cpp ---
namespace src_u16 {
// Source Engine game/shared: SendWeaponOwnerData implementation.

struct Entity;
struct OwnerMethods
{
    void* other[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
};

struct Entity
{
    OwnerMethods* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

extern "C" bool g_SendAll_14D4EBF4D;

// @decomp va=0x140fed670 symbol=SendWeaponOwnerData_140FED670 status=cleaned name=SendWeaponOwnerData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const byte* SendWeaponOwnerData_140FED670(void*, const byte* weapon, const byte* data, int* recipient)
{
    if (g_SendAll_14D4EBF4D)
        return data;
    Entity* owner = Resolve(*reinterpret_cast<const u32*>(weapon + 0x11f0));
    if (!owner || !owner->methods->IsPlayer(owner))
        return nullptr;
    *recipient = *reinterpret_cast<const short*>(reinterpret_cast<const byte*>(owner) + 0x58);
    return data;
}
} // namespace src_u16

// --- Merged from wc3_weapon_script_fields_large.cpp ---
namespace src_u17 {
// Source Engine game/shared: SetWeaponScriptFields implementation.
using namespace ScriptNumeric;

namespace
{
struct ScriptContext
{
    void* methods;
    VM* vm;
};
extern "C" ScriptContext* g_Script_14D4EA680;
extern "C" int g_Table_1427D4D48;
extern "C" int g_First_1427D4CD8;
extern "C" int g_Second_1427D4D68;
extern "C" int g_Flag_1427D4CB8;
extern "C" int g_Value_1427D4D18;
extern "C" int g_Count_1427D4CF8;
extern "C" void PushTable_141063280(VM*, int);
extern "C" void PushEntity_141061D30(VM*, void*);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void SetField_1410633B0(VM*, int);

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    result.integer = n;
    PushValue(vm, result);
}
}

// @decomp va=0x14100b0c0 symbol=SetWeaponScriptFields_14100B0C0 status=cleaned name=SetWeaponScriptFields subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponScriptFields_14100B0C0(void* first, void* second, bool flag, int value, int count)
{
    VM* vm = g_Script_14D4EA680->vm;
    PushTable_141063280(vm, g_Table_1427D4D48);
    PushEntity_141061D30(vm, first);
    SetField_1410633B0(vm, g_First_1427D4CD8);
    PushEntity_141061D30(vm, second);
    SetField_1410633B0(vm, g_Second_1427D4D68);
    PushBool_141061CD0(vm, flag);
    SetField_1410633B0(vm, g_Flag_1427D4CB8);
    PushInt(vm, value);
    SetField_1410633B0(vm, g_Value_1427D4D18);
    PushInt(vm, count);
    SetField_1410633B0(vm, g_Count_1427D4CF8);
}
} // namespace src_u17

// --- Merged from wc3_weapon_script_flag_large.cpp ---
namespace src_u18 {
// Source Engine game/shared: ScriptWeaponOwnerFlag implementation.
using namespace ScriptNumeric;

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x1410271e0 symbol=ScriptWeaponOwnerFlag_1410271E0 status=cleaned name=ScriptWeaponOwnerFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeaponOwnerFlag_1410271E0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Entity* player = Resolve(*reinterpret_cast<u32*>(static_cast<byte*>(receiver) + 0x11f0));
    SQ_PushBool_141061CD0(vm, player ? (reinterpret_cast<byte*>(player)[0x234] >> 3) & 1 : 0);
    if (!vm->shared->hasError)
        return 1;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
} // namespace src_u18

// --- Merged from wc3_weapon_target_flag_large.cpp ---
namespace src_u19 {
// Source Engine game/shared: WeaponTargetFlag implementation.

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE Entity* Target(Entity* entity)
{
    using Get = Entity* (*)(Entity*);
    if (reinterpret_cast<Get*>(entity->methods)[0x488 / 8](entity))
        return reinterpret_cast<Get*>(entity->methods)[0x488 / 8](entity);
    return entity;
}

// @decomp va=0x1410187c0 symbol=WeaponTargetFlag_1410187C0 status=cleaned name=WeaponTargetFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponTargetFlag_1410187C0(byte* self, Entity* target)
{
    target = Target(target);
    for (int i = 0; i < Field<int>(self, 0x1348); ++i)
    {
        u32 handle = reinterpret_cast<u32*>(self + 0x134c)[i];
        if (handle == ~0u)
            continue;
        Entity* entity = Resolve(handle);
        _ReadWriteBarrier();
        if (entity && Target(entity) == target)
            return reinterpret_cast<int*>(self + 0x13cc)[i] != 0;
    }
    return false;
}
} // namespace src_u19

// --- Merged from wc3_weapon_visible_large.cpp ---
namespace src_u20 {
// Source Engine game/shared: SetWeaponVisible implementation.

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
}


template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}


extern "C" int GetSlot_140B545F0(byte*, Entity*);
extern "C" void RefreshVisibility_140D649B0(Entity*);
extern "C" void AddEffects_140B59DB0(Entity*, int);
extern "C" byte* g_WeaponGlobals_14D4EC368;

static FORCEINLINE short* StateFlags(short index)
{
    return *reinterpret_cast<short**>(g_WeaponGlobals_14D4EC368 + 0x78) + 32 + index;
}

static FORCEINLINE void Show(Entity* entity)
{
    u32& effects = Field<u32>(entity, 0xc8);
    if (effects & 0x20)
    {
        u32 value = effects & ~0x20u;
        if (effects != value)
        {
            short index = Field<short>(entity, 0x58);
            if (index != -1)
                _InterlockedOr16(StateFlags(index), 0x200);
            effects = value;
        }
    }
    _InterlockedAnd16(StateFlags(Field<short>(entity, 0x58)), ~0x40);
    RefreshVisibility_140D649B0(entity);
}

static FORCEINLINE Entity* ViewModel(Entity* weapon)
{
    Entity* owner = Resolve(Field<u32>(weapon, 0x11f0));

    if (owner && Call<bool>(owner, 0x2e8))
    {
        int index = GetSlot_140B545F0(reinterpret_cast<byte*>(owner) + 0x1688, weapon);
        if (unsigned(index) < 3)
            return Resolve(reinterpret_cast<u32*>(reinterpret_cast<byte*>(owner) + 0x6390)[index]);
    }
    return nullptr;
}

// @decomp va=0x141013a90 symbol=SetWeaponVisible_141013A90 status=cleaned name=SetWeaponVisible subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponVisible_141013A90(Entity* weapon, bool visible)
{
    Entity* view = ViewModel(weapon);
    if (visible)
    {
        Show(weapon);
        if (view)
            Show(view);
    }
    else
    {
        AddEffects_140B59DB0(weapon, 0x20);
        if (view)
            AddEffects_140B59DB0(view, 0x20);
    }
}
} // namespace src_u20

// --- Merged from wc3_zipline_destroy_large.cpp ---
namespace src_u21 {
// Source Engine game/shared: CZipline::DestroyZipline implementation.

namespace ZiplineDelete
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Zipline
{
    void* methods;
    byte data[0x1160 - 8];
};

struct ZiplineList
{
    Zipline** entries;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;

    int Find(Zipline* soul)
    {
        for (int i = 0; i < count; ++i)
            if (entries[i] == soul)
                return i;
        return -1;
    }

    void Remove(Zipline* soul)
    {
        int i = Find(soul);
        if (i != -1 && count > 0)
        {
            if (i != count - 1)
                entries[i] = entries[count - 1];
            --count;
        }
    }
};

static Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern byte methods_1415A19D0[];
extern ZiplineList ziplines_165E4B878;
extern void DestroyBase_140CE49C0(Zipline*);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    return allocator_14D40B538;
}
}
using namespace ZiplineDelete;

namespace ZiplineDelete
{
struct Data
{
    void* memory;
    ptrdiff_t capacity;
    ptrdiff_t grow;
};

extern void Unregister_140DE34A0(int, Zipline*);
extern void ClearData_140FDFB60(Data*);
extern void SizedDelete_1401B3280(void*, size_t);
}

// @decomp va=0x140fd1e00 symbol=DestroyZipline_140FD1E00 status=cleaned name=CZipline::DestroyZipline subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Zipline* DestroyZipline_140FD1E00(Zipline* self, unsigned flags)
{
    self->methods = methods_1415A19D0;
    ziplines_165E4B878.Remove(self);
    Unregister_140DE34A0(ziplines_165E4B878.count, self);

    Data* data = reinterpret_cast<Data*>(reinterpret_cast<byte*>(self) + 0x1058);
    ClearData_140FDFB60(data);
    if (data->grow >= 0)
    {
        if (data->memory)
        {
            GetAllocator()->Free(data->memory);
            data->memory = nullptr;
        }
        data->capacity = 0;
    }
    DestroyBase_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetAllocator()->Free(self);
        else
            SizedDelete_1401B3280(self, sizeof(Zipline));
    }
    return self;
}
} // namespace src_u21

// --- Merged from wc3_zipline_endpoints_large.cpp ---
namespace src_u22 {
// Source Engine game/shared: GetZiplineEndpoints implementation.

namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entity
{
    struct Methods
    {
        void* reserved[98];
        bool (*HasPath)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte reserved[0x450 - 0x234];
    Vector origin;
};
struct Zipline : Entity
{
    byte pad2[0xe80 - sizeof(Entity)];
    Vector points[16];
    int count;
    byte extra[12];
    int restCount;
    Vector rest[16];
};
extern "C" bool UseCurrentPath_140FD2EE0(Zipline*);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);

static FORCEINLINE const Vector& AbsOrigin(Entity* entity)
{
    if (byte(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    return entity->origin;
}
}

// @decomp va=0x140fd3ec0 symbol=GetZiplineEndpoints_140FD3EC0 status=cleaned name=GetZiplineEndpoints subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GetZiplineEndpoints_140FD3EC0(Zipline* line, Entity* other, Vector& start, Vector& end)
{
    if (line->methods->HasPath(line))
    {
        if (UseCurrentPath_140FD2EE0(line))
        {
            const Vector& last = line->points[line->count - 1];
            start = line->points[0];
            end = last;
        }
        else
        {
            start = line->rest[0];
            end = line->rest[line->restCount - 1];
        }
    }
    else
    {
        start = AbsOrigin(line);
        end = AbsOrigin(other);
    }
}
} // namespace src_u22

// --- Merged from wc3_zipline_overlay_large.cpp ---
namespace src_u23 {
// Source Engine game/shared: DrawZiplinePath implementation.

namespace
{
struct Vector { float x, y, z; };
struct Color { byte red, green, blue, alpha; };

struct Path
{
    byte pad[0xf50];
    int count;
    Vector points[1];
};

struct Overlay
{
    struct Methods
    {
        void* pad[5];
        void (*Line)(Overlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};

extern "C" Color g_Color_141F06DEC;
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" void DrawCross_140B78B90(const Vector&, float, int, int, int, bool, float);
}

// @decomp va=0x140fd2ba0 symbol=DrawZiplinePath_140FD2BA0 status=cleaned name=DrawZiplinePath subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawZiplinePath_140FD2BA0(const Path* path, float duration)
{
    const int count = path->count;
    Color& color = g_Color_141F06DEC;
    for (int i = 1; i < count; ++i)
    {
        Vector start = path->points[i - 1];
        Vector end = path->points[i];
        if (g_Overlay_14D4ECC50)
            g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, color.red, color.green, color.blue, false, duration);
    }
    for (int i = 0; i < count; ++i)
    {
        Vector point = path->points[i];
        DrawCross_140B78B90(point, 10.f, color.red, color.green, color.blue, false, duration);
    }
}
} // namespace src_u23
