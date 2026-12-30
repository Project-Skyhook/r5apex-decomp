// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>
#include "tier1/utl_tree_ops.h"

// --- Merged from zqsparticles_client_stats.cpp ---
namespace src_m0 {
namespace
{
struct Object
{
    unsigned type, pad;
    union { int integer; float number; u64 raw; };

    FORCEINLINE int AsInt() const
    {
        return type == 0x5000002 ? integer : int(number);
    }
};
struct Shared
{
    byte pad[0x4428];
    void* handler;
    byte pad2[8];
    int error;
};
struct VM
{
    byte pad[0x58];
    Object* args;
    Shared* shared;
};
extern "C" bool CSquirrelVM_PopPendingError(void*, VM*);

struct Client
{
    byte pad[0xc64];
    int score;
    byte reserved[0xc90 - 0xc68];
    int value1, value2;
    u64 samples[50];
    u64 count;

    FORCEINLINE float Average() const
    {
        if (!count)
            return 0.0f;
        u64 sum = 0;
        for (unsigned i = 0; i < count; ++i)
            sum += samples[i];
        return float(sum) / float(count);
    }
};
struct Config
{
    byte reserved[0x6c];
    int enabled;
};
struct Engine
{
    struct Methods
    {
        void* pad[164];
        size_t (*GetCount)(Engine*);
        void* reserved[6];
        void (*Submit)(Engine*, int*, int*, int*, float*, int);
        void* other[42];
        void (*Finish)(Engine*, int, ...);
    }* methods;
};
extern "C" Config* g_Config_14236EA68;
extern "C" bool g_Pending_142364EB8;
extern "C" Client** g_Clients_165C56460;
extern "C" int g_ClientCount_165C56478;
extern "C" Engine* g_Engine_14D4EC388;
}

static FORCEINLINE void SubmitScores(int* scores, int* values1, int* values2, float* averages)
{
    g_Pending_142364EB8 = false;
    if (g_Config_14236EA68->enabled)
    {
        int total = 0;
        for (int i = 0; i < g_ClientCount_165C56478; ++i)
        {
            Client* client = i >= 0 && i < g_ClientCount_165C56478 ? g_Clients_165C56460[i] : nullptr;
            scores[i] = client->score;
            total += scores[i];
            values1[i] = client->value1;
            values2[i] = client->value2;
            averages[i] = client->Average();
        }
        size_t count = g_Engine_14D4EC388->methods->GetCount(g_Engine_14D4EC388);
        if (total || count <= 1)
            g_Engine_14D4EC388->methods->Submit(g_Engine_14D4EC388, scores, values1, values2, averages, g_ClientCount_165C56478);
    }
}

// @decomp va=0x140bb5400 symbol=SubmitStats_140BB5400 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void SubmitStats_140BB5400(int result)
{
    int scores[128], values1[128], values2[128];
    float averages[128];
    SubmitScores(scores, values1, values2, averages);
    Engine* engine = g_Engine_14D4EC388;
    engine->methods->Finish(engine, result);
}

static FORCEINLINE void SubmitStats(int result)
{
    int scores[128], values1[128], values2[128];
    float averages[128];
    SubmitScores(scores, values1, values2, averages);
    Engine* engine = g_Engine_14D4EC388;
    auto* methods = engine->methods;
    // This call leaves the method table in R8. Its use by the callee is unconfirmed.
    const auto address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(methods)));
    reinterpret_cast<Engine::Methods*>(address)->Finish(engine, result, methods);
}

// @decomp va=0x140bc6500 symbol=SubmitClientStats_140BC6500 status=cleaned name=sub_140bc6500 subsys=particles
extern "C" DECOMP_NOINLINE int SubmitClientStats_140BC6500(VM* vm)
{
    SubmitStats(vm->args[1].AsInt());
    if (!vm->shared->error)
        return 0;
    CSquirrelVM_PopPendingError(vm->shared->handler, vm);
    return -1;
}
} // namespace src_m0

// --- Merged from zqsparticles_connected_objects.cpp ---
namespace src_m1 {
namespace
{
struct Event
{
    byte pad[0x40];
    unsigned flags;
};
struct Object
{
    byte pad[0x70];
    Event* event;
    byte pad78[0x24];
    unsigned revision;
};
struct Link
{
    unsigned short first, second;
    unsigned short firstNext, secondNext;
};
struct Entry
{
    unsigned short index;
    Link* link;
};
struct ActiveObjects
{
    byte pad[0x3e818];
    int count;
};
extern "C" ActiveObjects* g_ActiveObjects_14172BFB0;
extern "C" void DispatchEvent_140F6E6D0(Event*);

template<class T>
static FORCEINLINE T& At(ActiveObjects* active, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(active) + offset);
}
}

// @decomp va=0x140f6b370 symbol=DispatchConnectedObjects_140F6B370 status=cleaned name=DispatchConnectedObjects subsys=particles
extern "C" DECOMP_NOINLINE void DispatchConnectedObjects_140F6B370(void*, int first)
{
    auto* active = g_ActiveObjects_14172BFB0;
    if (first < 0)
        return;
    auto* current = static_cast<Entry*>(_alloca(active->count * sizeof(Entry)));
    Entry next;
    next.index = static_cast<unsigned short>(first);
    next.link = nullptr;
    *current = next;
    auto* rawObjects = &At<uintptr_t>(active, 0x3f020);
    auto* object = reinterpret_cast<Object*>(rawObjects[first] & ~uintptr_t(1));
    const unsigned revision = At<unsigned>(active, 0x71e68);
    if (object->revision != revision)
    {
        object->revision = revision;
        Event* event = object->event;
        if (event && !(event->flags & 0x20) && !(static_cast<byte>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(~(event->flags >> 2)))) & 1))
            DispatchEvent_140F6E6D0(event);
    }
    ptrdiff_t depth = 0;
    do
    {
        Link* link = current->link;
        const auto index = current->index;
        unsigned short nextLink;
        if (!link)
            nextLink = At<unsigned short>(active, 0x435ac + index * sizeof(unsigned short));
        else if (index == link->first)
            nextLink = link->firstNext;
        else
            nextLink = link->secondNext;
        link = !nextLink ? nullptr : reinterpret_cast<Link*>((nextLink * sizeof(Link) + 0x41024) + reinterpret_cast<uintptr_t>(active));
        current->link = link;
        if (!link)
        {
            --depth;
            current = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(current) - sizeof(Entry));
            continue;
        }
        const unsigned short peer = index == link->first ? link->second : link->first;
        if (!(reinterpret_cast<const byte*>(&rawObjects[peer])[0] & 1))
            continue;
        object = reinterpret_cast<Object*>(rawObjects[peer] & ~uintptr_t(1));
        const unsigned peerRevision = At<unsigned>(active, 0x71e68);
        if (object->revision == peerRevision)
            continue;
        object->revision = peerRevision;
        Event* event = object->event;
        if (!event || (event->flags & 0x20))
            continue;
        if (!(static_cast<byte>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(~(event->flags >> 2)))) & 1))
            DispatchEvent_140F6E6D0(event);
        ++depth;
        ++current;
        next.index = peer;
        next.link = nullptr;
        *current = next;
    } while (depth >= 0);
}
} // namespace src_m1

