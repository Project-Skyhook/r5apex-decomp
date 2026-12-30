// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_instance.h"
#include "vscript/script_numeric.h"
#include "game/shared/script_vector_getters.h"

// --- Merged from ce5_model_attachments_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitModelAttachments.
// ---------------------------------------------------------------------------

namespace ClientAttachments
{
struct Renderable;
struct Methods
{
    void* data[11];
    void* (*model)(Renderable*);
    void* pad[14];
    int (*lookup)(Renderable*, const char*);
};
struct Renderable { Methods* methods; };
struct Entity
{
    byte data[16];
    Renderable renderable;
    byte pad[0x10e0 - 0x18];
    void* studioHdr;
    byte more[0x1a34 - 0x10e8];
    int modelIndex;
};

struct ModelAttachments
{
    byte data[0x4c0];
    char names[5][80];
    int indices[5];
    byte pad[0xf9c - 0x664];
    char extraNames[14][80];
    byte more[0x177c - 0x13fc];
    bool initialized;
    int reference, head, chest;
    int count;
    int extra[14];
    int muzzleCount;
    int muzzle[4];
    byte tail[0x1ac8 - 0x17dc];
};
static_assert(sizeof(ModelAttachments) == 0x1ac8, "Model attachment layout");

extern "C" ModelAttachments* g_Attachments_16570C5C0;
extern "C" void LockStudioHdr_1407CA870(Entity*);

// @decomp va=0x1407beb30 symbol=InitModelAttachments_1407BEB30 status=cleaned name=InitModelAttachments subsys=client_entities
extern "C" DECOMP_NOINLINE void InitModelAttachments_1407BEB30(Entity* self)
{
    if (!self->studioHdr && self->renderable.methods->model(&self->renderable))
        LockStudioHdr_1407CA870(self);
    if (!self->studioHdr)
        return;
    ModelAttachments& model = g_Attachments_16570C5C0[self->modelIndex];
    if (model.initialized)
        return;
    model.initialized = true;
    Renderable* view = &self->renderable;
    model.reference = view->methods->lookup(view, "REF");
    model.head = view->methods->lookup(view, "HEADFOCUS");
    model.chest = view->methods->lookup(view, "CHESTFOCUS");
    model.count = 0;
    for (s64 i = 0; i < 14; ++i)
    {
        const char* name = model.extraNames[i];
        if (*name)
        {
            int id = view->methods->lookup(view, name);
            model.extra[model.count] = id;
            if (model.extra[model.count] > 0)
                ++model.count;
        }
    }
    model.muzzleCount = 1;
    model.muzzle[0] = view->methods->lookup(view, "PROPGUN");
    model.muzzle[1] = model.muzzle[2] = model.muzzle[3] = 0;
    if (!model.muzzle[0])
    {
        model.muzzle[0] = view->methods->lookup(view, "muzzle_flash");
        if (model.muzzle[0])
        {
            model.muzzle[1] = view->methods->lookup(view, "muzzle_flash2");
            model.muzzle[2] = view->methods->lookup(view, "muzzle_flash3");
            model.muzzle[3] = view->methods->lookup(view, "muzzle_flash4");
            for (int i = 3; i > 0; --i)
                if (model.muzzle[i] > 0)
                {
                    model.muzzleCount = i + 1;
                    break;
                }
        }
    }
    for (int i = 0; i < 5; ++i)
    {
        if (!model.names[i][0])
            break;
        model.indices[i] = view->methods->lookup(view, model.names[i]);
    }
}
}
} // namespace src_u0

// --- Merged from ce5_nearby_entities_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FindNearbyEntities.
// ---------------------------------------------------------------------------

namespace NearbyEntities
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector operator+(const Vector& v) const { return {x + v.x, y + v.y, z + v.z}; }
};
struct alignas(16) Point
{
    union { __m128 packed; struct { double xy; int z; float w; }; };
    FORCEINLINE Point(Vector v)
    {
        xy = *reinterpret_cast<double*>(&v.x);
        z = *reinterpret_cast<int*>(&v.z);
        w = 1.f;
    }
    FORCEINLINE __m128 Load() const { return packed; }
};
struct Collision
{
    struct Methods
    {
        void* pad;
        const Vector& (*GetMins)(Collision*);
        const Vector& (*GetMaxs)(Collision*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* reserved[2];
        Collision* (*GetCollision)(Entity*);
        void* pad[5];
        const Vector& (*GetOrigin)(Entity*);
    }* methods;
};
struct Enumerator
{
    byte* methods;
    Entity** results;
    int count;
    int capacity;
};
extern "C" byte g_Partition_14C01BAA0[];
extern "C" byte g_Enumerator_14144A430[];
extern "C" bool g_Enumerating_14D4D9655;
extern "C" void EnumBox_1402F0FD0(byte*, u16, __m128*, bool, Enumerator*);

// @decomp va=0x14083b6a0 symbol=FindNearbyEntities_14083B6A0 status=cleaned name=FindNearbyEntities subsys=client_entities
extern "C" DECOMP_NOINLINE int FindNearbyEntities_14083B6A0(Entity* entity, Entity** results, int capacity, float margin, u16 mask)
{
    const Vector& origin = entity->methods->GetOrigin(entity);
    Collision* collision = entity->methods->GetCollision(entity);
    auto getMax = [&]() { Collision* c = entity->methods->GetCollision(entity); return origin + c->methods->GetMaxs(c); };
    Point box[] = { Point(origin + collision->methods->GetMins(collision)),
                    Point(getMax()) };
    __m128 extent = _mm_set_ps(0.f, margin, margin, margin);
    __m128 lo = _mm_sub_ps(box[0].Load(), extent);
    __m128 hi = _mm_add_ps(box[1].Load(), extent);
    Enumerator enumerator;
    enumerator.count = 0;
    enumerator.results = results;
    enumerator.capacity = capacity;
    enumerator.methods = g_Enumerator_14144A430;
    g_Enumerating_14D4D9655 = true;
    __m128 bounds[] =
    {
        _mm_set1_ps(lo.m128_f32[0]), _mm_set1_ps(lo.m128_f32[1]), _mm_set1_ps(lo.m128_f32[2]),
        _mm_set1_ps(hi.m128_f32[0]), _mm_set1_ps(hi.m128_f32[1]), _mm_set1_ps(hi.m128_f32[2])
    };
    EnumBox_1402F0FD0(g_Partition_14C01BAA0, mask, bounds, false, &enumerator);
    g_Enumerating_14D4D9655 = false;
    return enumerator.count;
}
}
} // namespace src_u1

// --- Merged from ce5_network_vars_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetNetworkVarFloat.
// ---------------------------------------------------------------------------

namespace ClientEntityNetworkVars
{
struct Entry { void* entity; u32 serial; byte reserved[20]; };
struct Owner { byte pad[0xa08]; u32 handle; };

extern "C" Entry g_Entities_141F33F58[];
extern "C" const char* GetString_1407BEE60();
extern "C" int FindVar_1408894E0(const char*, const char*, int, int, void*);
extern "C" void ReadFloat_1408899D0(void*, const char*, int, float*);

static FORCEINLINE void* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x1407bf0c0 symbol=GetNetworkVarFloat_1407BF0C0 status=cleaned name=GetNetworkVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float GetNetworkVarFloat_1407BF0C0(Owner* owner, const char* name)
{
    int index = FindVar_1408894E0(name, GetString_1407BEE60(), 3, -1, nullptr);
    if (index < 0)
        return 0.0f;
    float result = 0.0f;
    void* entity = Resolve(owner->handle);
    ReadFloat_1408899D0(entity, name, index, &result);
    return result;
}
}
} // namespace src_u2

// --- Merged from ce5_particle_activity_large.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystemQuery::vfunc_34 (ParticleActivityNumber).
// ---------------------------------------------------------------------------

namespace ClientParticleActivity
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct ModelInfo;
struct StudioHdr;
struct Cache;
struct ModelMethods
{
    void* reserved[0xf8/8];
    void* (*getStudioModel)(ModelInfo*, void*);
};
struct ModelInfo { ModelMethods* methods; };
struct CacheMethods
{
    void* reserved[0x160/8];
    void (*release)(Cache*, StudioHdr*);
};
struct Cache { CacheMethods* methods; };
struct StudioHdr
{
    byte pad[0x18];
    Storage storage;
    int count;
    int capacity;
    int initial;
    int padding;
    int* data;
    byte reserved[0x800];
    void* mapping;
    u64 spare;
    u64 key;
    byte fields[16];
    Cache* cache;
    void* model;
    u64 info;
    u16 index;
    u16 reserved2;
    int id;
};
static_assert(sizeof(StudioHdr) == 0x890, "StudioHdr size");

extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" Cache* g_Cache_14D40B328;
extern "C" void InitStudioHdr_14033D8B0(StudioHdr*, int, void*, Cache*);
extern "C" int LookupActivity_1407BF4F0(StudioHdr*, const char*);
extern "C" void Random_1405A9A30();
extern "C" int SelectWeightedSequence_140B405D0(void*, void(*)(), StudioHdr*, int, bool, void*, int, int);
extern "C" void ReleaseMapping_14033F180(int, u64);

// @decomp va=0x140841800 symbol=ParticleActivityNumber_140841800 status=cleaned name=C_ParticleSystemQuery::vfunc_34 subsys=client_entities
extern "C" DECOMP_NOINLINE int ParticleActivityNumber_140841800(void*, void* model, const char* name)
{
    if (model)
    {
        void* header = g_ModelInfo_14D413E20->methods->getStudioModel(g_ModelInfo_14D413E20, model);
        if (!header)
            return -1;
        alignas(16) StudioHdr studio;
        studio.storage.memory = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&studio.storage.capacity), _mm_setzero_si128());
        studio.count = 0;
        studio.initial = 0;
        studio.data = &studio.initial;
        studio.cache = nullptr;
        studio.model = nullptr;
        studio.info = 0;
        studio.index = 0xffff;
        studio.mapping = nullptr;
        InitStudioHdr_14033D8B0(&studio, 0, header, g_Cache_14D40B328);
        int activity = LookupActivity_1407BF4F0(&studio, name);
        int result = SelectWeightedSequence_140B405D0(nullptr, Random_1405A9A30, &studio, activity, false, nullptr, 0, -1);
        ReleaseMapping_14033F180(studio.id, studio.key);
        studio.key = 0;
        if (studio.cache)
            studio.cache->methods->release(studio.cache, &studio);
        studio.count = 0;
        studio.storage.Purge();
        studio.storage.Purge();
        return result;
    }
    return -1;
}
}
} // namespace src_u3

// --- Merged from ce5_particle_bindings_large.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptCreateEffect, ScriptBindEffect.
// ---------------------------------------------------------------------------

namespace ClientParticleBindings
{
using namespace ScriptBinding;
extern "C" const SQTypeTag g_EntityType_141F30CF0;
extern "C" int CreateEffect_1407FA040(void*, int, int, int);
extern "C" int CreateEffectAt_1407FA0E0(void*, int, int, int, const float*, const float*);
extern "C" void BindEffect_1407FB800(int, int, void*, int, int, const float*);

static FORCEINLINE int Number(const Value& value)
{
    return value.type == 0x5000002 ? value.integer : int(value.number);
}

// @decomp va=0x1408496e0 symbol=ScriptCreateEffect_1408496E0 status=cleaned name=ScriptCreateEffect subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptCreateEffect_1408496E0(VM* vm)
{
    const Value* args = vm->args;
    int attachment = Number(args[4]);
    int mode = Number(args[3]);
    int index = Number(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000002;
    result.integer = CreateEffectAt_1407FA0E0(entity, index, mode, attachment, reinterpret_cast<const float*>(args + 5) + 1, reinterpret_cast<const float*>(args + 6) + 1);
    return Push(vm, result);
}

// @decomp va=0x140849810 symbol=ScriptCreateEffect_140849810 status=cleaned name=ScriptCreateEffect subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptCreateEffect_140849810(VM* vm)
{
    const Value* args = vm->args;
    int attachment = Number(args[4]);
    int mode = Number(args[3]);
    int index = Number(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000002;
    result.integer = CreateEffect_1407FA040(entity, index, mode, attachment);
    return Push(vm, result);
}

// @decomp va=0x140848bf0 symbol=ScriptBindEffect_140848BF0 status=cleaned name=ScriptBindEffect subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptBindEffect_140848BF0(VM* vm)
{
    const Value* args = vm->args;
    int attachment = Number(args[5]);
    int mode = Number(args[4]);
    Value arg = args[3];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    int point = Number(vm->args[2]);
    int effect = Number(vm->args[1]);
    BindEffect_1407FB800(effect, point, entity, mode, attachment, reinterpret_cast<const float*>(args + 6) + 1);
    return Finish(vm, 0);
}
}
} // namespace src_u4

// --- Merged from ce5_particle_overlay_large.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystemQuery::vfunc_10, C_ParticleSystemQuery::vfunc_40, and 2 more.
// ---------------------------------------------------------------------------

namespace ClientParticleOverlay
{
struct Vector { float x, y, z; };
struct Engine;
struct EngineMethods
{
    void* first;
    void (*query)(Engine*);
};
struct Engine { EngineMethods* methods; };
struct Overlay;
struct OverlayMethods
{
    void* reserved[2];
    void (*triangle)(Overlay*, const Vector&, const Vector&, const Vector&, int, int, int, int, bool, float);
    void* gap[2];
    void (*line)(Overlay*, const Vector&, const Vector&, int, int, int, bool, float);
    void* padding[18];
    void (*text)(Overlay*, const Vector&, int, float, int, int, int, int, const char*, ...);
};
struct Overlay { OverlayMethods* methods; };
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" Engine* g_Engine_14D415040;

// @decomp va=0x14083d3a0 symbol=ParticleEngineQuery_14083D3A0 status=cleaned name=C_ParticleSystemQuery::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleEngineQuery_14083D3A0(void*)
{
    g_Engine_14D415040->methods->query(g_Engine_14D415040);
}

// @decomp va=0x14083fe90 symbol=DebugDrawLine_14083FE90 status=cleaned name=C_ParticleSystemQuery::vfunc_40 subsys=client_entities
extern "C" DECOMP_NOINLINE void DebugDrawLine_14083FE90(void*, const Vector& start, const Vector& end,
                                                       int r, int g, int b, bool noDepthTest, float duration)
{
    g_Overlay_14D4ECC50->methods->line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}

// @decomp va=0x14083fe30 symbol=DebugDrawText_14083FE30 status=cleaned name=C_ParticleSystemQuery::vfunc_41 subsys=client_entities
extern "C" DECOMP_NOINLINE void DebugDrawText_14083FE30(void*, const Vector& origin, const char* text,
                                                       int r, int g, int b, bool, float duration)
{
    g_Overlay_14D4ECC50->methods->text(g_Overlay_14D4ECC50, origin, 0, duration, r, g, b, 255, "%s", text);
}

// @decomp va=0x14083feb0 symbol=DebugDrawTriangle_14083FEB0 status=cleaned name=C_ParticleSystemQuery::vfunc_42 subsys=client_entities
extern "C" DECOMP_NOINLINE void DebugDrawTriangle_14083FEB0(void*, const Vector& a, const Vector& b, const Vector& c,
                                                           int red, int green, int blue, int alpha, bool noDepthTest, float duration)
{
    g_Overlay_14D4ECC50->methods->triangle(g_Overlay_14D4ECC50, a, b, c, red, green, blue, alpha, noDepthTest, duration);
}
}
} // namespace src_u5

// --- Merged from ce5_player_bindings_large.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetEntityVectors, GetPlayerValue, SetActiveParticleEntity.
// ---------------------------------------------------------------------------

namespace ClientPlayerBindings
{
using namespace ScriptBinding;
extern "C" const SQTypeTag g_EntityType_141F30CF0;
extern "C" void SetVectors_140774720(void*, const float*, const float*);
extern "C" int GetPlayerValue_14067B870(byte*);
extern "C" int g_ActiveParticleEntity_142348ABC;

static FORCEINLINE byte* GetPlayer(void* entity)
{
    using Method = byte* (*)(void*);
    return (*static_cast<Method**>(entity))[0x550 / 8](entity);
}

// @decomp va=0x1407af980 symbol=SetEntityVectors_1407AF980 status=cleaned name=SetEntityVectors subsys=client_entities
extern "C" DECOMP_NOINLINE int SetEntityVectors_1407AF980(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    const float* vectors = reinterpret_cast<const float*>(args);
    SetVectors_140774720(entity, vectors + 9, vectors + 13);
    return Finish(vm, 0);
}

// @decomp va=0x1407afcc0 symbol=GetPlayerValue_1407AFCC0 status=cleaned name=GetPlayerValue subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlayerValue_1407AFCC0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    byte* player;
    int value = entity && (player = GetPlayer(entity)) ? GetPlayerValue_14067B870(player) : -1;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x140849090 symbol=SetActiveParticleEntity_140849090 status=cleaned name=SetActiveParticleEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int SetActiveParticleEntity_140849090(VM* vm)
{
    Value arg = vm->args[1];
    int* entity = static_cast<int*>(CastType(vm, &arg, &g_EntityType_141F30CF0));
    g_ActiveParticleEntity_142348ABC = entity ? entity[2] : -1;
    return Finish(vm, 0);
}
}
} // namespace src_u6

