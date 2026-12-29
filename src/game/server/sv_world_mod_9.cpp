// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include "game/shared/utl_vector_restore.h"
#include <cstring>
#include <intrin.h>
#include <string.h>
#include "vscript/script_numeric.h"

// --- Merged from zqsw_pair_140e7dd00.cpp ---
namespace src_m0 {
namespace
{
using Index = unsigned short;
struct Pair
{
    int key;
    void* value;
};

struct Links
{
    Index left, right, parent, color;
};

struct Node
{
    Links links;
    Pair data;
};

struct Tree
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    char gap[16];
    Index root;
};

extern "C" Links& GetLinks_140E7DD00(Tree*, Index);
}

// @decomp va=0x140e5af70 symbol=FindPair_140E5AF70 status=cleaned name=FindPair subsys=server_and_world
extern "C" __declspec(noinline) Index FindPair_140E5AF70(Tree* tree, const int& key)
{
    Pair probe;
    probe.key = key;
    Index i = tree->root;
    while (i != 0xffff)
    {
        if (tree->less(probe, tree->nodes[i].data))
            i = GetLinks_140E7DD00(tree, i).left;
        else if (tree->less(tree->nodes[i].data, probe))
            i = GetLinks_140E7DD00(tree, i).right;
        else
            break;
    }
    return i;
}
} // namespace src_m0

// --- Merged from zqsw_players_ex.cpp ---
namespace src_m1 {
// Filter the player array by class, team relationship, and radius.

namespace PlayersEx
{
using namespace ScriptBinding;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& result)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    result = arg.stringObject + 0x40;
}
extern "C" bool Hostile_140BB6920(int, int);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const float* Origin_140B38600(byte*);
extern "C" void PushObject_141065150(VM*, Value*);
extern "C" u32 roleOffset_1423880E0;
// The binding signature requires numeric arguments for team filters and radius.
static FORCEINLINE int ReadInt(const Value& arg)
{
    int result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}