// --- Merged from zqsparticles_create_physics.cpp ---
namespace src_m2 {
namespace
{
struct Model
{
    unsigned short encodedType;
};
struct Shape;
struct Object
{
    struct Methods
    {
        void* reserved[0x100 / 8];
        unsigned (*GetFlags)(Object*);
        void (*SetFlags)(Object*, unsigned);
    }* methods;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        Model* (*GetModel)(ModelInfo*, int);
        void* pad10[3];
        Model* (*GetCollisionModel)(ModelInfo*, int);
        void* pad30;
        Shape* (*GetShape)(ModelInfo*, int);
        void* pad40[4];
        int (*Classify)(ModelInfo*, Model*);
        void* pad68[17];
        unsigned (*GetPhysicsFlags)(ModelInfo*, int);
    }* methods;
};
struct SurfaceProperties
{
    struct Methods
    {
        void* reserved[3];
        int (*Lookup)(SurfaceProperties*, const char*);
    }* methods;
};
struct Registry
{
    struct Methods
    {
        void* reserved[3];
        void (*Add)(Registry*, Object*, int);
    }* methods;
};
struct Parameters
{
    byte pad[0x400];
    char surface[0x20c];
    int index;
    byte pad610[8];
    byte properties[0x40];
};

static_assert(sizeof(Parameters) == 0x658, "Physics parameter layout");

extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" SurfaceProperties* g_SurfaceProperties_14171F278;
extern "C" Registry g_PhysicsRegistry_142392EE8;
extern "C" bool LoadParameters_140BD5E70(Parameters*, void*, Model*, int);
extern "C" Object* PhysicsCreateObject_140F63D30(Shape*, int, int, const void*, const void*, void*);
}

// @decomp va=0x140bd60b0 symbol=CreatePhysics_140BD60B0 status=cleaned name=CreatePhysics subsys=particles
extern "C" DECOMP_NOINLINE Object* CreatePhysics_140BD60B0(void* entity, int modelIndex, const void* origin, const void* angles, Parameters* parameters)
{
    Model* model = g_ModelInfo_14D4EC360->methods->GetCollisionModel(g_ModelInfo_14D4EC360, modelIndex);
    if (!model || !(model->encodedType & 0x7fff))
        return nullptr;
    Shape* shape = g_ModelInfo_14D4EC360->methods->GetShape(g_ModelInfo_14D4EC360, modelIndex);
    if (!shape)
        return nullptr;
    int surface = -1;
    Parameters fallback;
    if (!parameters)
    {
        parameters = &fallback;
        if (!LoadParameters_140BD5E70(parameters, entity, model, surface))
            return nullptr;
    }
    if (parameters->surface[0])
        surface = g_SurfaceProperties_14171F278->methods->Lookup(g_SurfaceProperties_14171F278, parameters->surface);
    Object* object = PhysicsCreateObject_140F63D30(shape, parameters->index, surface, origin, angles, parameters->properties);
    if (object)
    {
        ModelInfo::Methods* methods = g_ModelInfo_14D4EC360->methods;
        Model* mainModel = methods->GetModel(g_ModelInfo_14D4EC360, modelIndex);
        if (methods->Classify(g_ModelInfo_14D4EC360, mainModel) == 1)
        {
            unsigned flags = g_ModelInfo_14D4EC360->methods->GetPhysicsFlags(g_ModelInfo_14D4EC360, modelIndex);
            if (static_cast<byte>(flags) & 0x30)
                flags |= 1;
            if (flags != object->methods->GetFlags(object) && flags)
                object->methods->SetFlags(object, flags);
        }
        g_PhysicsRegistry_142392EE8.methods->Add(&g_PhysicsRegistry_142392EE8, object, modelIndex);
    }
    return object;
}
} // namespace src_m2