// --- Merged from ce5_playlist_large.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: StopMatchmaking, CancelMatchmaking, StartMatchmaking, and 12 more.
// ---------------------------------------------------------------------------

namespace ClientPlaylist
{
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long g_MainThread_1641E443C;
extern "C" int g_Top_14D4EE8B8[2];
extern "C" void* g_Stack_14D4EE8B8[2][512];
extern "C" void* g_MainVM_14D4D9700;
extern "C" void* g_WorkerVM_14D4EA680;
extern "C" void* g_ClientVM_14D4151F0;
extern "C" void* g_Engine_14D415040;
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void* GetVM()
{
    unsigned index = GetCurrentThreadId() != g_MainThread_1641E443C;
    int top = g_Top_14D4EE8B8[index];
    if (top)
    {
        void* vm = g_Stack_14D4EE8B8[index][top];
        if (vm)
            return vm;
    }
    return index == 0 ? g_MainVM_14D4D9700 : g_WorkerVM_14D4EA680;
}

template<int Offset, class Result, class... Args>
static FORCEINLINE Result EngineCall(Args... args)
{
    using Method = Result (*)(void*, Args...);
    return (*reinterpret_cast<Method**>(g_Engine_14D415040))[Offset / 8](g_Engine_14D415040, args...);
}

static FORCEINLINE bool CheckConnection(const char* message)
{
    if (!EngineCall<0x628, bool>() && GetVM() == g_ClientVM_14D4151F0)
    {
        ScriptError_1408DDB70(message);
        return false;
    }
    return true;
}

extern "C" const char g_EmptyString_141324120[];

extern "C" const char g_StopMatchmakingError_141440058[];

// @decomp va=0x14082d120 symbol=StopMatchmaking_14082D120 status=cleaned name=StopMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE void StopMatchmaking_14082D120()
{
    if (!CheckConnection(g_StopMatchmakingError_141440058))
        return;
    return EngineCall<0x370, void>();
}

extern "C" const char g_CancelMatchmakingError_141440088[];

// @decomp va=0x14082d1c0 symbol=CancelMatchmaking_14082D1C0 status=cleaned name=CancelMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE void CancelMatchmaking_14082D1C0()
{
    if (!CheckConnection(g_CancelMatchmakingError_141440088))
        return;
    return EngineCall<0x378, void>();
}

extern "C" const char g_StartMatchmakingError_141440150[];

// @decomp va=0x14082cfd0 symbol=StartMatchmaking_14082CFD0 status=cleaned name=StartMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE void StartMatchmaking_14082CFD0(const char* playlist)
{
    if (!CheckConnection(g_StartMatchmakingError_141440150))
        return;
    return EngineCall<0x368, void>(playlist);
}

extern "C" const char g_GetCurrentPlaylistGamemodesCountError_14143F7E0[];

// @decomp va=0x14082c6a0 symbol=GetCurrentPlaylistGamemodesCount_14082C6A0 status=cleaned name=GetCurrentPlaylistGamemodesCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistGamemodesCount_14082C6A0()
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodesCountError_14143F7E0))
        return 0;
    return EngineCall<0x2e8, u8>();
}

extern "C" const char g_GetCurrentPlaylistMapsCountError_1414400E8[];

// @decomp va=0x14082ce80 symbol=GetCurrentPlaylistMapsCount_14082CE80 status=cleaned name=GetCurrentPlaylistMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistMapsCount_14082CE80()
{
    if (!CheckConnection(g_GetCurrentPlaylistMapsCountError_1414400E8))
        return 0;
    return EngineCall<0x338, u8>();
}

extern "C" const char g_GetPlaylistGamemodesCountError_14143F688[];

// @decomp va=0x14082c740 symbol=GetPlaylistGamemodesCount_14082C740 status=cleaned name=GetPlaylistGamemodesCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistGamemodesCount_14082C740(const char* playlist)
{
    if (!CheckConnection(g_GetPlaylistGamemodesCountError_14143F688))
        return 0;
    return EngineCall<0x2f0, u8>(playlist);
}

extern "C" const char g_GetPlaylistMapsCountError_141440120[];

// @decomp va=0x14082cf20 symbol=GetPlaylistMapsCount_14082CF20 status=cleaned name=GetPlaylistMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistMapsCount_14082CF20(const char* playlist)
{
    if (!CheckConnection(g_GetPlaylistMapsCountError_141440120))
        return 0;
    return EngineCall<0x340, u8>(playlist);
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexMapsCountError_14143F9E0[];

// @decomp va=0x14082cb50 symbol=GetCurrentPlaylistGamemodeByIndexMapsCount_14082CB50 status=cleaned name=GetCurrentPlaylistGamemodeByIndexMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistGamemodeByIndexMapsCount_14082CB50(int index)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexMapsCountError_14143F9E0))
        return 0;
    return EngineCall<0x318, u8>(u8(index));
}

extern "C" const char g_GetPlaylistGamemodeByIndexMapsCountError_14143F820[];

// @decomp va=0x14082cbf0 symbol=GetPlaylistGamemodeByIndexMapsCount_14082CBF0 status=cleaned name=GetPlaylistGamemodeByIndexMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistGamemodeByIndexMapsCount_14082CBF0(const char* playlist, int index)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexMapsCountError_14143F820))
        return 0;
    return EngineCall<0x320, u8>(playlist, u8(index));
}

extern "C" const char g_GetPlaylistCountError_14143F3C0[];

// @decomp va=0x14082b9c0 symbol=GetPlaylistCount_14082B9C0 status=cleaned name=GetPlaylistCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistCount_14082B9C0()
{
    if (!CheckConnection(g_GetPlaylistCountError_14143F3C0))
        return 0;
    return EngineCall<0x210, int>();
}

extern "C" const char g_AreWeMatchmakingError_1414400B8[];

// @decomp va=0x14082d260 symbol=AreWeMatchmaking_14082D260 status=cleaned name=AreWeMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE bool AreWeMatchmaking_14082D260()
{
    if (!CheckConnection(g_AreWeMatchmakingError_1414400B8))
        return false;
    return EngineCall<0x380, bool>();
}

extern "C" const char g_GetCurrentPlaylistNameError_14143F780[];

// @decomp va=0x14082c600 symbol=GetCurrentPlaylistName_14082C600 status=cleaned name=GetCurrentPlaylistName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistName_14082C600()
{
    if (!CheckConnection(g_GetCurrentPlaylistNameError_14143F780))
        return g_EmptyString_141324120;
    return EngineCall<0x2a0, const char*>();
}

extern "C" const char g_GetGamemodeVarError_14143F396[];

// @decomp va=0x14082b8e0 symbol=GetGamemodeVar_14082B8E0 status=cleaned name=GetGamemodeVar subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetGamemodeVar_14082B8E0(const char* group, const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetGamemodeVarError_14143F396))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x290, const char*>(group, key);
    return value ? value : fallback;
}

extern "C" const char g_GetPlaylistVarOrUseValueOriginalError_14143FAE8[];

// @decomp va=0x14082bb30 symbol=GetPlaylistVarOrUseValueOriginal_14082BB30 status=cleaned name=GetPlaylistVarOrUseValueOriginal subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistVarOrUseValueOriginal_14082BB30(const char* group, const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetPlaylistVarOrUseValueOriginalError_14143FAE8))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x228, const char*>(group, key);
    return value ? value : fallback;
}

extern "C" const char g_GetCurrentPlaylistVarOrUseValueError_14143FB28[];

// @decomp va=0x14082bc10 symbol=GetCurrentPlaylistVarOrUseValue_14082BC10 status=cleaned name=GetCurrentPlaylistVarOrUseValue subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistVarOrUseValue_14082BC10(const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarOrUseValueError_14143FB28))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x2c0, const char*>(key);
    return value ? value : fallback;
}
}
} // namespace src_u7

// --- Merged from ce5_playlist_numeric_large.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetPlaylistVarBool, GetPlaylistVarInt, GetPlaylistVarFloat, and 3 more.
// ---------------------------------------------------------------------------