static FORCEINLINE float ReadFloat(const Value& arg)
{
    float result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000002 ? float(arg.integer) : arg.number;
    return result;
}
}
using namespace PlayersEx;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index, int count)
{
    if (index > 0 && index <= count && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE bool IsPlayer(byte* entity)
{
    using Query = bool (*)(byte*);
    return (*reinterpret_cast<Query**>(entity))[0x2e8/8](entity);
}

// @decomp va=0x140c5b430 symbol=PlayersEx_140C5B430 status=cleaned name=Script_GetPlayerArrayEx subsys=server_and_world
extern "C" DECOMP_NOINLINE int PlayersEx_140C5B430(VM* vm)
{
    const char* name = nullptr;
    Name(vm, 1, name);
    int team = ReadInt(vm->args[2]);
    int hostile = ReadInt(vm->args[3]);
    const float* center = vm->args[4].type == 0x40000 ? &vm->args[4].tagLane + 1 : nullptr;
    float radius = ReadFloat(vm->args[5]);
    float limit = radius * radius;
    NewArray_141062040(vm, 0);
    long long match = strcmp(name, "any");
    bool titan = match && !strcmp(name, "titan");
    if (match && !titan && strcmp(name, "pilot"))
    {
        Error_1408DDB70("GetPlayerArrayEx: Invalid class 's'. Must be 'titan', 'pilot', or 'any'\n");
        return -1;
    }
    int count = g_globals_14D4EC368->maxPlayers;
    for (int i = 1; i <= count; ++i, count = g_globals_14D4EC368->maxPlayers)
    {
        byte* entity = GetPlayer(g_globals_14D4EC368, i, count);
        if (!entity || !IsPlayer(entity))
            continue;
        int current = *reinterpret_cast<int*>(entity + 0x594);
        if (team > -1 && team != current)
            continue;
        if (hostile > -1 && !Hostile_140BB6920(hostile, current))
            continue;
        byte* player = IsPlayer(entity) ? entity : nullptr;
        if (!player[0x6e39])
            continue;
        if (match)
        {
            byte* data = *reinterpret_cast<byte**>(player + 0x5f08);
            int role = *reinterpret_cast<int*>((u64)roleOffset_1423880E0 + (u64)data);
            bool isTitan = role == 1 || role == 3;
            if (titan != isTitan)
                continue;
        }
        if (radius > 0.f)
        {
            const float* origin = Origin_140B38600(player);
            float x = origin[0] - center[0];
            float y = origin[1] - center[1];
            float z = origin[2] - center[2];
            if (x*x + y*y + z*z > limit)
                continue;
        }
        Value* instance = GetInstance_140B5EB70(player);
        if (!instance)
            continue;
        alignas(16) Value value = *instance;
        PushObject_141065150(vm, &value);
        Append_1410621F0(vm, -2);
    }
    return 1;
}
} // namespace src_m1

// --- Merged from zqsw_refclear.cpp ---
namespace src_m2 {
// Server world: clears and releases all stored script references in a slot array.

namespace ScriptRefs
{
struct Entry { int type; int padding; void* payload; };
struct VM { byte pad[8]; byte* impl; };
extern "C" VM* vm_14D4EA680;
extern "C" void Release_140B34440(byte*, Entry*);
extern "C" byte* Lookup_140B34650(byte*, Entry*, void**, void**, bool);
extern "C" void Free_14117FCF0(void*, size_t);
struct Slot { byte pad[0x18]; Entry* ref; };

static FORCEINLINE byte* RefTable(VM* vm)
{
    return *reinterpret_cast<byte**>(vm->impl + 0x60) + 0x4050;
}
}
using namespace ScriptRefs;

// @decomp va=0x140c6fe00 symbol=ClearScriptRefs_140C6FE00 status=cleaned name=ClearScriptRefs subsys=server_and_world
extern "C" void ClearScriptRefs_140C6FE00(void*, Slot* slots, int count)
{
    VM* vm = vm_14D4EA680;
    if (!vm)
        return;
    for (int i = 0; i < count; ++i)
    {
        Entry* ref = slots[i].ref;
        if (ref)
        {
            if (ref->type & 0x8000000)
                Release_140B34440(RefTable(vm), ref);
            Free_14117FCF0(ref, sizeof(Entry));
        }
        slots[i].ref = nullptr;
    }
}
} // namespace src_m2

// --- Merged from zqsw_refrelease.cpp ---
namespace src_m3 {
// Server world: releases a single script reference entry in the VM.

namespace ScriptRefs
{
struct Entry { int type; int padding; void* payload; };
struct VM { byte pad[8]; byte* impl; };
extern "C" VM* vm_14D4EA680;
extern "C" void Release_140B34440(byte*, Entry*);
extern "C" byte* Lookup_140B34650(byte*, Entry*, void**, void**, bool);
extern "C" void Free_14117FCF0(void*, size_t);
struct Slot { byte pad[0x18]; Entry* ref; };

static FORCEINLINE byte* RefTable(VM* vm)
{
    return *reinterpret_cast<byte**>(vm->impl + 0x60) + 0x4050;
}
}
using namespace ScriptRefs;

// @decomp va=0x140ccf4c0 symbol=ReleaseScriptRef_140CCF4C0 status=cleaned name=ReleaseScriptRef subsys=server_and_world
extern "C" void ReleaseScriptRef_140CCF4C0(byte* self)
{
    int& type = *reinterpret_cast<int*>(self);
    if (type == 1)
    {
        Entry& ref = *reinterpret_cast<Entry*>(self + 0x28);
        if (ref.type & 0x8000000)
            Release_140B34440(RefTable(vm_14D4EA680), &ref);
        type = -1;
        ref.payload = nullptr;
        ref.type = 0x1000001;
    }
}
} // namespace src_m3

// --- Merged from zqsw_restore_ptrs.cpp ---
namespace src_m4 {
// Server save/restore: restores entity pointers inside a CUtlVector.

using namespace VectorDataOps;

extern "C" void Grow_1406B65D0(DynamicVector*, s64);

// @decomp va=0x140e6a040 symbol=RestoreEntityPointers_140E6A040 status=cleaned name=CUtlVectorDataOps::RestoreEntityPointers subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreEntityPointers_140E6A040(void*, DynamicVector** info, Restore* restore)
{
    DynamicVector* v = *info;
    Field field;
    field.type = 12;
    field.name = "elems";
    field.offset = 0;
    field.count = 1;
    field.flags = 2;
    const __m128 zero = _mm_setzero_ps();
    field.external = _mm_castps_si128(zero);
    field.inputFn = nullptr;
    field.tolerance = _mm_cvtss_f32(zero);
    field.map = nullptr;
    field.bytes = -1;
    field.inSendTable = false;
    field.alignment = 8;
    field.overrides = nullptr;
    field.overrideCount = 0;
    field.data = nullptr;
    field.extra = 0;
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    v->size = 0;
    if (count)
    {
        s64 extra = count - *reinterpret_cast<s64*>(v->storage + 8);
        if (extra > 0)
            Grow_1406B65D0(v, extra);
        int old = v->size;
        s64 tail = old;
        v->size = static_cast<int>(static_cast<u64>(count) + static_cast<u64>(old));
        if (tail > 0 && count > 0)
            MoveBytes_14119E100(v->Base() + static_cast<s64>(count) * 8, v->Base(), tail * 8);
        field.count = static_cast<u16>(count);
        field.bytes = count * 8;
        restore->ReadFields("elems", v->Base(), &map, &field, 1);
    }
}
} // namespace src_m4

// --- Merged from zqsw_script_mover.cpp ---
namespace src_m5 {
// Server script mover: sets 3D and 2D physics movement parameters.

namespace ScriptMoverState
{
struct Mover
{
    byte pad[0x13c0];
    int mode;
    byte gap[0x14];
    unsigned value[3];
    byte tail[0x15cc - 0x13e4];
    bool physicsMovement;
};
extern "C" void ScriptError_1408DDB70(const char*, ...);

template<int mode>
static FORCEINLINE void SetMovement(Mover* self, const unsigned* value)
{
    if (!self->physicsMovement)
    {
        ScriptError_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->mode = mode;
    self->value[0] = value[0];
    self->value[1] = value[1];
    self->value[2] = mode == 3 ? 0 : value[2];
}
}
using namespace ScriptMoverState;

// @decomp va=0x140c1f9e0 symbol=SetMovement3D_140C1F9E0 status=cleaned name=SetMovement3D subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMovement3D_140C1F9E0(Mover* self, const unsigned* value)
{
    SetMovement<2>(self, value);
}

// @decomp va=0x140c1fa60 symbol=SetMovement2D_140C1FA60 status=cleaned name=SetMovement2D subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMovement2D_140C1FA60(Mover* self, const unsigned* value)
{
    SetMovement<3>(self, value);
}
} // namespace src_m5

// --- Merged from zqsw_scriptinstance.cpp ---
namespace src_m6 {
// Lazily create an entity's script instance, assigning a unique script ID first.

namespace EntityScript
{
struct Entity
{
    struct Methods
    {
        byte pad[0x30];
        void* (*Descriptor)(Entity*);
    }* v;
    byte pad[0x58 - 8];
    short index;
    byte gap[0x78 - 0x5a];
    const char* classname;
    byte gap2[0x238 - 0x80];
    const char* name;
    byte gap3[0x610 - 0x240];
    void* instance;
    const char* id;
};
struct VM { byte pad[0x28]; u64 next; };
struct Engine
{
    struct Methods
    {
        byte pad[0x200];
        int (*Tick)(Engine*);
    }* v;
};
struct Random
{
    struct Methods
    {
        byte pad[0x18];
        int (*Range)(Random*, int, int);
    }* v;
};
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" Setting* unique_14234A888;
extern "C" VM* vm_14D4EA680;
extern "C" Engine* engine_14D4EC388;
extern "C" Random random_14241D000;
extern "C" byte pool_1657893A8[];
extern "C" void Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" const char* Intern_14047BDA0(byte*, const char*);
extern "C" void* Create_141056680(VM*, void*, Entity*, int);
extern "C" const char* Name_140B61E30(Entity*);
extern "C" void Warning_1408DDC70(const char*, ...);

// Keep the shared empty string and null result in separate registers in MSVC.
template<class T> static FORCEINLINE T* Ptr(T* p)
{
    u64 address;
    _addcarry_u64(0, 0, (u64)p, &address);
    return (T*)address;
}
static FORCEINLINE const char* MakeId(Entity* self, const char* empty)
{
    char key[1024];
    if (unique_14234A888->enabled)
    {
        const char* text = self->name ? self->name : self->classname ? self->classname : empty;
        VM* vm = vm_14D4EA680;
        if (s64(strlen(text)) + 41 <= 1024)
        {
            u64 serial = vm->next++;
            Format_14047CBE0(key, sizeof(key), "%x%x%llx_%s", random_14241D000.v->Range(&random_14241D000, 0, 4095),
                             engine_14D4EC388->v->Tick(engine_14D4EC388), serial, text);
        }
        else
        {
            Error_140464C60("GenerateUniqueKey: buffer too small");
            return (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
        }
    }
    else
        Format_14047CBE0(key, sizeof(key), "_%d_entityScriptId", self->index != -1 ? self->index : 0);
    const char* result;
    if (*key && (result = Intern_14047BDA0(pool_1657893A8, key)) && *result)
    {
        return result;
    }
    return nullptr;
}
}
using namespace EntityScript;

// @decomp va=0x140b5eb70 symbol=GetScriptInstance_140B5EB70 status=cleaned name=CBaseEntity__GetScriptInstance subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetScriptInstance_140B5EB70(Entity* self)
{
    const char* empty = Ptr("");
    if (!self->instance)
    {
        if (!self->id)
            self->id = MakeId(self, empty);
        self->instance = Create_141056680(vm_14D4EA680, self->v->Descriptor(self), self, 0xa400000);
    }
    if (!self->instance)
    {
        const char* classname = self->classname ? self->classname : empty;
        Warning_1408DDC70("Failed to CreateScriptInstance for %s:%s.  Check log for script errors in the class's constructor.\n", Name_140B61E30(self), classname);
    }
    return self->instance;
}
} // namespace src_m6

// --- Merged from zqsw_server_helpers.cpp ---
namespace src_m7 {
// Server: compact linked-list advance, registration, apply, and dispatch helpers.

namespace ServerHelpers
{
struct Node
{
    byte base[8];
    int id;
    byte gap[0xb88 - 12];
    Node* link;
};
extern Node* g_Current_16981D1A0;
extern int g_CurrentId_141F071EC;
struct Service
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Register(bool, void*, int, void*) = 0;
};
extern Service* g_Service_14D4EC4B8;
struct Vector
{
    float x, y, z;
};
extern "C" void Apply_140DB85C0(void*, Vector*);
extern "C" void Forward_140BD6B20(void*, void*, void*, void*, void*, int, int);
extern "C" void Dispatch_140E06BD0(unsigned, void*, int, float, void*, int, void*);
}
using namespace ServerHelpers;

// @decomp va=0x140e06410 symbol=Advance_140E06410 status=cleaned name=Advance subsys=server_and_world
extern "C" DECOMP_NOINLINE void Advance_140E06410()
{
    if (g_Current_16981D1A0->link)
        g_Current_16981D1A0->link->link = g_Current_16981D1A0;
    g_Current_16981D1A0 = g_Current_16981D1A0->link;
    if (g_Current_16981D1A0)
        g_CurrentId_141F071EC = g_Current_16981D1A0->id;
    else
        g_CurrentId_141F071EC = -1;
}

// @decomp va=0x140d5ab80 symbol=Register_140D5AB80 status=cleaned name=Register subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Register_140D5AB80(void* item)
{
    g_Service_14D4EC4B8->Register(true, item, -1, nullptr);
    return true;
}

// @decomp va=0x140db86a0 symbol=Apply_140DB86A0 status=cleaned name=Apply subsys=server_and_world
extern "C" DECOMP_NOINLINE void Apply_140DB86A0(void* self, const Vector* source)
{
    Vector copy = {source->x, source->y, source->z};
    Apply_140DB85C0(self, &copy);
}

// @decomp va=0x140dd9ec0 symbol=Forward_140DD9EC0 status=cleaned name=Forward subsys=server_and_world
extern "C" DECOMP_NOINLINE void Forward_140DD9EC0(void* self, void* a, void* b, void* c, int d, int e)
{
    Forward_140BD6B20(self, self, a, b, c, d, e);
}

// @decomp va=0x140c46f50 symbol=Dispatch_140C46F50 status=cleaned name=Dispatch subsys=server_and_world
extern "C" DECOMP_NOINLINE void Dispatch_140C46F50(void* self, void* data, unsigned a, unsigned b, void* other, float value, float factor)
{
    Dispatch_140E06BD0(a | b, other, int(value), factor, self, 0, data);
}
} // namespace src_m7

// --- Merged from zqsw_settings_asset.cpp ---
namespace src_m8 {
namespace
{
struct SettingKey { byte pad[0x28]; byte dataType; };
extern "C" s32 FindSetting_140F82F80(const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char g_Empty_141324120[];
extern "C" byte* g_Settings_165E4B850;
extern "C" SettingKey* FindKey_1404744E0(void*, const char*, bool);
extern "C" const char* GetString_140474AE0(SettingKey*, const char*, const char*);
}

// @decomp va=0x140c47bc0 symbol=GetAISettingAsset_140C47BC0 status=cleaned name=sub_140c47bc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char** GetAISettingAsset_140C47BC0(const char** out, const char* setting, const char* key)
{
    s32 idx = FindSetting_140F82F80(setting);
    if (idx < 0)
    {
        ScriptError_1408DDB70("Invalid setting '%s'", setting);
        *out = g_Empty_141324120;
        return out;
    }
    void* kv = *(void**)(g_Settings_165E4B850 + (s64)idx * 0x1e10 + 0x1e08);
    if (!kv)
    {
        ScriptError_1408DDB70("AI setting not loaded for '%s'", setting);
        *out = g_Empty_141324120;
        return out;
    }
    SettingKey* entry = FindKey_1404744E0(kv, key, false);
    if (!entry)
    {
        *out = g_Empty_141324120;
        return out;
    }
    if (entry->dataType != 1)
    {
        ScriptError_1408DDB70("AI settings value not valid asset for key %s for '%s'", key, setting);
        *out = g_Empty_141324120;
        return out;
    }
    *out = GetString_140474AE0(entry, nullptr, g_Empty_141324120);
    return out;
}
} // namespace src_m8

// --- Merged from zqsw_snapshots.cpp ---
namespace src_m9 {
// Save each entity transform in depth-first order.

namespace SnapshotList
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        ++m_Size;
        return elem;
    }
};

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
    byte pad[0x230];
    u32 flags;
    byte gap[0x314 - 0x234];
    u32 child, sibling;
    byte gap2[0x450 - 0x31c];
    Vector origin, angles;
};
struct Entry { Entity* value; u32 serial; byte pad[36]; };
extern "C" Entry entries_14241F1A8[];
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& e = entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    Entity* value = e.serial == handle >> 16 ? e.value : nullptr;
    _ReadBarrier();
    return value;
}
struct Snapshot { Entity* entity; Vector origin, angles; };
}
using namespace SnapshotList;