// --- Merged from zqsparticles_damage_dispatch.cpp ---
namespace src_m3 {
// Sends a damage event to the script callback and entity output.

namespace
{
struct Damage
{
    byte pad[0x2c];
    unsigned source;
};
struct Entity
{
    byte pad[0x58];
    short index;
    byte pad2[0x218 - 0x5a];
    int damageTick;
    byte pad3[0x610 - 0x21c];
    void* damageOutput;
};
struct HandleEntry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Server
{
    byte pad[0x78];
    struct
    {
        byte pad[0x40];
        short dirty[1];
    }* entities;
};
struct ScriptArg
{
    void* handle;
    unsigned reserved;
    unsigned type;
};
struct ScriptInstance
{
    void* reserved;
    Damage* damage;
};
struct ScriptContext;

extern "C" ScriptContext* g_ScriptContext_14D4EA680;
extern "C" void* g_DamageCallback_1417291A8;
extern "C" byte g_DamageType_142348D70[];
extern "C" HandleEntry g_Entities_14241F1A8[];
extern "C" Server* g_Server_14D4EC368;
extern "C" void* MakeDamageScriptValue_141056680(ScriptContext*, const void*, ScriptInstance*, int);
extern "C" void* GetScriptEntity_140B5EB70(Entity*);
extern "C" void RunDamageCallback_141055BF0(ScriptContext*, void*, const ScriptArg*, int, void*, void*);
extern "C" void ReleaseDamageScriptValue_1410567B0(ScriptContext*, void*);
extern "C" void RunDamageOutput_141059C00(ScriptContext*, void*, int, void*, const ScriptArg*, void*, int);
}

// @decomp va=0x140bb4c90 symbol=DispatchScriptDamage_140BB4C90 status=cleaned name=DispatchScriptDamage subsys=particles
extern "C" DECOMP_NOINLINE void DispatchScriptDamage_140BB4C90(void*, Entity* entity, Damage* damage)
{
    alignas(16) struct
    {
        ScriptArg arg;
        ScriptInstance value;
        ScriptArg args[2];
    } storage;
    if (g_DamageCallback_1417291A8)
    {
        storage.value.damage = damage;
        storage.value.reserved = nullptr;
        void* handle = MakeDamageScriptValue_141056680(g_ScriptContext_14D4EA680, g_DamageType_142348D70, &storage.value, 0xa008000);
        void* scriptEntity = entity ? GetScriptEntity_140B5EB70(entity) : nullptr;
        storage.args[0].type = 0x230000;
        storage.args[1].type = 0x230000;
        storage.args[0].handle = scriptEntity;
        storage.args[1].handle = handle;
        RunDamageCallback_141055BF0(g_ScriptContext_14D4EA680, g_DamageCallback_1417291A8, storage.args, 2, nullptr, nullptr);
        ReleaseDamageScriptValue_1410567B0(g_ScriptContext_14D4EA680, handle);
    }

    storage.arg.type = 0;
    storage.arg.handle = nullptr;
    const unsigned source = damage->source;
    Entity* attacker;
    if (source != ~0u)
    {
        const auto& entry = g_Entities_14241F1A8[static_cast<u16>(source)];
        if (entry.serial == source >> 16)
            attacker = entry.entity;
        else
            attacker = nullptr;
    }
    else
        attacker = nullptr;
    auto* vm = g_ScriptContext_14D4EA680;
    if (vm && entity->damageOutput)
    {
        void* argument;
        void* output;
        if (attacker)
        {
            argument = GetScriptEntity_140B5EB70(attacker);
            output = entity->damageOutput;
            vm = g_ScriptContext_14D4EA680;
        }
        else
        {
            argument = nullptr;
            output = entity->damageOutput;
        }
        auto* arg = reinterpret_cast<float*>(&storage.arg);
        const __m128 data = _mm_loadu_ps(arg);
        _ReadWriteBarrier();
        *reinterpret_cast<__m128*>(arg) = data;
        RunDamageOutput_141059C00(vm, output, 0x13, argument, &storage.arg, nullptr, 0);
    }
    if (entity->damageTick != -1)
    {
        const short index = entity->index;
        if (index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->entities->dirty[index], 0x200);
        entity->damageTick = -1;
    }
}
} // namespace src_m3

// --- Merged from zqsparticles_find_debug_entry.cpp ---
namespace src_m4 {
namespace
{
struct String
{
    union
    {
        char buffer[16];
        char* external;
    };
    size_t size, capacity;

    FORCEINLINE const char* Data() const { return capacity < 16 ? buffer : external; }
};
struct Key
{
    int id;
    int scratch;
    String name;
    String value;
};
struct Node
{
    Node* left;
    Node* parent;
    Node* right;
    byte color, nil;
    Key entry;
};
struct Debugger { byte pad[0xa48]; Node* head; };
extern "C" void Assign_1401E1300(String*, const char*, size_t);
extern "C" void Release_1401E12A0(String*);
extern "C" bool Process_140B259D0(Debugger*, void*, const char*);
extern "C" const char g_Empty_141324120[];
extern "C" const __m128i g_StringInit_1415BCB10;
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}


}

// @decomp va=0x140b25830 symbol=FindDebugEntry_140B25830 status=cleaned name=FindDebugEntry subsys=particles
extern "C" DECOMP_NOINLINE bool FindDebugEntry_140B25830(Debugger* debugger, void* vm, int id, const char* name)
{
    Key key;
    key.id = id;
    key.scratch = id;
    key.name.size = 0;
    key.name.capacity = 15;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.value.size), g_StringInit_1415BCB10);
    key.name.buffer[0] = 0;
    key.value.buffer[0] = 0;
    size_t length = strlen(name);
    Assign_1401E1300(&key.name, name, length);

    Node* found = debugger->head;
    Node* current = found->parent;
    u64 address;
    _addcarry_u64(0, u64(found), 0, &address);
    Node* head = reinterpret_cast<Node*>(address);
    while (!current->nil)
    {
        if (current->entry.id < key.id ||
            (current->entry.id == key.id && Compare_140466D30(current->entry.name.Data(), key.name.Data()) < 0))
            current = current->right;
        else
        {
            found = current;
            current = current->left;
        }
    }
    head = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(head))));
    if (found == head || key.id < found->entry.id ||
        (key.id == found->entry.id && Compare_140466D30(key.name.Data(), found->entry.name.Data()) < 0))
        found = head;
    Release_1401E12A0(&key.value);
    Release_1401E12A0(&key.name);
    if (found == debugger->head)
        return false;
    if (found->entry.value.size)
    {
        const auto* value = &found->entry.value;
        size_t capacity = _mm_cvtsi128_si64(_mm_cvtsi64_si128(value->capacity));
        const auto* data = capacity < 16 ? value->buffer : value->external;
        if (*reinterpret_cast<const volatile byte*>(data) != static_cast<byte>(*g_Empty_141324120))
            return Process_140B259D0(debugger, vm, capacity < 16 ? value->buffer : value->external);
    }
    return true;
}
} // namespace src_m4