namespace ClientPlaylistNumeric
{
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long g_MainThread_1641E443C;
extern "C" int g_Top_14D4EE8B8[2];
extern "C" void* g_Stack_14D4EE8B8[2][512];
extern "C" void* g_MainVM_14D4D9700;
extern "C" void* g_WorkerVM_14D4EA680;
extern "C" void* g_ClientVM_14D4151F0;
extern "C" void* g_Engine_14D415040;
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void* GetVM()
{
    unsigned index = GetCurrentThreadId() != g_MainThread_1641E443C;
    int top = g_Top_14D4EE8B8[index];
    if (top)
    {
        void* vm = g_Stack_14D4EE8B8[index][top];
        if (vm)
            return vm;
    }
    return index == 0 ? g_MainVM_14D4D9700 : g_WorkerVM_14D4EA680;
}

template<int Offset, class Result, class... Args>
static FORCEINLINE Result EngineCall(Args... args)
{
    using Method = Result (*)(void*, Args...);
    return (*reinterpret_cast<Method**>(g_Engine_14D415040))[Offset / 8](g_Engine_14D415040, args...);
}

static FORCEINLINE bool CheckConnection(const char* message)
{
    if (!EngineCall<0x628, bool>() && GetVM() == g_ClientVM_14D4151F0)
    {
        ScriptError_1408DDB70(message);
        return false;
    }
    return true;
}

struct ValidationSetting
{
    byte pad[0x6c];
    int enabled;
};
extern "C" ValidationSetting* g_Validation_142314D78;
extern "C" int ParseInt_1411ADE3C(const char*, char**, int);
extern "C" float ParseFloat_1411B2850(const char*, char**);
extern "C" const char g_BoolError_14143F440[];
extern "C" const char g_IntError_14143F490[];
extern "C" const char g_FloatError_14143F358[];
extern "C" const char g_Name_14143FA58[];
extern "C" const char g_Name_14143FAA0[];
extern "C" const char g_Name_14143FC78[];
extern "C" const char g_Name_14143FB98[];
extern "C" const char g_Name_14143FBF0[];
extern "C" const char g_Name_14143F760[];

extern "C" const char g_GetPlaylistVarBoolError_14143FA28[];

// @decomp va=0x14082bdc0 symbol=GetPlaylistVarBool_14082BDC0 status=cleaned name=GetPlaylistVarBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetPlaylistVarBool_14082BDC0(const char* playlist, const char* key, bool fallback)
{
    if (!CheckConnection(g_GetPlaylistVarBoolError_14143FA28))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    if (value)
    {
        if (*value == '1')
            fallback = true;
        else if (*value == '0')
            fallback = false;
        else if (g_Validation_142314D78->enabled)
            ScriptError_1408DDB70(g_BoolError_14143F440, g_Name_14143FA58, playlist, key, fallback ? "true" : "false", value);
    }
    return fallback;
}

extern "C" const char g_GetPlaylistVarIntError_14143FA70[];

// @decomp va=0x14082bf10 symbol=GetPlaylistVarInt_14082BF10 status=cleaned name=GetPlaylistVarInt subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistVarInt_14082BF10(const char* playlist, const char* key, int fallback)
{
    if (!CheckConnection(g_GetPlaylistVarIntError_14143FA70))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    if (value)
    {
        char* end;
        int parsed = ParseInt_1411ADE3C(value, &end, 10);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_IntError_14143F490, g_Name_14143FAA0, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}

extern "C" const char g_GetPlaylistVarFloatError_14143FC48[];

// @decomp va=0x14082c040 symbol=GetPlaylistVarFloat_14082C040 status=cleaned name=GetPlaylistVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPlaylistVarFloat_14082C040(const char* playlist, const char* key, float fallback)
{
    if (!CheckConnection(g_GetPlaylistVarFloatError_14143FC48))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    if (value)
    {
        char* end;
        float parsed = ParseFloat_1411B2850(value, &end);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_FloatError_14143F358, g_Name_14143FC78, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}

extern "C" const char g_GetCurrentPlaylistVarBoolError_14143FCC8[];

// @decomp va=0x14082c240 symbol=GetCurrentPlaylistVarBool_14082C240 status=cleaned name=GetCurrentPlaylistVarBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetCurrentPlaylistVarBool_14082C240(const char* key, bool fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarBoolError_14143FCC8))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    const char* playlist = EngineCall<0x2a0, const char*>();
    if (value)
    {
        if (*value == '1')
            fallback = true;
        else if (*value == '0')
            fallback = false;
        else if (g_Validation_142314D78->enabled)
            ScriptError_1408DDB70(g_BoolError_14143F440, g_Name_14143FB98, playlist, key, fallback ? "true" : "false", value);
    }
    return fallback;
}

extern "C" const char g_GetCurrentPlaylistVarIntError_14143FBB8[];

// @decomp va=0x14082c390 symbol=GetCurrentPlaylistVarInt_14082C390 status=cleaned name=GetCurrentPlaylistVarInt subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistVarInt_14082C390(const char* key, int fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarIntError_14143FBB8))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    const char* playlist = EngineCall<0x2a0, const char*>();
    if (value)
    {
        char* end;
        int parsed = ParseInt_1411ADE3C(value, &end, 10);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_IntError_14143F490, g_Name_14143FBF0, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}

extern "C" const char g_GetCurrentPlaylistVarFloatError_14143FC10[];

// @decomp va=0x14082c4c0 symbol=GetCurrentPlaylistVarFloat_14082C4C0 status=cleaned name=GetCurrentPlaylistVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float GetCurrentPlaylistVarFloat_14082C4C0(const char* key, float fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarFloatError_14143FC10))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    const char* playlist = EngineCall<0x2a0, const char*>();
    if (value)
    {
        char* end;
        float parsed = ParseFloat_1411B2850(value, &end);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_FloatError_14143F358, g_Name_14143F760, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}
}
} // namespace src_u8

// --- Merged from ce5_playlist_values_large.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetMatchmakingPlaylist, GetPlaylistName, GetPlaylistVarString, and 7 more.
// ---------------------------------------------------------------------------

namespace ClientPlaylistValues
{
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long g_MainThread_1641E443C;
extern "C" int g_Top_14D4EE8B8[2];
extern "C" void* g_Stack_14D4EE8B8[2][512];
extern "C" void* g_MainVM_14D4D9700;
extern "C" void* g_WorkerVM_14D4EA680;
extern "C" void* g_ClientVM_14D4151F0;
extern "C" void* g_Engine_14D415040;
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void* GetVM()
{
    unsigned index = GetCurrentThreadId() != g_MainThread_1641E443C;
    int top = g_Top_14D4EE8B8[index];
    if (top)
    {
        void* vm = g_Stack_14D4EE8B8[index][top];
        if (vm)
            return vm;
    }
    return index == 0 ? g_MainVM_14D4D9700 : g_WorkerVM_14D4EA680;
}

template<int Offset, class Result, class... Args>
static FORCEINLINE Result EngineCall(Args... args)
{
    using Method = Result (*)(void*, Args...);
    return (*reinterpret_cast<Method**>(g_Engine_14D415040))[Offset / 8](g_Engine_14D415040, args...);
}

static FORCEINLINE bool CheckConnection(const char* message)
{
    if (!EngineCall<0x628, bool>() && GetVM() == g_ClientVM_14D4151F0)
    {
        ScriptError_1408DDB70(message);
        return false;
    }
    return true;
}

extern "C" const char g_EmptyString_141324120[];
extern "C" const char g_NoPlaylist_141440030[];
extern "C" void SetPlaylist_1402475D0(const char*);
extern "C" const char g_NotFound_14143F700[];
extern "C" const char g_NotFound_14143F700[];
extern "C" const char g_NotFound_14143F960[];
extern "C" const char g_NotFound_14143F8A8[];
extern "C" const char g_NotFound_14143F8A8[];

extern "C" const char g_SetMatchmakingPlaylistError_141440180[];

// @decomp va=0x14082d070 symbol=SetMatchmakingPlaylist_14082D070 status=cleaned name=SetMatchmakingPlaylist subsys=client_entities
extern "C" DECOMP_NOINLINE void SetMatchmakingPlaylist_14082D070(const char* playlist)
{
    if (!CheckConnection(g_SetMatchmakingPlaylistError_141440180))
        return;
    if (!*playlist)
        ScriptError_1408DDB70(g_NoPlaylist_141440030);
    else
        SetPlaylist_1402475D0(playlist);
}

extern "C" const char g_GetPlaylistNameError_14143FAB8[];

// @decomp va=0x14082ba60 symbol=GetPlaylistName_14082BA60 status=cleaned name=GetPlaylistName subsys=client_entities
extern "C" DECOMP_NOINLINE const char** GetPlaylistName_14082BA60(const char** output, int index)
{
    if (!CheckConnection(g_GetPlaylistNameError_14143FAB8))
    {
        *output = g_EmptyString_141324120;
        return output;
    }
    *output = EngineCall<0x218, const char*>(index);
    return output;
}

extern "C" const char g_GetPlaylistVarStringError_14143FB68[];

// @decomp va=0x14082bce0 symbol=GetPlaylistVarString_14082BCE0 status=cleaned name=GetPlaylistVarString subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistVarString_14082BCE0(const char* playlist, const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetPlaylistVarStringError_14143FB68))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    return value ? value : fallback;
}

