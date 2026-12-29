// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include <new>
#include <intrin.h>
#include <windows.h>

// --- Merged from zq2s_dispatch_impact.cpp ---
namespace src_m0 {
namespace ScriptEntityActions
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void ScriptError_1408DDB70(const char*, ...);
struct Methods
{
    void* reserved[91];
    void (*dispatch)(void*, void*, const void*, const void*, const void*, short, int, int, int, void*, s64);
};

static FORCEINLINE int IntArg(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}

static FORCEINLINE const void* VectorArg(const Value& value)
{
    return reinterpret_cast<const u8*>(&value) + 4;
}
}
using namespace ScriptEntityActions;

extern "C" __declspec(dllexport) void* KeepImpactCast(VM*, const Value* value, const SQTypeTag* tag)
{
    return CastType(value->tagLane, value, tag);
}

// @decomp va=0x140d14e80 symbol=SQ_DispatchImpactEffects_140D14E80 status=cleaned name=DispatchImpactEffects subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DispatchImpactEffects_140D14E80(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int flags = IntArg(args[10]);
    Value arg = args[9];
    void* source = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    int index8 = IntArg(args[8]);
    int index7 = IntArg(args[7]);
    int index6 = IntArg(args[6]);
    int index5 = IntArg(args[5]);
    arg = args[1];
    void* hit = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!hit)
        ScriptError_1408DDB70("DispatchImpactEffects: No hit entity given");
    else
        (*static_cast<Methods**>(receiver))->dispatch(receiver, hit, VectorArg(args[2]), VectorArg(args[3]),
            VectorArg(args[4]), short(index5), index6, index7, index8, source, flags);
    return Finish(vm, 0);
}
} // namespace src_m0

// --- Merged from zq2s_grow_server_records.cpp ---
namespace src_m1 {
namespace ServerRecords
{
struct Vector { float x, y, z; };
struct Record
{
    int handle, type;
    Vector position;
    u32 a, b, c, d;
    float time;
    u32 e, f;
    int owner;
    u32 g, h;

    Record() : handle(-1), owner(-1) {}
    Record(const Record& source)
        : handle(source.handle), type(source.type), position(source.position),
          a(source.a), b(source.b), c(source.c), d(source.d), time(source.time),
          e(source.e), f(source.f), owner(source.owner), g(source.g), h(source.h) {}
};
static_assert(sizeof(Record) == 60, "Record layout");

struct Allocator
{
    void* (*allocate)(Allocator*, size_t, size_t);
    void (*free)(Allocator*, void*);
};
struct List
{
    Record* data;
    u32 count;
    volatile u32 capacity;
    u32 minGrow, maxGrow;
    Allocator* allocator;
};
}
using namespace ServerRecords;

// @decomp va=0x140e7d6c0 symbol=GrowServerRecords_140E7D6C0 status=cleaned name=GrowServerRecords subsys=server_and_world
extern "C" DECOMP_NOINLINE void GrowServerRecords_140E7D6C0(List* list, u32 required)
{
    const u32 capacity = list->capacity;
    if (required <= capacity)
        return;

    Allocator* allocator = list->allocator;
    Record* data = static_cast<Record*>(allocator->allocate(allocator, sizeof(Record) * required, alignof(Record)));
    for (u32 i = 0; i < capacity; ++i)
        new (&data[i]) Record(list->data[i]);
    for (u32 i = capacity; i < required; ++i)
        new (&data[i]) Record();

    Record* old = list->data;
    allocator = list->allocator;
    if (old)
        allocator->free(allocator, old);
    list->data = data;
    list->capacity = required;
}
} // namespace src_m1