// --- Merged from zqsparticles_particle_control_target.cpp ---
namespace src_m5 {
namespace
{
struct Vector { float x, y, z; };
#pragma pack(push, 4)
struct Position { u64 xy; u32 z; };
#pragma pack(pop)
struct Target { byte pad[8]; unsigned handle; };
struct ParticleSystem
{
    struct Methods
    {
        void* reserved[0xf8 / 8];
        void (*Attach)(ParticleSystem*, Target*, int);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad5a[0x78 - 0x5a];
    const char* classname;
    byte pad80[0xb60 - 0x80];
    Position positions[5];
    unsigned handles[5];
    int states[5];
    bool pending[5];
    byte padbc9[3];
    int attached;
};
struct Globals
{
    byte pad[0x78];
    struct State
    {
        byte pad[0x40];
        short dirty[65536];
    }* state;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" const Vector g_ZeroOrigin_167215060;
extern "C" const Vector g_ZeroAngles_167215070;
extern "C" void SetOrigin_140D02110(ParticleSystem*, const Vector*);
extern "C" void SetAngles_140D02300(ParticleSystem*, const Vector*);
extern "C" void Report_1408DDB70(const char*, ...);

static FORCEINLINE void MarkChanged(ParticleSystem* self, short flag)
{
    const short index = static_cast<short>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u16>(self->index))));
    if (index != -1)
        _InterlockedOr16(&g_Globals_14D4EC368->state->dirty[index], flag);
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    const auto* a = reinterpret_cast<const byte*>(left);
    const auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}
}

// @decomp va=0x140b82bf0 symbol=SetParticleControlTarget_140B82BF0 status=cleaned name=SetParticleControlTarget subsys=particles
extern "C" DECOMP_NOINLINE void SetParticleControlTarget_140B82BF0(ParticleSystem* self, int slot, Target* target)
{
    if (!self || Compare_140466D30(self->classname ? self->classname : "", "info_particle_system"))
    {
        Report_1408DDB70("Entity is not a particle system");
        return;
    }

    const ptrdiff_t index = slot;
    if (!index)
    {
        if (self->attached != 1)
        {
            MarkChanged(self, 0x200);
            self->attached = 1;
        }
        self->methods->Attach(self, target, -1);
        SetOrigin_140D02110(self, &g_ZeroOrigin_167215060);
        SetAngles_140D02300(self, &g_ZeroAngles_167215070);
        return;
    }
    if (static_cast<unsigned>(index - 1) <= 4)
    {
        MarkChanged(self, 0x200);
        const auto positionIndex = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index - 1));
        self->positions[positionIndex].xy = 0;
        self->positions[positionIndex].z = 0;
        MarkChanged(self, 0x200);
        self->handles[index - 1] = target ? target->handle : ~0u;
        MarkChanged(self, 0x200);
        self->states[index - 1] = 1;
        MarkChanged(self, 0x200);
        self->pending[index - 1] = false;
    }
    else
        Report_1408DDB70("Cannot set control point %d (max %d)", slot, 6);
}
} // namespace src_m5

// --- Merged from zqsparticles_path_buffers.cpp ---
namespace src_m6 {
// Clears reusable path buffers or allocates storage for the requested capacity.

namespace
{
struct BucketCache
{
    void* reserved;
    u16* indices;
    void* aux;
    int capacity, indexCount, used;
};
struct Buffer
{
    void* entries;
    int capacity, used;
};
struct Context
{
    byte pad[0x48];
    BucketCache* regular;
    BucketCache* large;
    Buffer* buffer;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* reserved2[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearCache_140F451F0(BucketCache*);
extern "C" BucketCache* InitCache_140F4D5A0(void*, int, unsigned);
extern "C" void ClearBuffer_140F452A0(Buffer*);
extern "C" void* SetMemory_14119FFD0(void*, int, size_t);

template<class T>
static FORCEINLINE T* CopyPointer(T* pointer)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pointer))));
}

static FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator;
}

static FORCEINLINE void Free(void* pointer)
{
    auto* allocator = GetAllocator();
    allocator->methods->Free(allocator, pointer);
}

static FORCEINLINE void* Alloc(size_t size)
{
    auto* allocator = GetAllocator();
    return allocator->methods->Alloc(allocator, size);
}

static FORCEINLINE void ResetCache(BucketCache* cache)
{
    SetMemory_14119FFD0(cache->indices, 0xff, static_cast<size_t>(cache->indexCount) * sizeof(u16));
    cache->used = 0;
}

static FORCEINLINE unsigned CacheIndexCount(int capacity)
{
    unsigned count = capacity / 4 - 1;
    count |= count >> 1;
    count |= count >> 2;
    count |= count >> 4;
    count |= count >> 8;
    count |= count >> 16;
    return count + 1;
}
}

// @decomp va=0x140f452f0 symbol=PreparePathBuffers_140F452F0 status=cleaned name=PreparePathBuffers subsys=particles
extern "C" DECOMP_NOINLINE unsigned PreparePathBuffers_140F452F0(Context* self, int capacity)
{
    auto* large = self->large;
    if (large && large->capacity >= capacity)
        ResetCache(large);
    else
    {
        if (CopyPointer(large))
        {
            ClearCache_140F451F0(large);
            if (self->large)
                Free(self->large);
            self->large = nullptr;
        }
        void* memory = Alloc(sizeof(BucketCache));
        auto* created = InitCache_140F4D5A0(memory, capacity, CacheIndexCount(capacity));
        self->large = created;
        if (!created)
            return 0x80000004;
    }

    auto* regular = self->regular;
    if (!regular)
    {
        regular = InitCache_140F4D5A0(Alloc(sizeof(BucketCache)), 64, 32);
        self->regular = regular;
        if (!regular)
            return 0x80000004;
    }
    else
        ResetCache(regular);

    auto* buffer = self->buffer;
    if (buffer && buffer->capacity >= capacity)
        buffer->used = 0;
    else
    {
        if (CopyPointer(buffer))
        {
            ClearBuffer_140F452A0(buffer);
            if (self->buffer)
                Free(self->buffer);
            self->buffer = nullptr;
        }
        buffer = static_cast<Buffer*>(Alloc(sizeof(Buffer)));
        buffer->capacity = capacity;
        const auto bytes = static_cast<s32>(static_cast<u32>(capacity) * 8u + 8u);
        buffer->entries = nullptr;
        buffer->used = 0;
        buffer->entries = Alloc(static_cast<size_t>(bytes));
        self->buffer = buffer;
    }
    return 0x40000000;
}
} // namespace src_m6