extern "C" const char g_GetCurrentPlaylistVarStringError_14143FC90[];

// @decomp va=0x14082c180 symbol=GetCurrentPlaylistVarString_14082C180 status=cleaned name=GetCurrentPlaylistVarString subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistVarString_14082C180(const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarStringError_14143FC90))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    return value ? value : fallback;
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexError_14143F6C0[];

// @decomp va=0x14082c7f0 symbol=GetCurrentPlaylistGamemodeByIndex_14082C7F0 status=cleaned name=GetCurrentPlaylistGamemodeByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistGamemodeByIndex_14082C7F0(int index)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexError_14143F6C0))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x2f8, const char*>(u8(index));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F700, EngineCall<0x2a0, const char*>(), index);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetPlaylistGamemodeByIndexError_14143F728[];

// @decomp va=0x14082c8c0 symbol=GetPlaylistGamemodeByIndex_14082C8C0 status=cleaned name=GetPlaylistGamemodeByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistGamemodeByIndex_14082C8C0(const char* playlist, int index)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexError_14143F728))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x300, const char*>(playlist, u8(index));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F700, playlist, index);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetPlaylistGamemodeByIndexVarError_14143F920[];

// @decomp va=0x14082c9a0 symbol=GetPlaylistGamemodeByIndexVar_14082C9A0 status=cleaned name=GetPlaylistGamemodeByIndexVar subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistGamemodeByIndexVar_14082C9A0(const char* playlist, int index, const char* key)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexVarError_14143F920))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x308, const char*>(playlist, u8(index), key);
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F960, playlist, index, key);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexVarError_14143F9A0[];

// @decomp va=0x14082ca80 symbol=GetCurrentPlaylistGamemodeByIndexVar_14082CA80 status=cleaned name=GetCurrentPlaylistGamemodeByIndexVar subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistGamemodeByIndexVar_14082CA80(int index, const char* key, bool required)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexVarError_14143F9A0))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x310, const char*>(u8(index), key, required);
    if (value)
        return value;
    return g_EmptyString_141324120;
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexMapByIndexError_14143F860[];

// @decomp va=0x14082ccb0 symbol=GetCurrentPlaylistGamemodeByIndexMapByIndex_14082CCB0 status=cleaned name=GetCurrentPlaylistGamemodeByIndexMapByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistGamemodeByIndexMapByIndex_14082CCB0(int index, int map)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexMapByIndexError_14143F860))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x328, const char*>(u8(index), u8(map));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F8A8, EngineCall<0x2a0, const char*>(), index, map);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetPlaylistGamemodeByIndexMapByIndexError_14143F8E0[];

// @decomp va=0x14082cda0 symbol=GetPlaylistGamemodeByIndexMapByIndex_14082CDA0 status=cleaned name=GetPlaylistGamemodeByIndexMapByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistGamemodeByIndexMapByIndex_14082CDA0(const char* playlist, int index, int map)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexMapByIndexError_14143F8E0))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x330, const char*>(playlist, u8(index), u8(map));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F8A8, playlist, index, map);
    return g_EmptyString_141324120;
}
}
} // namespace src_u9

// --- Merged from ce5_process_movement_large.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_GameMovement::ProcessMovement.
// ---------------------------------------------------------------------------

namespace ClientMovement
{
struct Vector
{
    float x, y, z;
    FORCEINLINE void Set(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct MoveData
{
    byte pad[0xc];
    Vector viewAngles;
    byte pad2[0x24-0x18];
    int buttons, oldButtons;
    byte pad3[0xd4-0x2c];
    float maxSpeed;
    byte pad4[0x118-0xd8];
    Vector origin, velocity;
};
struct Player
{
    byte pad[0x140];
    Vector velocity, origin;
    byte pad2[0x1a4c-0x158];
    bool processing;
    byte pad3[0x358c-0x1a4d];
    float laggedMovement;
};
struct GameMovement
{
    void* methods;
    Player* player;
    MoveData* mv;
    byte reserved[0x484-0x18];
    Vector oldOrigin;
    byte pad[0x620-0x490];
    bool speedCropped;
};
struct Engine;
struct Methods { void* pad[0x6a0/8]; bool (*skipMovement)(Engine*); };
struct Engine { Methods* methods; };
struct Globals { byte pad[0x30]; float frametime; };

extern "C" Engine* g_Engine_14D415040;
extern "C" Globals* g_Globals_14171F448;
extern "C" void AngleVectors_14042C3A0(Vector*, Vector*, Vector*, Vector*);
extern "C" void CalcAbsoluteVelocity_140620060(Player*);
extern "C" void CalcAbsolutePosition_14061F810(Player*);
extern "C" float GetMaxSpeed_140804AF0(Player*);
extern "C" void PlayerMove_1408221B0(GameMovement*);

// @decomp va=0x140805ee0 symbol=ProcessMovement_140805EE0 status=cleaned name=C_GameMovement::ProcessMovement subsys=client_entities
extern "C" DECOMP_NOINLINE void ProcessMovement_140805EE0(GameMovement* self, Player* player, MoveData* mv)
{
    if (g_Engine_14D415040->methods->skipMovement(g_Engine_14D415040))
        return;
    Globals* globals = g_Globals_14171F448;
    float saved = globals->frametime;
    self->player = player;
    self->mv = mv;
    self->speedCropped = false;
    self->oldOrigin.Set(mv->origin);
    globals->frametime *= self->player->laggedMovement;
    Vector forward, right;
    AngleVectors_14042C3A0(&self->mv->viewAngles, &forward, &right, nullptr);
    Player* current = self->player;
    CalcAbsoluteVelocity_140620060(current);
    self->mv->velocity.Set(current->velocity);
    current = self->player;
    CalcAbsolutePosition_14061F810(current);
    self->mv->origin.Set(current->origin);
    self->mv->maxSpeed = GetMaxSpeed_140804AF0(player);
    PlayerMove_1408221B0(self);
    self->mv->oldButtons = self->mv->buttons;
    if (self->player)
        self->player->processing = false;
    g_Globals_14171F448->frametime = saved;
}
}
} // namespace src_u10

// --- Merged from ce5_progress_large.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetProgressPercent.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

extern "C" int g_Current_16069273C;
extern "C" float GetProgress_1402461E0(int);

// @decomp va=0x1407ab3a0 symbol=GetProgressPercent_1407AB3A0 status=cleaned name=GetProgressPercent subsys=client_entities
extern "C" DECOMP_NOINLINE int GetProgressPercent_1407AB3A0(VM* vm)
{
    int value = g_Current_16069273C == -1 ? 0 : _mm_cvtss_si32(_mm_set_ss(GetProgress_1402461E0(g_Current_16069273C) * 100.0f));
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
} // namespace src_u11

// --- Merged from ce5_rui_float3_large.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RuiSetFloat3.
// ---------------------------------------------------------------------------

namespace ClientRui
{
using namespace ScriptNumeric;

struct Definition { const char* name; };
struct Instance { Definition* definition; };
struct ArgumentList { Instance* instance; void* data; };
struct Panel
{
    byte pad[6];
    u8 group;
    byte flags;
    Instance* instance;
    void* reserved;
    bool deferred;
    byte padding[15];
};

struct Block { byte pad[12]; int used; };
struct Queue { byte pad[24]; Block* block; };

extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void* (*FindArgument_14D4109F0)(ArgumentList*, const char*, int, u8);
extern "C" const char* g_ArgumentTypeNames_141319FA0[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" Queue g_MainQueue_164713340;
extern "C" Queue g_DrawQueue_164713320;
extern "C" byte* Allocate_140437FB0(Queue*, int);
struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
extern "C" byte* Apply_1407B5000(byte*);
extern "C" byte* Apply_1407B5030(byte*);

static FORCEINLINE bool Invalid(const float& value)
{
    return (*reinterpret_cast<const u32*>(&value) & 0x7f800000) == 0x7f800000;
}

// @decomp va=0x1407a4fb0 symbol=RuiSetFloat3_1407A4FB0 status=cleaned name=RuiSetFloat3 subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetFloat3_1407A4FB0(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        ArgumentList args = {panel->instance, nullptr};
        const char* name = vm->args[2].stringObject + 0x40;
        Vector3* output = static_cast<Vector3*>(FindArgument_14D4109F0(&args, name, 0, 7));
        if (!output)
        {
            ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[7]);
            result = -1;
        }
        else
        {
            result = 0;
            const auto& value = *reinterpret_cast<const Vector3*>(reinterpret_cast<const byte*>(&vm->args[3]) + 4);
            if (Invalid(value.x) || Invalid(value.y) || Invalid(value.z))
            {
                ScriptError_1408DDB70("Tried to set a NAN.");
                result = -1;
            }
            else if (!panel->deferred)
            {
                Vector3 copy = value;
                *output = copy;
            }
            else
            {
                Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
                float x = value.x;
                float y = value.y;
                float z = value.z;
                byte* command = Allocate_140437FB0(queue, 32);
                *reinterpret_cast<decltype(&Apply_1407B5030)*>(command) = Apply_1407B5030;
                command += 8;
                unsigned offset = -reinterpret_cast<u64>(command) & 7;
                byte* data = command + offset;
                *reinterpret_cast<float*>(data + 16) = x;
                *reinterpret_cast<float*>(data + 20) = y;
                *reinterpret_cast<float*>(data + 24) = z;
                *reinterpret_cast<Vector3**>(data + 8) = output;
                queue->block->used += offset + 40;
            }
        }
    }
    else
        result = -1;
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
}
} // namespace src_u12