// @decomp va=0x140cfcf00 symbol=SaveTransforms_140CFCF00 status=cleaned name=EntityHierarchy_SaveTransforms subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveTransforms_140CFCF00(Entity* __restrict self, CUtlVector<Snapshot>* out)
{
    Snapshot item;
    item.entity = self;
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
    item.origin = self->origin;
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
    item.angles = self->angles;
    int index = out->AddToTail();
    memcpy(&out->m_Memory.m_pMemory[index], &item, sizeof(item));
    for (Entity* child = Resolve(self->child); child; child = Resolve(child->sibling))
        SaveTransforms_140CFCF00(child, out);
}
} // namespace src_m9

// --- Merged from zqsw_stat_query.cpp ---
namespace src_m10 {
// Server: validates stat index and returns the queried stat value.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140e7a9b0 symbol=GetStat_140E7A9B0 status=cleaned name=GetStat subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetStat_140E7A9B0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) <= 13)
        value = reinterpret_cast<int*>(static_cast<u8*>(entity) + 0x6308)[index];
    else
    {
        ScriptError_1408DDB70("Stat index %i is invalid; see console for list of valid values", index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}
} // namespace src_m10

// --- Merged from zqsw_tree32.cpp ---
namespace src_m11 {
// Server world: allocates and initializes a index tree slot, growing pool storage when empty.

// ---------------------------------------------------------------------------
// Source Engine CUtlRBTree node allocation
// ---------------------------------------------------------------------------

struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern "C" Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct Tree_Iterator
{
    int index;

    Tree_Iterator(int i) : index(i) {}
};

template<typename Elem>
struct ServerTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    int root;
    int count;
    int m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;