// --- Merged from zqsparticles_path_mesh.cpp ---
namespace src_m7 {
namespace
{
struct PathParameters
{
    float origin[3];
    float tileWidth, tileHeight;
    int maxTiles, maxPolys;
    unsigned visibilityCount;
    int reserved, visibilitySets, flags;
};
struct Tile
{
    int salt;
    byte pad[0x70 - 4];
    Tile* next;
    byte tail[8];
};
struct Mesh
{
    Tile** lookup;
    Tile* free;
    Tile* tiles;
    void** visibility;
    byte pad[0x10];
    PathParameters params;
    float origin[3];
    float tileWidth, tileHeight;
    int reserved;
    int maxTiles;
    unsigned lookupSize, lookupMask, saltBits, tileBits, polygonBits;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* SetMemory_14119FFD0(void*, int, size_t);

static FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator;
}

static FORCEINLINE void* Alloc(size_t size)
{
    auto* allocator = GetAllocator();
    return allocator->methods->Alloc(allocator, size);
}

static FORCEINLINE unsigned NextPowerOfTwo(unsigned size)
{
    unsigned bits = size - 1;
    bits |= bits >> 1;
    bits |= bits >> 2;
    bits |= bits >> 4;
    bits |= bits >> 8;
    bits |= bits >> 16;
    return bits + 1;
}

static FORCEINLINE unsigned Log2(unsigned value)
{
    unsigned shift = value > 0xffff ? 16 : 0;
    value >>= shift;
    unsigned result = shift;
    shift = value > 0xff ? 8 : 0;
    value >>= shift;
    result |= shift;
    shift = value > 0xf ? 4 : 0;
    value >>= shift;
    result |= shift;
    shift = value > 3 ? 2 : 0;
    value >>= shift;
    unsigned low;
    _addcarry_u32(0, (value >> 1) | shift, 0, &low);
    return low | result;
}
}

// @decomp va=0x140f445a0 symbol=InitPathMesh_140F445A0 status=cleaned name=InitPathMesh subsys=particles
extern "C" DECOMP_NOINLINE unsigned InitPathMesh_140F445A0(Mesh* mesh, const PathParameters* params)
{
    mesh->params = *params;
    mesh->origin[0] = params->origin[0];
    mesh->origin[1] = params->origin[1];
    mesh->origin[2] = params->origin[2];
    mesh->tileWidth = params->tileWidth;
    mesh->tileHeight = params->tileHeight;
    const int maxTiles = params->maxTiles;
    mesh->maxTiles = maxTiles;
    const int lookupCapacity = params->maxTiles;
    unsigned lookupSize = _mm_cvtsi128_si32(_mm_cvtsi32_si128(NextPowerOfTwo(lookupCapacity / 4)));
    mesh->lookupSize = lookupSize;
    if (!lookupSize)
    {
        mesh->lookupSize = 1;
        lookupSize = mesh->lookupSize;
    }
    mesh->lookupMask = lookupSize - 1;
    const s32 tileBytes = static_cast<u32>(maxTiles) * 128u;
    mesh->tiles = static_cast<Tile*>(Alloc(tileBytes));
    if (!mesh->tiles)
        return 0x80000004;
    const s32 lookupBytes = mesh->lookupSize * 8u;
    mesh->lookup = static_cast<Tile**>(Alloc(lookupBytes));
    if (!mesh->lookup)
        return 0x80000004;
    SetMemory_14119FFD0(mesh->tiles, 0, sizeof(Tile) * mesh->maxTiles);
    SetMemory_14119FFD0(mesh->lookup, 0, sizeof(Tile*) * static_cast<s32>(mesh->lookupSize));

    const int sets = params->visibilitySets;
    if (sets)
    {
        const s32 bytes = static_cast<s32>(static_cast<u32>(sets) * sizeof(void*));
        auto* visibility = static_cast<void**>(Alloc(bytes));
        mesh->visibility = visibility;
        if (visibility)
            SetMemory_14119FFD0(visibility, 0, bytes);
        const unsigned cells = mesh->params.visibilityCount;
        mesh->params.visibilitySets = sets;
        mesh->params.reserved = ((cells + 31) >> 5) * cells * sizeof(unsigned);
        if (!mesh->visibility)
            return 0x80000004;
    }

    mesh->free = nullptr;
    for (int i = mesh->maxTiles - 1; i >= 0; --i)
    {
        mesh->tiles[i].salt = 1;
        mesh->tiles[i].next = mesh->free;
        u64 offset;
        _addcarry_u64(0, sizeof(Tile) * static_cast<u64>(i), 0, &offset);
        mesh->free = reinterpret_cast<Tile*>(reinterpret_cast<u64>(mesh->tiles) + offset);
    }
    const unsigned tileBits = Log2(NextPowerOfTwo(params->maxTiles));
    mesh->tileBits = tileBits;
    const unsigned polygonBits = Log2(NextPowerOfTwo(params->maxPolys));
    mesh->polygonBits = polygonBits;
    mesh->saltBits = 32 - tileBits - polygonBits;
    return 0x40000000;
}
} // namespace src_m7

// --- Merged from zqsparticles_precache_effects.cpp ---
namespace src_m8 {
// Registers effect names and runs script and system precache callbacks.

namespace
{
struct StringTable
{
    struct
    {
        void* pad[8];
        int (*AddString)(StringTable*, bool, const char*, int, const void*);
    }* methods;