// --- Merged from zq2s_local_angles.cpp ---
namespace src_m2 {
namespace ScriptAngles
{
struct Vector { float x, y, z; Vector(float x, float y, float z) : x(x), y(y), z(z) {} };
struct QAngle { float x, y, z; };
struct Matrix { float row[3][4]; };
struct Entity { u8 pad[0x230]; u32 flags; u8 gap[0x1cc]; Matrix transform; };
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void MatrixInvert_14042B580(const Matrix&, Matrix&);
extern "C" void AngleMatrix_14042CFC0(const QAngle&, Matrix&);
extern "C" void MatrixAngles_14042AAA0(const Matrix&, QAngle&);
static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

}
using namespace ScriptAngles;

// @decomp va=0x140c45d70 symbol=WorldToLocalAngles_140C45D70 status=cleaned name=WorldToLocalAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector WorldToLocalAngles_140C45D70(Entity* entity, const Vector& angles)
{
    if (!entity)
    {
        Error_1408DDB70("No entity given\n");
        return angles;
    }
    struct Matrices { Matrix inverse, rotation; } matrices;
    if (byte(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    MatrixInvert_14042B580(entity->transform, matrices.inverse);
    QAngle local = { angles.x, angles.y, angles.z };
    AngleMatrix_14042CFC0(local, matrices.rotation);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 j = LoadRow(matrices.inverse.row[1]);
    __m128 i = LoadRow(matrices.inverse.row[0]);
    __m128 k = LoadRow(matrices.inverse.row[2]);
    __m128 a = LoadRow(matrices.rotation.row[0]);
    __m128 c = LoadRow(matrices.rotation.row[2]);
    __m128 b = LoadRow(matrices.rotation.row[1]);
    _mm_storeu_ps(matrices.rotation.row[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(matrices.rotation.row[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(matrices.rotation.row[2], MultiplyRow(k, a, b, c, mask));
    MatrixAngles_14042AAA0(matrices.rotation, local);
    Vector result = { local.x, local.y, local.z };
    return result;
}
} // namespace src_m2

// --- Merged from zq2s_melee_cone.cpp ---
namespace src_m3 {
namespace
{
using ScriptBinding::Value;
using ScriptBinding::VM;
using ScriptBinding::SQTypeTag;
struct Entity { void** methods; };
struct Player { byte pad[0x5f08]; byte* data; };
struct Weapon { byte pad[0x1a20]; float range, angle; };
struct Vector { float x, y, z; };
struct Hit
{
    Entity* entity;
    Vector position;
    int index;
    bool visible;
    Vector normal;
    int group;
};
struct Hits { Hit values[10]; s64 count; };
extern "C"
{
    extern SQTypeTag EntityTag_1423A29D0;
    // Keep the generic type-tag argument available to other bindings under LTCG.
    __declspec(dllexport) void* CastServerMeleeObject(VM* vm, const Value* object, SQTypeTag* tag)
    {
        return ScriptBinding::CastType(vm, object, tag);
    }
    extern u32 TypeOffset_1423880E0;
    extern int Type_142395008, Entity_142395048, Position_142394F98, Index_142394FB8;
    extern int Visible_142395028, Normal_142394FD8, Group_142394F78;
    void Warn_1408DDB70(const char*, ...);
    void Eye_140BE1970(Player*, Vector*, bool);
    void Aim_140BE0A20(Player*, Vector*);
    void AngleVectors_14042C150(Vector*, Vector*);
    void Find_140C4B000(Vector*, Vector*, float, float, Player**, int, u32, int, Player*, void*, Hits*);
    void Array_141062040(VM*, int);
    void Table_141063280(VM*, int);
    void PushEntity_140B38340(VM*, Entity*);
    void Field_1410633B0(VM*, int);
    void Vector_141061D30(VM*, Vector*);
    void Integer_141061C70(VM*, int);
    void Bool_141061CD0(VM*, bool);
    void Append_1410621F0(VM*, int);
}
}

static FORCEINLINE int Query(Player* player, Vector& eye, Vector& aim, float range, float angle, VM* vm)
{
    Player* ignore = player;
    Hits hits;
    hits.count = 0;
    Find_140C4B000(&eye, &aim, range, angle * 0.017453292f,
                   &ignore, 1, 0x46404033, 2, player, nullptr, &hits);
    Array_141062040(vm, 0);
    s64 count = hits.count;
    for (int i = 0; i < count; ++i)
    {
        Hit& hit = hits.values[i];
        Table_141063280(vm, Type_142395008);
        PushEntity_140B38340(vm, hit.entity);
        Field_1410633B0(vm, Entity_142395048);
        Vector_141061D30(vm, &hit.position);
        Field_1410633B0(vm, Position_142394F98);
        Integer_141061C70(vm, hit.index);
        Field_1410633B0(vm, Index_142394FB8);
        Bool_141061CD0(vm, hit.visible);
        Field_1410633B0(vm, Visible_142395028);
        Vector_141061D30(vm, &hit.normal);
        Field_1410633B0(vm, Normal_142394FD8);
        Integer_141061C70(vm, hit.group);
        Field_1410633B0(vm, Group_142394F78);
        Append_1410621F0(vm, -2);
    }
    return 1;
}

// @decomp va=0x140c4c730 symbol=FindMeleeTargets_140C4C730 status=cleaned name=PlayerMelee_FindVisibleEntitiesInCone subsys=server_and_world
extern "C" DECOMP_NOINLINE int FindMeleeTargets_140C4C730(VM* vm)
{
    const char* name = "PlayerMelee_FindVisibleEntitiesInCone";
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 3)
    {
        Warn_1408DDB70("%s: Expected two arguments (titanPlayer, meleeWeapon)", name);
        return -1;
    }
    union { Value arg; Vector aim; };
    arg = vm->args[1];
    Entity* entity = static_cast<Entity*>(ScriptBinding::CastType(vm, &arg, &EntityTag_1423A29D0));
    Player* player = reinterpret_cast<Player*>(entity);
    if (!player || !reinterpret_cast<bool (*)(Entity*)>(entity->methods[0x2e8 / 8])(entity))
    {
        Warn_1408DDB70("%s: titanPlayer parameter is not a player entity or null", name);
        return -1;
    }
    int type = *reinterpret_cast<int*>(player->data + TypeOffset_1423880E0);
    if (type != 1 && type != 3)
    {
        Warn_1408DDB70("%s: titanPlayer parameter is not a titan", name);
        return -1;
    }
    arg = vm->args[2];
    entity = static_cast<Entity*>(ScriptBinding::CastType(vm, &arg, &EntityTag_1423A29D0));
    Weapon* weapon = entity ? reinterpret_cast<Weapon* (*)(Entity*)>(entity->methods[0x250 / 8])(entity) : nullptr;
    if (!weapon)
    {
        Warn_1408DDB70("%s: meleeWeapon parameter is not a weapon or null", name);
        return -1;
    }
    Vector eye, angles;
    Eye_140BE1970(player, &eye, true);
    Aim_140BE0A20(player, &angles);
    AngleVectors_14042C150(&angles, &aim);
    return Query(player, eye, aim, weapon->range, weapon->angle, vm);
}
} // namespace src_m3

// --- Merged from zq2s_register_client_function.cpp ---
namespace src_m4 {
// Register the client script callback and validate the registration phase.

namespace
{
using namespace ScriptBinding;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int SQVM_RaiseError(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    const char* result = nullptr;
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
    }
    else
        result = arg.stringObject + 0x40;
    return result;
}

extern "C" int phase_1427B6928;
extern "C" u64 registered_1427B6930;
extern "C" bool ReadClientArgs(VM*, const char*, int, byte*, int*);
extern "C" int RegisterClient(const char*, bool, byte, byte*);

static DECOMP_NOINLINE bool ReadArguments_1408DE150(VM* vm, const char* name, int, int top, byte* args, int* count)
{
    return ReadClientArgs(vm, name, top, args, count);
}

static DECOMP_NOINLINE int RegisterFunction_140E41B30(void*, const char* name, bool required, byte count, byte* args)
{
    return RegisterClient(name, required, count, args);
}

extern "C" __declspec(dllexport) bool ReadClientArguments(VM* vm, const char* name, int top, byte* args, int* count)
{
    return ReadArguments_1408DE150(vm, name, 0, top, args, count);
}

extern "C" __declspec(dllexport) int RegisterClientCallback(const char* name, bool required, byte count, byte* args)
{
    return RegisterFunction_140E41B30(nullptr, name, required, count, args);
}
}

// Reuse the incoming context slot for the argument count.
union RegistrationContext
{
    void* context;
    int count;
};

// @decomp va=0x140e42340 symbol=RegisterClientFunction_140E42340 status=cleaned name=RegisterClientFunction subsys=server_and_world
extern "C" int RegisterClientFunction_140E42340(RegistrationContext context, VM* vm, bool required)
{
    const char* name = Name(vm, 1);
    if (phase_1427B6928 < 1)
    {
        DevWarning_8ddb70("Can't register '%s' - Haven't called BeginRegisteringFunctions().", name);
        return -1;
    }
    if (phase_1427B6928 > 2 && (required || phase_1427B6928 != 3))
    {
        DevWarning_8ddb70("Can't register '%s' - Already called BeginRegisteringFunctions().", name);
        return -1;
    }

    byte args[256];
    int& count = context.count;
    count = 0;
    if (!ReadArguments_1408DE150(vm, name, 0, vm->top - *reinterpret_cast<int*>(vm->pad + 0x54), args, &count))
        return -1;
    int result = RegisterFunction_140E41B30(nullptr, name, required, byte(count), args);
    if (result == 2)
    {
        DevWarning_8ddb70("Couldn't register '%s' - not enough room left in buffer", name);
        return -1;
    }
    if (result == 3)
    {
        DevWarning_8ddb70("Client function '%s' already registered.", name);
        return -1;
    }
    if (result == 1)
    {
        DevWarning_8ddb70("Client function '%s' name is too long.", name);
        return -1;
    }
    ++registered_1427B6930;
    return 0;
}
} // namespace src_m4

// --- Merged from zq2s_resource_event.cpp ---
namespace src_m5 {
// Handle settings, layout and animation resource events.

namespace ResourceEvents
{
struct Resource
{
    const char* name;
    byte pad[24];
    u32 sizeClass;
    byte gap[0x320 - 0x24];
    s64 index;
};

struct Field { byte pad[48]; Field* next; };
struct Cache { int offset, size; byte pad[8]; Cache* next; };
struct Runtime
{
    u64 key;
    Resource* layout;
    bool ready;
    int used;
    Field* fields;
    Cache* caches;
};
extern "C" Runtime layouts_14D4ED1F0[64];
extern "C" int sizes_14131FE48[];
extern "C" Resource* animations_14D4EBF50[128];
extern "C" void Settings_140FB3160(int, Resource*);
extern "C" void Animation_140CBE4F0(Resource*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void RegisterField_140FB2D00(Field*, int, Runtime*);
static DECOMP_NOINLINE void RegisterField(Field* f, int i, Runtime* data, void*, void*)
{
    RegisterField_140FB2D00(f, i, data);
}

extern "C" __declspec(dllexport) void RegisterResourceField(Field* f, int index, Runtime* data)
{
    RegisterField(f, index, data, nullptr, nullptr);
}

static FORCEINLINE Runtime* Find(u64 key)
{
    for (unsigned i = 0; i < 64; ++i)
    {
        unsigned slot = ((key & 63u) + u16(i)) & 63;
        Runtime* item = (Runtime*)((u64)layouts_14D4ED1F0 + slot*sizeof(Runtime));
        if (layouts_14D4ED1F0[slot].key == key)
            return item;
        if (!item->key)
            break;
    }
    return nullptr;
}

static FORCEINLINE Runtime* Insert(u64 key)
{
    for (unsigned i = 0; i < 64; ++i)
    {
        unsigned slot = ((key & 63u) + u16(i)) & 63;
        if (!layouts_14D4ED1F0[slot].key)
        {
            Runtime* item = &layouts_14D4ED1F0[slot];
            item->key = key;
            return item;
        }
    }
    Error_140464C60("Out of room for settings layout runtime data (increase size of s_settingsLayoutRuntimeData)");
    return nullptr;
}
}
using namespace ResourceEvents;

// @decomp va=0x140d5a250 symbol=OnResource_140D5A250 status=cleaned name=sub_140d5a250 subsys=server_and_world
extern "C" DECOMP_NOINLINE void OnResource_140D5A250(void*, int event, u32 tag, Resource* resource, void*, void*, u64 key)
{
    switch (tag)
    {
    case 0x616e6972:
        switch (event)
        {
        case 4:
            for (int i = 0; i < 128; ++i)
                if (animations_14D4EBF50[i] == resource)
                {
                    resource->index = i;
                    break;
                }
            break;
        case 8:
            if (resource == animations_14D4EBF50[int(resource->index)])
                animations_14D4EBF50[int(resource->index)] = nullptr;
            resource->index = 0xbc71b4;
            break;
        case 16:
            Animation_140CBE4F0(resource);
            break;
        }
        break;
    case 0x73746773:
        Settings_140FB3160(event, resource);
        break;
    case 0x73746c74:
        if (event == 4 || event == 16)
        {
            Runtime* item = Find(key);
            if (!item)
                item = Insert(key);
            item->used = 0;
            item->layout = resource;
            for (Field* f = item->fields; f; f = f->next)
                RegisterField(f, 0, item, nullptr, nullptr);
            for (Cache* c = item->caches; c; c = c->next)
            {
                int available = sizes_14131FE48[item->layout->sizeClass] - item->used;
                if (available < c->size)
                    Error_140464C60("Not enough extra data in settings blocks for \"%s\" cache struct; check SettingsBlockExtraDataSize", item->layout->name);
                c->offset = item->used - available;
                item->used += c->size;
            }
            item->ready = true;
        }
        break;
    }
}
} // namespace src_m5

// --- Merged from zq2s_script_die.cpp ---
namespace src_m6 {
namespace
{
using namespace ScriptBinding;

struct DamageInfo { byte data[128]; };
struct Entity
{
    struct Methods
    {
        void* pad[0x210 / 8];
        void (*Killed)(Entity*, const DamageInfo&);
        void* gap[(0x368 - 0x218) / 8];
        bool (*IsProjectile)(Entity*);
        void* tail[(0x7b8 - 0x370) / 8];
        void (*Changed)(Entity*, void*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0x230 - 0x5a];
    int flags;
    byte pad2[0x48c - 0x234];
    int health;
    byte pad3[9];
    byte lifeState;
    byte pad4[0x638 - 0x49a];
    bool spawned;
};

extern "C" SQTypeTag entityType_1423A29D0;
extern "C" const char* GetName_140B61E30(Entity*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void InitDamage_140C37840(DamageInfo*);
extern "C" void FillDamage_140D067E0(Entity*, int, Entity*, Entity*, Value*, DamageInfo*);

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<int*>(vm->pad + 0x54);
}

static FORCEINLINE Entity* GetEntity(VM* vm, int index, Value& copy)
{
    copy = vm->args[index];
    return static_cast<Entity*>(CastType(vm, &copy, &entityType_1423A29D0));
}
}

extern "C" __declspec(dllexport) void* KeepDieCast(VM* vm, const Value* value, const SQTypeTag* tag)
{
    return CastType(vm, value, tag);
}

// @decomp va=0x140d064a0 symbol=ScriptDie_140D064A0 status=cleaned name=ScriptDie subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptDie_140D064A0(Entity* self, VM* vm)
{
    if ((self->flags & 1) || self->lifeState)
    {
        Error_1408DDB70("Entity already dead. Tried to kill entity %s(%d)",
                       GetName_140B61E30(self), self->index != -1 ? self->index : 0);
        return -1;
    }
    if (!self->spawned)
    {
        Error_1408DDB70("Tried to kill entity %s(%d) which has not yet spawned",
                       GetName_140B61E30(self), self->index != -1 ? self->index : 0);
        return -1;
    }
    Value arg;
    Entity* attacker = Count(vm) >= 2 ? GetEntity(vm, 1, arg) : self;
    if (attacker && attacker->methods->IsProjectile(attacker))
    {
        Error_1408DDB70("Die: passing in projectile as attacker");
        return -1;
    }
    Entity* inflictor = Count(vm) >= 3 ? GetEntity(vm, 2, arg) : attacker;
    Value* extra;
    if (Count(vm) >= 4)
    {
        arg = vm->args[3];
        extra = &arg;
    }
    else
        extra = nullptr;
    int health = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->health));
    if (health)
    {
        self->methods->Changed(self, &self->health);
        self->health = 0;
    }
    DamageInfo info;
    InitDamage_140C37840(&info);
    FillDamage_140D067E0(self, health, attacker, inflictor, extra, &info);
    self->methods->Killed(self, info);
    return 0;
}
} // namespace src_m6

// --- Merged from zq2s_server_frame_cache.cpp ---
namespace src_m7 {
// Compare server frames, using cached data when either tick is available.

namespace ServerFrameCache
{
struct Slot { int tick; byte pad[32]; };
struct Cache
{
    bool enabled;
    byte pad[7];
    unsigned capacity;
    byte gap[20];
    Slot* data;

    FORCEINLINE Slot* Find(int client, int tick)
    {
        if (tick == -1)
            return nullptr;
        int index = capacity * client + unsigned(tick) % capacity;
        Slot& slot = data[index];
        return slot.tick == tick ? &slot : nullptr;
    }
};
struct Frame { byte pad[8]; int* tick; };
struct Globals { byte pad[0x80]; Cache* cache; };
struct Stats { float hit; float miss; byte gap[52]; };
struct History { byte pad[0x2da36f0]; Stats stats[1]; };
extern "C" Globals* globals_14D4EC368;
extern "C" History history_16073AE00;
extern "C" unsigned current_1634DE4C4;
extern "C" CRITICAL_SECTION lock_1634E13A8;
extern "C" u8 CompareCached(int, Frame*, Slot*, Frame*, Slot*, void*);
extern "C" u8 CompareUncached(int, Frame*, Frame*, void*);

static DECOMP_NOINLINE u8 Cached_140D5C990(void*, int client, Frame* a, Slot* first, Frame* b, Slot* second, void* out)
{
    return CompareCached(client, a, first, b, second, out);
}

static DECOMP_NOINLINE u8 Uncached_140D5C710(void*, int client, Frame* a, Frame* b, void* out)
{
    return CompareUncached(client, a, b, out);
}

extern "C" __declspec(dllexport) bool CompareWithSlots(int client, Frame* a, Slot* first, Frame* b, Slot* second, void* out)
{
    return Cached_140D5C990(nullptr, client, a, first, b, second, out);
}

extern "C" __declspec(dllexport) bool CompareWithoutSlots(int client, Frame* a, Frame* b, void* out)
{
    return Uncached_140D5C710(nullptr, client, a, b, out);
}
}
using namespace ServerFrameCache;

// @decomp va=0x140d5d220 symbol=CompareFrames_140D5D220 status=cleaned name=CServerGameEnts::CompareFrames subsys=server_and_world
extern "C" u8 CompareFrames_140D5D220(void*, int client, Frame* a, Frame* b, void* out)
{
    u8 result;
    Cache* cache = globals_14D4EC368->cache;
    if (cache->enabled)
    {
        Slot* second = cache->Find(client, *b->tick);
        Slot* first = cache->Find(client, *a->tick);
        if (second || first)
        {
            EnterCriticalSection(&lock_1634E13A8);
            history_16073AE00.stats[current_1634DE4C4].hit += 1.0f;
            LeaveCriticalSection(&lock_1634E13A8);
            result = Cached_140D5C990(nullptr, client, a, first, b, second, out);
            if (result)
                goto success;
            goto done;
        }
    }
    EnterCriticalSection(&lock_1634E13A8);
    history_16073AE00.stats[current_1634DE4C4].miss += 1.0f;
    LeaveCriticalSection(&lock_1634E13A8);
    result = Uncached_140D5C710(nullptr, client, a, b, out);
    if (result)
    {
success:
        result = 1;
    }
done:
    return result;
}
} // namespace src_m7