    FORCEINLINE bool valid(const Tree_Iterator& i) const
    {
        return i.index < int(m_nAllocationCount);
    }

    FORCEINLINE Tree_Iterator next(const Tree_Iterator& i) const
    {
        int idx = i.index;
        ++idx;
        return valid(idx) ? Tree_Iterator(idx) : Tree_Iterator(-1);
    }

    FORCEINLINE Tree_Iterator first() const
    {
        return valid(0) ? Tree_Iterator(0) : Tree_Iterator(-1);
    }
};

struct Node
{
    int left;
    int right;
    u8 data[24];
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(ServerTree<Elem>* self, int& limit, int& last)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((int)nNewAlloc < nNewSize)
    {
        if ((int)nNewAlloc == 0 && nNewSize <= -1)
        {
            --nNewAlloc;
        }
        else
        {
            if ((int)nNewSize != nNewSize)
                return;
            while ((int)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
    limit = int(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}


extern ServerTree<Node> g_Tree_14238CDD0;

// @decomp va=0x140c91150 symbol=AllocTreeNode_140C91150 status=cleaned name=AllocTreeNode subsys=server_and_world
extern "C" DECOMP_NOINLINE int AllocTreeNode_140C91150()
{
    auto self = &g_Tree_14238CDD0;
    int elem;
    int first = self->m_FirstFree;
    if (first == -1)
    {
        int last = self->m_LastAlloc.index;
        int limit = int(self->m_nAllocationCount);
        auto next = [=](int index, int limit) -> Tree_Iterator {
            if (u32(index) < u32(limit))
            {
                ++index;
                s64 value = -1;
                if (u32(index) < u32(limit)) value = index;
                return Tree_Iterator(int(value));
            }
            unsigned result = first;
            if (limit)
            {
                result = 0;
            }
            return Tree_Iterator(int(result));
        };
        Tree_Iterator candidate = next(last, limit);
        if (u32(candidate.index) >= u32(limit))
        {
            Tree_Grow<Node, 1>(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[int(elem)].right;
    }
    self->m_pElements = self->m_pMemory;
    return elem;
}
} // namespace src_m11

// --- Merged from zqsw_tree_140c8ec40.cpp ---
namespace src_m12 {
namespace ServerIndex140C8EC40
{
struct Item { unsigned char data[16]; };
struct Node
{
    u16 left, right, parent, color;
    Item item;
};
struct Tree
{
    bool (*less)(const Item&, const Item&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_140C8EC40(Tree*, u16);
}
using namespace ServerIndex140C8EC40;

// @decomp va=0x140c7c610 symbol=FindIndex_140C7C610 status=cleaned name=FindIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 FindIndex_140C7C610(Tree* self, const Item& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = At_140C8EC40(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = At_140C8EC40(self, i)->right;
        else
            break;
    }
    return i;
}
} // namespace src_m12

// --- Merged from zqsw_tree_140e7e3d0.cpp ---
namespace src_m13 {
namespace ServerIndex140E7E3D0
{
struct Node
{
    u16 left, right, parent, color;
    int item;
};
struct Tree
{
    bool (*less)(const int&, const int&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_140E7E3D0(Tree*, u16);
}
using namespace ServerIndex140E7E3D0;

// @decomp va=0x140e5bbc0 symbol=FindIndex_140E5BBC0 status=cleaned name=FindIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 FindIndex_140E5BBC0(Tree* self, const int& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = At_140E7E3D0(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = At_140E7E3D0(self, i)->right;
        else
            break;
    }
    return i;
}
} // namespace src_m13

// --- Merged from zqsw_tree_alloc.cpp ---
namespace src_m14 {
// Server tree node allocation.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    int value[8];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = list.capacity;
        if (!allocator)
        {
            allocator = GetAllocator_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140c8f300 symbol=NewTreeNode_140C8F300 status=cleaned name=NewTreeNode subsys=server_and_world
extern "C" Index NewTreeNode_140C8F300(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m14

// --- Merged from zqsw_trigger_base.cpp ---
namespace src_m15 {
// Server world: destroys a CBaseTrigger instance, its outputs, and base entity state.

// ---------------------------------------------------------------------------
// Trigger cleanup
// ---------------------------------------------------------------------------

struct IMemAllocTrigger
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAllocTrigger* g_pMemAlloc_14D40B538;
extern "C" IMemAllocTrigger* CreateGlobalMemAlloc_140462930();

static __forceinline IMemAllocTrigger* GetMemAllocTrigger()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct UtlMemTrigger
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                auto* alloc = g_pMemAlloc_14D40B538;
                T* memory = m_pMemory;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    memory = m_pMemory;
                    g_pMemAlloc_14D40B538 = alloc;
                }
                alloc->Free(memory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVecTrigger
{
    UtlMemTrigger<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};


struct BaseTrigger
{
    void* vtable;
    byte base[0xc88 - 8];
    UtlVecTrigger<u8> handles;
    byte pad[16];
    int first[4];
    int second[4];
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyEntity_140CE49C0(void*);
extern "C" byte methods_141537FF0[];
extern "C" byte* vm_14D4EA680;
extern "C" void Release_140B34440(byte*, void*);

// @decomp va=0x140e26bd0 symbol=DestroyBase_140E26BD0 status=cleaned name=CBaseTrigger::Destructor subsys=server_and_world
extern "C" void DestroyBase_140E26BD0(BaseTrigger* self)
{
    self->vtable = methods_141537FF0;
    byte* vm = *reinterpret_cast<byte**>(vm_14D4EA680 + 8);
    if (*self->first & 0x8000000)
        Release_140B34440(*reinterpret_cast<byte**>(vm + 0x60) + 0x4050, self->first);
    if (*self->second & 0x8000000)
        Release_140B34440(*reinterpret_cast<byte**>(vm + 0x60) + 0x4050, self->second);
    self->handles.Destroy();
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xc60);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xc38);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xc10);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xbe8);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xbc0);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xb98);
    DestroyEntity_140CE49C0(self);
}
} // namespace src_m15

// --- Merged from zqsw_trigger_hurt.cpp ---
namespace src_m16 {
// ---------------------------------------------------------------------------
// Trigger cleanup
// ---------------------------------------------------------------------------

struct IMemAllocTrigger
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAllocTrigger* g_pMemAlloc_14D40B538;
extern "C" IMemAllocTrigger* CreateGlobalMemAlloc_140462930();

static __forceinline IMemAllocTrigger* GetMemAllocTrigger()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct UtlMemTrigger
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                auto* alloc = g_pMemAlloc_14D40B538;
                T* memory = m_pMemory;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    memory = m_pMemory;
                    g_pMemAlloc_14D40B538 = alloc;
                }
                alloc->Free(memory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVecTrigger
{
    UtlMemTrigger<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct TriggerHurt
{
    byte base[0xd50];
    UtlVecTrigger<u8> m_Vec0;
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyBase_140E26BD0(void*);
extern "C" void FreeSized_1401B3280(void*, size_t);

// @decomp va=0x140deef10 symbol=DestroyTriggerHurt_140DEEF10 status=cleaned name=CTriggerHurt::vfunc_1 subsys=server_and_world
extern "C" void* DestroyTriggerHurt_140DEEF10(TriggerHurt* pThis, u32 flags)
{
    pThis->m_Vec0.Destroy();
    DestroyOutput_140D0D0C0(pThis->base + 0xd28);
    DestroyOutput_140D0D0C0(pThis->base + 0xd00);
    DestroyBase_140E26BD0(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAllocTrigger()->Free(pThis);
        else
            FreeSized_1401B3280(pThis, 0xd80);
    }
    return pThis;
}
} // namespace src_m16

// --- Merged from zqsworld_pin.cpp ---
namespace src_m17 {
// Serialize the two script values belonging to a named PIN event.

namespace PinEvent
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

using namespace ScriptBinding;
struct Buffer
{
    char* memory;
    s64 capacity;
    s64 growth;
    s64 size;
    Buffer() = default;
    explicit Buffer(bool) 
    {
        memory = nullptr;
        capacity = 0;
        growth = 0;
        size = 0;
    }
    ~Buffer()
    {
        size = 0;
        if (growth >= 0)
        {
            if (memory)
            {
                GetMemAlloc()->Free(memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" int created_169509718;
extern "C" Setting* option_1423947C8;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Serialize_1408F0900(VM*, Buffer*, int);
extern "C" void Log_140C804E0(VM*, Buffer*, int);
extern "C" void Grow_1401C8320(Buffer*, s64);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& result)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    result = arg.stringObject + 0x40;
}
extern "C" void Send_140273F70(int, const char*, const char*, const char*);

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = u32(_mm_cvtsi128_si64(_mm_cvtsi64_si128(vm->top-1)));
    u64 address;
    _addcarry_u64(0, u64(index)*16, u64(vm->stack), &address);
    Value& slot = *(Value*)address;
    vm->top = index;
    u32 flag = slot.type & 0x08000000;
    slot.tag = 0x1000001;
    if (flag)
    {
        RefCounted* object = slot.object;
        slot.object = nullptr;
        if (!--object->refs)
            object->Release();
    }
    else
        slot.object = nullptr;
}

static FORCEINLINE char* Text(Buffer& data)
{
    if (!data.size)
    {
        data.size = 1;
        if (data.capacity < 1)
        {
            Grow_1401C8320(&data, 1 - data.capacity);
            if (data.capacity < 1)
                data.size = data.capacity;
        }
        data.memory[0] = 0;
    }
    return data.memory;
}
}
using namespace PinEvent;

// @decomp va=0x140c687a0 symbol=AddEvent_140C687A0 status=cleaned name=sub_140c687a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int AddEvent_140C687A0(VM* __restrict vm, void*, void*)
{
    if (!created_169509718)
    {
        Error_1408DDB70("Must create PIN telemetry header before adding events");
        return 0;
    }
    const char* name = nullptr;
    Name(vm, 1, name);
    if (strlen(name) > 64)
    {
        Error_1408DDB70("Event name is too long: \"%s\"", name);
        return 0;
    }
    Buffer last, first;
    last.memory = nullptr; last.capacity = 0;
    last.growth = 0;
    first.memory = nullptr; first.capacity = 0;
    first.growth = 0;
    last.size = 0;
    first.size = 0;
    vm = (VM*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)vm));
    if (option_1423947C8->enabled)
    {
        Value* stack = vm->stack;
        u32 top = vm->top;
        Value& arg = stack[top - 2];
        vm->top = top + 1;
        Value& dest = stack[top];
        if (arg.type & 0x08000000)
            ++arg.object->refs;
        ReplaceSlot(dest, arg);
        Buffer debugFirst(true);
        Log_140C804E0(vm, &debugFirst, 1);
        Pop(vm);
        Buffer debugLast(true);
        Log_140C804E0(vm, &debugLast, 1);
    }
    Serialize_1408F0900(vm, &last, 0);
    Pop(vm);
    Serialize_1408F0900(vm, &first, 0);
    Send_140273F70(1, name, Text(first), Text(last));
    return 0;
}
} // namespace src_m17