    FORCEINLINE void AddString(const char* name)
    {
        methods->AddString(this, true, name, -1, nullptr);
    }
};
struct Globals
{
    byte pad[0x70];
    int mode;
};
struct System
{
    struct
    {
        void* pad[24];
        void (*Precache)(System*);
    }* methods;
};
struct VM;

extern "C" StringTable* g_EffectDispatch_14D4ECBF8;
extern "C" VM* g_ScriptVM_14D4EA680;
extern "C" Globals* g_ServerGlobals_14D4EC368;
extern "C" void* g_PrecacheCallback_141729368;
extern "C" System** g_Systems_165C56460;
extern "C" int g_SystemCount_165C56478;
extern "C" void RunPrecacheCallback_141055BF0(VM*, void*, void*, int, void*, void*);
}

// @decomp va=0x140bb3b90 symbol=PrecacheEffectDispatch_140BB3B90 status=cleaned name=PrecacheEffectDispatch subsys=particles
extern "C" DECOMP_NOINLINE void PrecacheEffectDispatch_140BB3B90()
{
    g_EffectDispatch_14D4ECBF8->AddString("ParticleEffect");
    g_EffectDispatch_14D4ECBF8->AddString("ParticleEffectStop");
    g_EffectDispatch_14D4ECBF8->AddString("Impact");
    g_EffectDispatch_14D4ECBF8->AddString("MissileImpact");
    g_EffectDispatch_14D4ECBF8->AddString("MissileAirBurst");
    g_EffectDispatch_14D4ECBF8->AddString("RagdollImpact");
    g_EffectDispatch_14D4ECBF8->AddString("SplashImpact");
    g_EffectDispatch_14D4ECBF8->AddString("ExplodeImpact");
    g_EffectDispatch_14D4ECBF8->AddString("watersplash");
    g_EffectDispatch_14D4ECBF8->AddString("waterripple");
    g_EffectDispatch_14D4ECBF8->AddString("bloodimpact");
    g_EffectDispatch_14D4ECBF8->AddString("PlayWeaponParticleEffect");
    g_EffectDispatch_14D4ECBF8->AddString("StopWeaponParticleEffect");
    g_EffectDispatch_14D4ECBF8->AddString("GameMovementImpactEvent");

    auto* vm = g_ScriptVM_14D4EA680;
    if (!vm)
        return;
    if (g_ServerGlobals_14D4EC368->mode != 1 && g_PrecacheCallback_141729368)
        RunPrecacheCallback_141055BF0(vm, g_PrecacheCallback_141729368, nullptr, 0, nullptr, nullptr);
    for (int i = 0; i < g_SystemCount_165C56478; ++i)
    {
        auto* system = (i >= 0 && i < g_SystemCount_165C56478) ? g_Systems_165C56460[i] : nullptr;
        system->methods->Precache(system);
    }
}
} // namespace src_m8

// --- Merged from zqsparticles_register_physics_object.cpp ---
namespace src_m9 {
namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 40>;
using Node = UtlTree::RBNode<u16, 40>;
struct Vector { float x, y, z; };
struct Payload
{
    void* object;
    Vector first, second;
};
struct Handler
{
    byte pad[0xd0];
    Tree objects;
};
extern "C" Node* TreeLinks_140C8F4E0(Tree*, u16);
extern "C" u16 NewTreeNode_140C8F300(Tree*);
extern "C" void Tree_InsertRebalanceShort_140C90F00(Tree*, u16);
constexpr u16 Invalid = 0xffff;
}

// @decomp va=0x140bd5020 symbol=RegisterPhysicsObject_140BD5020 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void RegisterPhysicsObject_140BD5020(Handler* self, const Vector* first, const Vector* second, void* object)
{
    if (!object)
        return;
    Tree* tree = &self->objects;
    Payload key;
    key.object = object;
    u16 index = tree->m_Root;
    while (index != Invalid)
    {
        if (tree->m_LessFunc(&key, tree->m_pElements[index].m_pad))
            index = TreeLinks_140C8F4E0(tree, index)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[index].m_pad, &key))
            index = TreeLinks_140C8F4E0(tree, index)->m_Right;
        else
            break;
    }
    if (index != Invalid)
        return;

    key.first.x = first->x;
    key.first.y = first->y;
    key.first.z = first->z;
    key.second.x = second->x;
    key.second.y = second->y;
    key.second.z = second->z;
    key.object = object;

    bool left = false;
    u16 parent = Invalid;
    index = tree->m_Root;
    while (index != Invalid)
    {
        parent = index;
        left = tree->m_LessFunc(&key, tree->m_pElements[index].m_pad);
        auto* links = TreeLinks_140C8F4E0(tree, index);
        if (left)
        {
            index = links->m_Left;
            left = true;
        }
        else
        {
            index = links->m_Right;
            left = false;
        }
    }
    index = NewTreeNode_140C8F300(tree);
    auto* node = &tree->m_pElements[index];
    node->m_Parent = parent;
    node->m_Left = Invalid;
    node->m_Right = Invalid;
    node->m_Tag = 0;
    if (parent != Invalid)
    {
        if (left)
            tree->m_pElements[parent].m_Left = index;
        else
            tree->m_pElements[parent].m_Right = index;
    }
    else
        tree->m_Root = index;
    Tree_InsertRebalanceShort_140C90F00(tree, index);
    auto* target = reinterpret_cast<Payload*>(tree->m_pElements[index].m_pad);
    ++tree->m_NumElements;
    target->object = key.object;
    _mm_storeu_ps(&target->first.x, _mm_loadu_ps(&key.first.x));
    _mm_store_sd(reinterpret_cast<double*>(&target->second.y), _mm_load_sd(reinterpret_cast<const double*>(&key.second.y)));
}
} // namespace src_m9