// --- Merged from ce5_rui_topology_large.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RuiDestroy, UpdateTopology, SetPanelVectorArg.
// ---------------------------------------------------------------------------

namespace ClientRuiTopology
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Topology
{
    u8 index;
    byte reserved[11];
    Vector origin, right, down;
};
struct Panel
{
    void* reserved;
    byte* instance;
    byte padding[9];
    u8 flags;
    u16 unused;
    int argument;
    u64 data;
};
struct ArgumentList { byte* instance; void* data; };

extern "C" Topology* GetTopology_140720DC0(VM*, int);
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void DestroyPanel_1407212C0(unsigned);
extern "C" Panel g_Panels_1646E4680[];
extern "C" const char g_NestedRuiError_141408C90[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" u64 g_DirtyTopologies_1647132A0[];
extern "C" int (*FindIndex_14D4109F8)(ArgumentList*, const char*, int, u8);

static FORCEINLINE int FinishUI(VM* vm, int result)
{
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

static FORCEINLINE int Destroy(VM* vm, int mode)
{
    unsigned handle = GetPanelHandle_140720A20(vm, mode);
    if (handle == ~0u)
        return -1;
    if (handle != ~1u)
    {
        if (g_Panels_1646E4680[handle & 0xfff].instance[0x4a])
        {
            ScriptError_1408DDB70(g_NestedRuiError_141408C90);
            return -1;
        }
        DestroyPanel_1407212C0(handle);
    }
    return 0;
}

// @decomp va=0x1407a4560 symbol=RuiDestroy_1407A4560 status=cleaned name=RuiDestroy subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiDestroy_1407A4560(VM* vm)
{
    return FinishUI(vm, Destroy(vm, 0));
}

// @decomp va=0x1407a45e0 symbol=RuiDestroy_1407A45E0 status=cleaned name=RuiDestroy subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiDestroy_1407A45E0(VM* vm)
{
    return FinishUI(vm, Destroy(vm, 1));
}

// @decomp va=0x1407a4000 symbol=UpdateTopology_1407A4000 status=cleaned name=UpdateTopology subsys=client_entities
extern "C" DECOMP_NOINLINE int UpdateTopology_1407A4000(VM* vm)
{
    Topology* topo = GetTopology_140720DC0(vm, 1);
    int result;
    if (!topo)
        result = -1;
    else
    {
        byte* args = reinterpret_cast<byte*>(vm->args);
        topo->origin = *reinterpret_cast<Vector*>(args + 0x24);
        topo->right = *reinterpret_cast<Vector*>(args + 0x34);
        topo->down = *reinterpret_cast<Vector*>(args + 0x44);
        g_DirtyTopologies_1647132A0[topo->index >> 6] |= 1ull << (topo->index & 63);
        result = 0;
    }
    return FinishUI(vm, result);
}

// @decomp va=0x1407a5730 symbol=SetPanelVectorArg_1407A5730 status=cleaned name=SetPanelVectorArg subsys=client_entities
extern "C" DECOMP_NOINLINE int SetPanelVectorArg_1407A5730(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        result = 0;
        if (vm->args[2].integer)
        {
            const char* name = vm->args[3].stringObject + 0x40;
            ArgumentList args = {panel->instance, nullptr};
            panel->argument = FindIndex_14D4109F8(&args, name, 0, 7);
            if (panel->argument == -1)
            {
                ScriptError_1408DDB70("Couldn't find the variable '%s'", name);
                result = -1;
            }
        }
        else
            panel->argument = -1;
    }
    else
        result = -1;
    return FinishUI(vm, result);
}
}
} // namespace src_u13

// --- Merged from ce5_screen_vector_large.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetPanelSize, GetPanelPosition.
// ---------------------------------------------------------------------------

namespace
{
using namespace ScriptNumeric;

struct Rect
{
    byte padding[0x20];
    __m128 bounds;
};
struct Panel
{
    void* reserved;
    Rect* rect;
    byte padding[24];
};

extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);

template<int Mask>
static FORCEINLINE int GetScreenVector(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int count;
    if (panel)
    {
        __m128 scale = _mm_unpacklo_ps(_mm_set_ss(1920.f), _mm_set_ss(1080.f));
        __m128 value = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(panel->rect->bounds), Mask));
        value = _mm_mul_ps(scale, value);
        ScriptVector::VectorValue vector = {0x40000, value.m128_f32[0], value.m128_f32[1], value.m128_f32[2]};
        PushValue(vm, reinterpret_cast<const Value&>(vector));
        count = 1;
    }
    else
        count = -1;
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return count;
}
}

// @decomp va=0x1407a5810 symbol=GetPanelSize_1407A5810 status=cleaned name=GetPanelSize subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPanelSize_1407A5810(VM* vm)
{
    return GetScreenVector<0xee>(vm);
}

// @decomp va=0x1407a5900 symbol=GetPanelPosition_1407A5900 status=cleaned name=GetPanelPosition subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPanelPosition_1407A5900(VM* vm)
{
    return GetScreenVector<0x44>(vm);
}
} // namespace src_u14

// --- Merged from ce5_script_effects_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptGetGamemodeVar, ScriptSetEffectFlags, ScriptSetEffectTransform.
// ---------------------------------------------------------------------------

namespace ClientScriptEffects
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
extern "C" const char* GetCurrentPlaylistGamemodeByIndexVar_14082CA80(int, const char*, bool);
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);
extern "C" void SetEffectFlags_1407FA3A0(int, bool, bool);
extern "C" void SetEffectTransform_1407F9840(int, const Vector&, const Vector&, void*);
extern "C" byte g_Context_167215060;

static FORCEINLINE int Integer(const Value& value)
{
    return value.type == 0x5000002 ? value.integer : int(value.number);
}

static FORCEINLINE float Number(const Value& value)
{
    return value.type == 0x5000004 ? value.number : float(value.integer);
}

static FORCEINLINE const Vector& GetVector(const Value& value)
{
    return *reinterpret_cast<const Vector*>(reinterpret_cast<const byte*>(&value) + 4);
}

// @decomp va=0x1408487d0 symbol=ScriptGetGamemodeVar_1408487D0 status=cleaned name=ScriptGetGamemodeVar subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptGetGamemodeVar_1408487D0(VM* vm)
{
    const Value* __restrict args = vm->args;
    int required = args[3].integer;
    const char* key = args[2].stringObject + 0x40;
    int index = Integer(args[1]);
    const char* value = GetCurrentPlaylistGamemodeByIndexVar_14082CA80(index, key, required != 0);
    SQ_PushString_141061A50(vm, value, -1);
    return Finish(vm, 1);
}