// --- Merged from zqsparticles_script_record.cpp ---
namespace src_m10 {
// Copies script values into a record and releases the previous values.

namespace
{
struct RefObject
{
    struct
    {
        void* reserved;
        void (*Release)(RefObject*);
    }* methods;
    int refs;
    void* weakRef;
    int context;
};
struct Value
{
    u32 type;
    u32 flags;
    RefObject* object;
};
struct State;
struct Collectable : RefObject
{
    void* reserved;
    Collectable* next;
    Collectable* previous;
    State* state;
};
struct Array : Collectable
{
    byte pad[8];
    Value* values;
    int count;
};
struct Record : Collectable
{
    int count;
    Value values[1];
};
struct State
{
    byte pad[0x4004];
    bool busy;
    byte pad2[0x4098 - 0x4005];
    bool pending;
    byte pad3[7];
    Value source, record;
    byte pad4[0x4288 - 0x40c0];
    Collectable* head;
    byte pad5[0x4430 - 0x4290];
    int context;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void* g_RecordMethods_1414D61B8[];

static FORCEINLINE void Release(RefObject* value)
{
    auto& refs = *reinterpret_cast<u32*>(&value->refs);
    _addcarry_u32(0, refs, ~0u, &refs);
    if (!refs)
        value->methods->Release(value);
}

static FORCEINLINE void InitRecordFields(Record* record, int context)
{
    record->refs = 0;
    _ReadWriteBarrier();
    record->weakRef = nullptr;
    record->context = context;
}

}

// @decomp va=0x140b34ff0 symbol=FinalizeScriptRecord_140B34FF0 status=cleaned name=FinalizeScriptRecord subsys=particles
extern "C" DECOMP_NOINLINE void FinalizeScriptRecord_140B34FF0(State* self)
{
    if (self->busy)
        return;

    const Value source = self->source;
    auto* array = static_cast<Array*>(source.object);
    self->pending = true;
    const unsigned refFlag = source.type & 0x8000000;
    if (refFlag)
        ++array->refs;

    const int count = array->count;
    const unsigned allocationSize = (static_cast<unsigned>(count) + 9u) * 16u;
    auto* counter = &g_ContextBytes_14D4F3900[self->context];
    _ReadWriteBarrier();
    *counter += allocationSize;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* record = static_cast<Record*>(allocator->methods->Alloc(allocator, allocationSize));

    const int context = self->context;
    g_ScriptBytes_14D4F38F8 += allocationSize;

    auto* methods = reinterpret_cast<decltype(record->methods)>(g_RecordMethods_1414D61B8);
    InitRecordFields(record, context);
    record->methods = methods;
    record->next = nullptr;
    record->previous = nullptr;
    record->state = self;
    record->next = self->head;
    if (self->head)
        self->head->previous = record;
    self->head = record;
    record->count = count;
    for (int i = 0; i < record->count; ++i)
    {
        Value& value = record->values[i];
        value = array->values[static_cast<unsigned>(i)];
        if (value.type & 0x8000000)
            ++value.object->refs;
    }
    if (refFlag)
        Release(array);

    const Value value = {0x8200000, 0, record};
    record->refs += 2;
    if (self->record.type & 0x8000000)
    {
        auto* oldValue = self->record.object;
        self->record = value;
        Release(oldValue);
    }
    else
        self->record = value;
    Release(record);

    const u32 oldType = self->source.type;
    self->source.type = 0x1000001;
    self->source.flags = 0;
    u32 oldRefFlag;
    _addcarry_u32(0, oldType & 0x8000000, 0, &oldRefFlag);
    if (oldRefFlag)
    {
        auto* oldSource = self->source.object;
        self->source.object = nullptr;
        Release(oldSource);
    }
    else
        self->source.object = nullptr;
}
} // namespace src_m10

// --- Merged from zqsparticles_status.cpp ---
namespace src_m11 {
// Player state and linked entity checks.

namespace
{
struct Status
{
    byte pad[0xdc0];
    bool active;
};
struct Entity
{
    byte pad[0x308];
    byte moveType;
    byte pad2[0x16c0 - 0x309];
    u32 owner;
    byte pad3[8];
    u32 observer;
    u32 target;
    byte pad4[0x5c90 - 0x16d4];
    bool forced;
    byte pad5[0x5f08 - 0x5c91];
    byte* state;
    byte pad6[0x6338 - 0x5f10];
    u32 firstStatus, secondStatus;
    byte pad7[0x6640 - 0x6340];
    float progress;
    byte pad8[0x6699 - 0x6644];
    bool blocked;
    byte pad9[0x67b8 - 0x669a];
    bool occupied;
};
struct HandleEntry
{
    void* object;
    u32 serial;
    byte pad[36];
};
struct Setting
{
    byte pad[0x6c];
    int value;
};

extern "C" HandleEntry g_Entities_14241F1A8[];
extern "C" Setting* g_Setting_1422E9E28;
extern "C" u32 g_StateFlagA_142387020;
extern "C" u32 g_StateFlagB_142386430;
extern "C" bool IsBlocked_140BF5480(Entity*);

static FORCEINLINE void* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entities_14241F1A8[static_cast<u16>(handle)];
    return entry.serial == (handle >> 16) ? entry.object : nullptr;
}
}

// @decomp va=0x140bf6880 symbol=CheckPlayerStatus_140BF6880 status=cleaned name=CheckPlayerStatus subsys=particles
extern "C" DECOMP_NOINLINE bool CheckPlayerStatus_140BF6880(Entity* self)
{
    if (self->forced)
        return true;
    void* target = ResolveHandle(self->target);
    void* owner = ResolveHandle(self->owner);
    if (ResolveHandle(self->observer) && target && target != owner)
        return true;
    if (g_Setting_1422E9E28->value && self->state[g_StateFlagA_142387020] && self->state[g_StateFlagB_142386430])
    {
        if (self->progress < 1.0f)
            return true;
    }
    if (self->blocked)
        return true;
    if (self->moveType == 12)
        return true;
    if (IsBlocked_140BF5480(self))
        return true;
    if (self->occupied)
        return true;
    const auto* first = static_cast<Status*>(ResolveHandle(self->firstStatus));
    if (first && first->active)
        return true;
    const auto handle = self->secondStatus;
    const u32 copy = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    if (copy == ~0u)
        return false;
    const auto& entry = g_Entities_14241F1A8[static_cast<u16>(handle)];
    if (entry.serial != handle >> 16)
        return false;
    const auto* second = static_cast<const Status*>(entry.object);
    if (!second || !second->active)
        return false;
    return true;
}
} // namespace src_m11

// --- Merged from zqsparticles_string_insert.cpp ---
namespace src_m12 {
// Inserts a string and grows the script VM table when needed.

namespace
{
struct String;
struct Bucket
{
    String* string;
    u64 hash;
    int head;
    int next;
};
struct StringTable
{
    Bucket* entries;
    int level;
    int capacity;
    int count;
    int context;
};
struct Allocator
{
    struct
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* g_AllocatorInstance_16A27E000;
extern "C" volatile long g_AllocatorLock_16721507C;
extern "C" bool g_TimerSet_1696CC5B9;
extern "C" byte g_AllocatorStorage_167F4D240[];
extern "C" Allocator* ConstructAllocator_140461980(void*);
extern "C" unsigned (*g_TimeBeginPeriod_141296DE0)(unsigned);
extern "C" void (*g_Sleep_1412968F8)(unsigned);
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void AllocateBuckets_140B349D0(StringTable*);

template<class T>
static FORCEINLINE T* CopyPointer(T* pointer)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pointer))));
}

static FORCEINLINE Allocator* InitializeAllocator()
{
    if (_InterlockedCompareExchange(&g_AllocatorLock_16721507C, 1, 0) != 0)
    {
        Allocator* allocator = g_AllocatorInstance_16A27E000;
        while (!allocator)
        {
            if (!g_TimerSet_1696CC5B9)
            {
                g_TimerSet_1696CC5B9 = true;
                g_TimeBeginPeriod_141296DE0(1);
            }
            g_Sleep_1412968F8(0);
            allocator = g_AllocatorInstance_16A27E000;
        }
        return allocator;
    }

    auto* allocator = ConstructAllocator_140461980(g_AllocatorStorage_167F4D240);
    g_AllocatorInstance_16A27E000 = allocator;
    return allocator;
}
}

// @decomp va=0x140b34a60 symbol=InsertScriptString_140B34A60 status=cleaned name=InsertScriptString subsys=particles
extern "C" DECOMP_NOINLINE void InsertScriptString_140B34A60(StringTable* table, String* string, u64 hash, int bucket)
{
    const int capacity = table->capacity;
    auto* entries = table->entries;
    int* head = &entries[bucket].head;
    const int oldHead = *head;
    int next = bucket - 100000000 + oldHead;
    int* link = head;
    int index = bucket % capacity;
    auto* target = &entries[index];
    if (target->string)
    {
        int probe = bucket;
        do
        {
            if (index == next && *link)
            {
                link = &target->next;
                bucket = next;
                next += *link;
            }
            index = ++probe % capacity;
            target = &entries[index];
        } while (target->string);
    }

    if (CopyPointer(link) == head)
    {
        if (oldHead)
            target->next = oldHead - index + (bucket - 100000000);
        *head = index - bucket + 100000000;
    }
    else
    {
        if (*link)
            target->next = *link - index + bucket;
        *link = index - bucket;
    }
    target->string = string;
    target->hash = hash;
    ++table->count;
    const int oldCapacity = table->capacity;
    if (table->count * 2 <= oldCapacity)
        return;

    ++table->level;
    auto* previous = table->entries;
    table->count = 0;
    AllocateBuckets_140B349D0(table);
    for (int i = 0; i < oldCapacity; ++i)
    {
        const auto& entry = previous[i];
        if (entry.string)
            InsertScriptString_140B34A60(table, entry.string, entry.hash, static_cast<unsigned>(entry.hash % table->capacity));
    }
    auto* counter = &g_ContextBytes_14D4F3900[table->context];
    const unsigned bytes = static_cast<unsigned>(oldCapacity) * sizeof(Bucket);
    *counter -= bytes;
    g_ScriptBytes_14D4F38F8 -= bytes;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = InitializeAllocator();
    allocator->methods->Free(CopyPointer(allocator), CopyPointer(static_cast<void*>(previous)));
}
} // namespace src_m12

// --- Merged from zqsparticles_string_table.cpp ---
namespace src_m13 {
// Interns strings in the script VM string table.

namespace
{
struct String
{
    void** methods;
    int refs;
    void* weakRef;
    int context;
    byte pad[0x30 - 0x1c];
    int length;
    u64 hash;
    char text[1];
};
struct Bucket
{
    String* string;
    u64 hash;
    int head;
    int next;
};
struct StringTable
{
    Bucket* entries;
    int reserved;
    int capacity;
    int count;
    int context;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void* g_StringMethods_1414D6148[];
extern "C" int CompareBytes_14119FEF0(const void*, const void*, size_t);
extern "C" void* CopyBytes_14119E100(void*, const void*, size_t);
extern "C" void InsertString_140B34A60(StringTable*, String*, u64, unsigned);
}

// @decomp va=0x140b34c60 symbol=InternScriptString_140B34C60 status=cleaned name=InternScriptString subsys=particles
extern "C" DECOMP_NOINLINE String* InternScriptString_140B34C60(StringTable* table, const char* text, int length)
{
    if (length < 0)
        length = static_cast<int>(strlen(text));
    const size_t size = length;
    const size_t blocks = size / 8;
    u64 hash = size;
    for (size_t i = size & ~size_t(7); i < size; ++i)
    {
        const u32 byteValue = static_cast<u32>(static_cast<signed char>(text[i]));
        hash ^= static_cast<s32>(byteValue << ((size - i) * 4));
    }
    for (size_t i = 0; i < blocks; ++i)
    {
        u64 block;
        memcpy(&block, text + i * sizeof(block), sizeof(block));
        hash ^= block + (hash << 5) + (hash >> 2);
    }

    const auto bucketIndex = static_cast<unsigned>(hash % table->capacity);
    Bucket* bucket = &table->entries[static_cast<int>(bucketIndex)];
    if (bucket->head)
    {
        Bucket* entry = bucket + (static_cast<s64>(bucket->head) - 100000000);
        for (;;)
        {
            if (entry->hash == hash)
            {
                String* string = entry->string;
                if (string->length == length && CompareBytes_14119FEF0(text, string->text, size) == 0)
                    return string;
            }
            if (!entry->next)
                break;
            entry += entry->next;
        }
    }
    const unsigned allocationSize = static_cast<unsigned>(length) + 0x48u;
    auto* counter = &g_ContextBytes_14D4F3900[table->context];
    _ReadWriteBarrier();

    *counter += allocationSize;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* string = static_cast<String*>(allocator->methods->Alloc(allocator, allocationSize));
    const int context = table->context;
    g_ScriptBytes_14D4F38F8 += allocationSize;
    string->refs = 0;
    string->weakRef = nullptr;
    string->context = context;
    string->methods = g_StringMethods_1414D6148;
    CopyBytes_14119E100(string->text, text, size);
    string->text[size] = 0;
    string->length = length;
    string->hash = hash;
    InsertString_140B34A60(table, string, hash, bucketIndex);
    return string;
}
} // namespace src_m13