// @decomp va=0x1408495a0 symbol=ScriptSetEffectFlags_1408495A0 status=cleaned name=ScriptSetEffectFlags subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSetEffectFlags_1408495A0(VM* vm)
{
    const Value* __restrict args = vm->args;
    int second = args[3].integer;
    int first = args[2].integer;
    int index = Integer(args[1]);
    SetEffectFlags_1407FA3A0(index, first != 0, second != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140849920 symbol=ScriptSetEffectTransform_140849920 status=cleaned name=ScriptSetEffectTransform subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSetEffectTransform_140849920(VM* vm)
{
    const Value* __restrict args = vm->args;
    int index = Integer(args[1]);
    const Vector& angles = GetVector(args[3]);
    Vector rotation;
    rotation.x = angles.x;
    rotation.y = angles.y;
    rotation.z = angles.z;
    SetEffectTransform_1407F9840(index, GetVector(args[2]), rotation, &g_Context_167215060);
    return Finish(vm, 0);
}
}
} // namespace src_u15

// --- Merged from ce5_script_queries_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetParticleSystemIndex.
// ---------------------------------------------------------------------------

namespace ClientScriptQueries
{
using namespace ScriptNumeric;
struct ParticleSystem
{
    struct Methods
    {
        void* reserved[9];
        int (*GetIndex)(ParticleSystem*, const char*);
    }* methods;
};

extern "C" ParticleSystem* g_Particles_14D414768;
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140849b00 symbol=GetParticleSystemIndex_140849B00 status=cleaned name=GetParticleSystemIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int GetParticleSystemIndex_140849B00(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    int index;
    if (name && *name)
    {
        index = g_Particles_14D414768->methods->GetIndex(g_Particles_14D414768, name);
        if (index == 0xffff)
        {
            ScriptError_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
            index = 0;
        }
    }
    else
        index = 0;
    Value result;
    result.object = nullptr;
    result.integer = index;
    result.tag = 0x5000002;
    return Push(vm, result);
}
}
} // namespace src_u16

// --- Merged from ce5_script_string_large.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ApplyString.
// ---------------------------------------------------------------------------

namespace ClientScriptString
{
using namespace ScriptBinding;
extern "C" void ApplyString_140786B70(Value*, const char*);

// @decomp va=0x1407adc00 symbol=ApplyString_1407ADC00 status=cleaned name=ApplyString subsys=client_entities
extern "C" DECOMP_NOINLINE int ApplyString_1407ADC00(VM* vm)
{
    Value arg = vm->args[1];
    Value* value = arg.type == 0x01000001 ? nullptr : &arg;
    const char* text = static_cast<const volatile Value&>(vm->args[2]).stringObject;
    ApplyString_140786B70(value, text + 0x40);
    return Finish(vm, 0);
}
}
} // namespace src_u17

// --- Merged from ce5_settings_large.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetJoyInvertY, SetSoundVolume, GetSoundVolume.
// ---------------------------------------------------------------------------

namespace ClientSettings
{
using namespace ScriptNumeric;
struct Base
{
    virtual void ReservedBase();
    char data[0x38];
};

struct IConVar
{
    virtual void Reserved();
    virtual void SetInt(int);
    virtual void SetFloat(float);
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

static FORCEINLINE int Finish(VM* vm, int result)
{
    if (!vm->shared->hasError)
        return result;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x1407b0fe0 symbol=GetJoyInvertY_1407B0FE0 status=cleaned name=GetJoyInvertY subsys=client_entities
extern "C" DECOMP_NOINLINE int GetJoyInvertY_1407B0FE0(VM* vm)
{
    ConVarRef var("joy_inverty");
    SQ_PushBool_141061CD0(vm, var.variable->value != 0);
    return Finish(vm, 1);
}

// @decomp va=0x1407b10b0 symbol=SetSoundVolume_1407B10B0 status=cleaned name=SetSoundVolume subsys=client_entities
extern "C" DECOMP_NOINLINE int SetSoundVolume_1407B10B0(VM* vm)
{
    const Value& arg = vm->args[1];
    float volume = arg.type == 0x5000004 ? arg.number : float(arg.integer);
    ConVarRef var("sound_volume");
    var.object->SetFloat(volume);
    return Finish(vm, 0);
}

// @decomp va=0x1407b11a0 symbol=GetSoundVolume_1407B11A0 status=cleaned name=GetSoundVolume subsys=client_entities
extern "C" DECOMP_NOINLINE int GetSoundVolume_1407B11A0(VM* vm)
{
    ConVarRef var("sound_volume");
    Value result;
    result.object = nullptr;
    result.tag = 0x5000004;
    result.number = var.variable->number;
    return Push(vm, result);
}
}
} // namespace src_u18

// --- Merged from ce5_speech_large.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: QueueSpeech.
// ---------------------------------------------------------------------------

namespace ClientSpeech
{
using namespace ScriptBinding;
struct Voice;
struct VoiceStatus { u32 padding[3]; u32 state; byte data[0x30]; };
struct VoiceMethods
{
    void* reserved[0xb0/8];
    long (*GetStatus)(Voice*, VoiceStatus*, void*);
};
struct Voice { VoiceMethods* methods; };
struct Message { char text[256]; u32 flags; };

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const void*, void*, u32, const void*, void**);
extern "C" const byte g_VoiceClass_1412EF648[], g_VoiceInterface_1412EF638[];
extern "C" Voice* g_Voice_14D4DCF90;
extern "C" int g_Mode_1666EDE40;
extern "C" u32 g_Write_1693B4C88, g_Read_1693B4C8C;
extern "C" Message g_Messages_1693B4CA0[];
extern "C" unsigned g_Flags_1685B4A64;
extern "C" void Speak_14091D210(const char*);
extern "C" void CopyText_1411BD6D0(char*, const char*, u64);

static FORCEINLINE bool Initialize()
{
    if (g_Voice_14D4DCF90)
        return true;
    if (CoCreateInstance(g_VoiceClass_1412EF648, nullptr, 23, g_VoiceInterface_1412EF638,
                         reinterpret_cast<void**>(&g_Voice_14D4DCF90)) < 0)
    {
        g_Voice_14D4DCF90 = nullptr;
        return false;
    }
    return g_Voice_14D4DCF90 != nullptr;
}

static FORCEINLINE bool Idle()
{
    bool idle = false;
    if (g_Voice_14D4DCF90)
    {
        VoiceStatus status;
        g_Voice_14D4DCF90->methods->GetStatus(g_Voice_14D4DCF90, &status, nullptr);
        idle = status.state == 1;
        _ReadWriteBarrier();
    }
    return idle;
}

static FORCEINLINE void Submit(const char* text)
{
    if (g_Mode_1666EDE40 == 1 || !Initialize())
        return;
    if (g_Read_1693B4C8C == g_Write_1693B4C88 && Idle())
    {
        Speak_14091D210(text);
        g_Flags_1685B4A64 = 0;
        return;
    }
    u32 next = (g_Write_1693B4C88 + 1) & 127;
    if (next == g_Read_1693B4C8C)
        return;
    CopyText_1411BD6D0(g_Messages_1693B4CA0[g_Write_1693B4C88].text, text, 256);
    g_Messages_1693B4CA0[g_Write_1693B4C88].flags = 0;
    g_Write_1693B4C88 = next;
}

struct Player
{
    byte pad[0x38];
    unsigned index;
    byte reserved[0x2cb0 - 0x3c];
    bool enabled, muted;
};
struct Engine
{
    struct Methods { void* slots[25]; bool (*Speaking)(Engine*, unsigned, int); }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" bool IsBlocked_1409A8320(unsigned);

static FORCEINLINE unsigned CurrentSpeaker()
{
    if (g_Voice_14D4DCF90)
    {
        VoiceStatus status;
        g_Voice_14D4DCF90->methods->GetStatus(g_Voice_14D4DCF90, &status, nullptr);
        bool active = status.state != 1;
        _ReadWriteBarrier();
        if (active)
            return g_Flags_1685B4A64;
    }
    return 0;
}

// @decomp va=0x14067b870 symbol=PlayerVoiceState_14067B870 status=cleaned name=PlayerVoiceState subsys=client_entities
extern "C" DECOMP_NOINLINE int PlayerVoiceState_14067B870(Player* player)
{
    unsigned speaker = CurrentSpeaker();
    if (speaker == player->index)
        return 2;
    if (!player->enabled)
        return -1;
    if (IsBlocked_1409A8320(player->index - 1))
        return 0;
    if (player->muted)
        return 1;
    return g_Engine_14D415040->methods->Speaking(g_Engine_14D415040, player->index, 0) ? 2 : 3;
}

// @decomp va=0x140791780 symbol=SubmitSpeech_140791780 status=cleaned name=SubmitSpeech subsys=client_entities
extern "C" DECOMP_NOINLINE void SubmitSpeech_140791780(const char* text)
{
    Submit(text);
}

// @decomp va=0x1407aeeb0 symbol=QueueSpeech_1407AEEB0 status=cleaned name=QueueSpeech subsys=client_entities
extern "C" DECOMP_NOINLINE int QueueSpeech_1407AEEB0(VM* vm)
{
    Submit(vm->args[1].stringObject + 0x40);
    return Finish(vm, 0);
}
}
} // namespace src_u19

// --- Merged from ce5_storage_large.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: AppendVectorSlot, PurgePool.
// ---------------------------------------------------------------------------

namespace ClientEntityStorage
{
struct Vector { float x, y, z; };

struct VectorAllocator
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static VectorAllocator* g_Allocator_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static __forceinline VectorAllocator* GetVectorAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<T*>(GetVectorAllocator()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T)));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = static_cast<T*>(GetVectorAllocator()->Alloc(nBytes));
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorStorage
{
    VectorMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

    FORCEINLINE s32 AddUninitialized()
    {
        const s64 elem = m_Size;
        s64 need = static_cast<s64>(static_cast<s32>(elem) + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(static_cast<s64>(static_cast<s32>(elem) + 1));
        m_Size++;
        return elem;
    }

};

// @decomp va=0x140842ea0 symbol=AppendVectorSlot_140842EA0 status=cleaned name=AppendVectorSlot subsys=client_entities
extern "C" DECOMP_NOINLINE s32 AppendVectorSlot_140842EA0(VectorStorage<Vector>* vector)
{
    return vector->AddUninitialized();
}

struct Node
{
    void* item;
    u16 m_nPrev, m_nNext;
};

struct Pool
{
    Node* m_pNodes;
    byte storage[16];
    u16 m_nHead, m_nTail, m_nFree, m_nCount, reserved, m_nMax;
};
extern "C" Pool g_Pool_1422E8F60;

// @decomp va=0x14084a7a0 symbol=PurgePool_14084A7A0 status=cleaned name=PurgePool subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgePool_14084A7A0()
{
    if (g_Pool_1422E8F60.m_nMax == 0xffff)
        return;
    u16 cur = g_Pool_1422E8F60.m_nHead;
    while (cur != 0xffff)
    {
        Node* pN = &g_Pool_1422E8F60.m_pNodes[cur];
        u16 nxt = pN->m_nNext;
        pN->m_nPrev = cur;
        pN->m_nNext = (nxt == 0xffff) ? g_Pool_1422E8F60.m_nFree : nxt;
        cur = nxt;
    }
    if (g_Pool_1422E8F60.m_nHead != 0xffff)
        g_Pool_1422E8F60.m_nFree = g_Pool_1422E8F60.m_nHead;
    g_Pool_1422E8F60.m_nHead = 0xffff;
    g_Pool_1422E8F60.m_nTail = 0xffff;
    g_Pool_1422E8F60.m_nCount = 0;
}

}
} // namespace src_u20

// --- Merged from ce5_team_stat_large.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetTeamStat.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

namespace
{
struct Team
{
    struct Methods
    {
        void* reserved[0x718 / 8];
        int (*GetStat)(Team*);
    }* methods;
    byte padding[0xa14 - 8];
    int number;
};
extern "C" Team** g_Teams_16447CB18;
extern "C" int g_TeamCount_16447CB30;

static FORCEINLINE Team* FindTeam(int number)
{
    for (int i = 0; i < g_TeamCount_16447CB30; ++i)
    {
        if (g_Teams_16447CB18[i]->number == number)
            return g_Teams_16447CB18[i];
    }
    return nullptr;
}
}

// @decomp va=0x1407ac8b0 symbol=GetTeamStat_1407AC8B0 status=cleaned name=GetTeamStat subsys=client_entities
extern "C" DECOMP_NOINLINE int GetTeamStat_1407AC8B0(VM* vm)
{
    const Value& arg = vm->args[1];
    Team* team = FindTeam(arg.type == 0x05000002 ? arg.integer : int(arg.number));
    int value = team ? team->methods->GetStat(team) : 0;
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
} // namespace src_u21

// --- Merged from ce5_timescale_shutdown_large.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyTimescale.
// ---------------------------------------------------------------------------

namespace ClientTimescale
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct SubscriptionMap
{
    void* compare;
    Storage entries;
    u16 root, count, freeHead, last;
    byte reserved[0x20];
};
struct Timescale
{
    void* methods;
    SubscriptionMap subscriptions;
    Storage changes;
    int count;
};
extern "C" byte g_Methods_141446068[], g_BaseMethods_1413EA028[];
extern "C" void Shutdown_1408394A0(Timescale*);
extern "C" void Disconnect_14083B410(Timescale*);
extern "C" void Clear_14047BEE0(SubscriptionMap*);
extern "C" void RemoveAll_1404810A0(SubscriptionMap*);

// @decomp va=0x140839340 symbol=DestroyTimescale_140839340 status=cleaned name=DestroyTimescale subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyTimescale_140839340(Timescale* self)
{
    self->methods = g_Methods_141446068;
    Shutdown_1408394A0(self);
    self->count = 0;
    self->changes.Purge();
    self->changes.Purge();
    self->methods = g_BaseMethods_1413EA028;
    Disconnect_14083B410(self);
    SubscriptionMap& map = self->subscriptions;
    Clear_14047BEE0(&map);
    RemoveAll_1404810A0(&map);
    map.freeHead = 0xffff;
    map.entries.Purge();
    map.last = 0xffff;
    map.entries.Purge();
}
}
} // namespace src_u22

// --- Merged from ce5_tree_alloc_large.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: TreeNewNode.
// ---------------------------------------------------------------------------

namespace ClientTreeStorage
{
struct Allocator
{
    virtual void Unknown0() = 0;
    virtual void* Alloc(u64) = 0;
    virtual void Unknown2() = 0;
    virtual void* Realloc(void*, u64) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
template<size_t N>
struct Tree
{
    struct Node { byte value[N - 8]; u16 left, right, parent, tag; };
    Node* nodes;
    s64 count, grow;
    u32 reserved;
    u16 freeHead, root, used, last;
    Node* base;
    struct Iterator
    {
        u16 value;
        FORCEINLINE Iterator(u16 i) : value(i) {}
        FORCEINLINE operator u16() const { return value; }
    };
    FORCEINLINE bool Valid(u16 i) const { return i < u16(count); }
    FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
    FORCEINLINE Iterator After(u16 i) const { return Valid(i + 1) ? Iterator(i + 1) : Iterator(-1); }
    FORCEINLINE Iterator Next() const
    {
        return Valid(last) ? After(last) : First();
    }
    FORCEINLINE void Grow()
    {
        if (grow < 0) return;
        s64 size = count, wanted = count + 1;
        if (grow)
            size = (1 + (wanted - 1) / grow) * grow;
        else
        {
            if (!size) size = (31 + sizeof(Node)) / sizeof(Node);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        count = size;
        if (nodes)
            nodes = static_cast<Node*>(MemAlloc()->Realloc(nodes, count * sizeof(Node)));
        else
        {
            auto bytes = count * sizeof(Node);
            nodes = static_cast<Node*>(MemAlloc()->Alloc(bytes));
        }
    }
};
}
using namespace ClientTreeStorage;

extern "C" int g_GrowFailures_1696E31E8;
extern "C" int g_IndexFailures_1696E26C0;

// @decomp va=0x1407b3bd0 symbol=TreeNewNode_1407B3BD0 status=cleaned name=TreeNewNode subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_1407B3BD0(Tree<0x10>* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree<0x10>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696E31E8 < 10) ++g_GrowFailures_1696E31E8;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696E26C0 < 10) ++g_IndexFailures_1696E26C0;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}

extern "C" int g_GrowFailures_1696E50B8;
extern "C" int g_IndexFailures_1696E50B0;

// @decomp va=0x14084af30 symbol=TreeNewNode_14084AF30 status=cleaned name=TreeNewNode subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_14084AF30(Tree<0x10>* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree<0x10>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696E50B8 < 10) ++g_GrowFailures_1696E50B8;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696E50B0 < 10) ++g_IndexFailures_1696E50B0;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}
} // namespace src_u23
