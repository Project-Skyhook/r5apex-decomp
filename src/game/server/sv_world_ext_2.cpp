// Consolidated Source Engine decompilation unit.
#include "vscript/script_numeric.h"
#include "tier0/platform.h"
#include <intrin.h>
#include "game/shared/utl_vector_restore.h"
#include <cstring>
#include "vscript/script_instance.h"

// --- Merged from sw1_trace_result_large.cpp ---
namespace src_u0 {
// Server write trace result.

namespace TraceResults
{
using namespace ScriptNumeric;
struct Trace
{
    u8 pad[16];
    float hit[4];
    float normal[4];
    float fraction;
    int contents;
    bool allSolid, startSolid;
    u8 gap[14];
    u8 surface;
    u8 reserved;
    u16 flags;
    u8 gap2[4];
    float leftSolid;
    int group;
    u8 gap3[8];
    void* entity;
    int bone, hitbox;
};
struct Surfaces;
struct Methods
{
    void* pad[8];
    const char* (*Name)(Surfaces*, int);
};
struct Surfaces { Methods* methods; };
extern "C" Surfaces* g_surfaces_14171F278;
extern "C" void PushEntity_140B38340(VM*, void*);
extern "C" void PushVector_141061D30(VM*, const float*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void SetField_1410633B0(VM*, int);
extern "C" int g_key_142394D38;
extern "C" int g_key_142394D78;
extern "C" int g_key_142394BE8;
extern "C" int g_key_142394C88;
extern "C" int g_key_142394CC8;
extern "C" int g_key_142394C08;
extern "C" int g_key_142394D98;
extern "C" int g_key_142394C68;
extern "C" int g_key_142394C28;
extern "C" int g_key_142394CA8;
extern "C" int g_key_142394D58;
extern "C" int g_key_142394C48;
extern "C" int g_key_142394CE8;

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value value;
    value.tag = 0x5000002;
    value.object = nullptr;
    value.integer = n;
    PushValue(vm, value);
}

static FORCEINLINE void PushFloat(VM* vm, float n)
{
    Value value;
    value.tag = 0x5000004;
    value.object = nullptr;
    value.number = n;
    PushValue(vm, value);
}
}
using namespace TraceResults;

// @decomp va=0x140c488f0 symbol=WriteTraceResult_140C488F0 status=cleaned name=WriteTraceResult subsys=server_and_world
extern "C" DECOMP_NOINLINE void WriteTraceResult_140C488F0(VM* vm, const Trace* trace)
{
    bool sky = (trace->flags & 4) != 0;
    const char* surfaceName = g_surfaces_14171F278->methods->Name(g_surfaces_14171F278, trace->surface);
    PushEntity_140B38340(vm, trace->entity);
    SetField_1410633B0(vm, g_key_142394D38);
    PushVector_141061D30(vm, trace->hit);
    SetField_1410633B0(vm, g_key_142394D78);
    PushVector_141061D30(vm, trace->normal);
    SetField_1410633B0(vm, g_key_142394BE8);
    PushString_141061A50(vm, surfaceName, -1);
    SetField_1410633B0(vm, g_key_142394C88);
    PushInt(vm, trace->surface);
    SetField_1410633B0(vm, g_key_142394CC8);
    PushFloat(vm, trace->fraction);
    SetField_1410633B0(vm, g_key_142394C08);
    PushFloat(vm, trace->leftSolid);
    SetField_1410633B0(vm, g_key_142394D98);
    PushInt(vm, trace->group);
    SetField_1410633B0(vm, g_key_142394C68);
    PushInt(vm, trace->hitbox);
    SetField_1410633B0(vm, g_key_142394C28);
    PushBool_141061CD0(vm, trace->startSolid);
    SetField_1410633B0(vm, g_key_142394CA8);
    PushBool_141061CD0(vm, trace->allSolid);
    SetField_1410633B0(vm, g_key_142394D58);
    PushBool_141061CD0(vm, sky);
    SetField_1410633B0(vm, g_key_142394C48);
    PushInt(vm, trace->contents);
    SetField_1410633B0(vm, g_key_142394CE8);
}
} // namespace src_u0

// --- Merged from sw1_weapon_bodygroups_large.cpp ---
namespace src_u1 {
// Server set weapon body groups.

namespace ScriptBodyGroups
{
struct ModelHeader { u8 pad[0xec]; int bodyParts; };
struct Studio { void* pad; ModelHeader* header; };
struct Animating
{
    u8 pad[0xde];
    short modelIndex;
    u8 gap[0xef8];
    Studio* studio;
};
struct Entity;
struct Methods
{
    void* pad[49];
    Animating* (*AsAnimating)(Entity*);
};
struct Entity { Methods* methods; };
struct ModelInfo;
struct ModelMethods
{
    void* pad;
    void* (*GetModel)(ModelInfo*, int);
};
struct ModelInfo { ModelMethods* methods; };
struct Globals { u8 pad[0x3c]; int mode; };
struct Args { u8 pad[0x30]; int thirdType; };
struct VM { u8 pad[0x58]; Args* args; };
struct Shared { u8 pad[0x4250]; VM* current; };
struct ScriptVM { u8 pad[0x60]; Shared* shared; };
struct Script { void* pad; ScriptVM* vm; };
struct WeaponInfo;
struct WeaponMods
{
    u8 pad[0x1e8];
    u16 index;
    u8 gap[0x1150 - 0x1ea];
};

extern "C" ModelInfo* g_models_14D4EC360;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" WeaponInfo* FindWeapon_140C72F60(const char*);
extern "C" Script* GetScript_140C44B60(int);
extern "C" bool ParseMods_140C77A30(VM*, int, WeaponInfo*, u32*);
extern "C" bool CalcWeaponMods_140C76CE0(u32, WeaponInfo*, WeaponMods*, bool, bool, int);
extern "C" void LoadStudio_140B4F170(Animating*);
extern "C" void SetBodyGroup_140B4F520(Animating*, int, int);
extern "C" void ApplyBodyGroups_140B69A90(Animating*, Animating*, WeaponInfo*, WeaponMods*);

static FORCEINLINE Studio* GetStudio(Animating* entity)
{
    if (!entity->studio && g_models_14D4EC360->methods->GetModel(g_models_14D4EC360, entity->modelIndex))
        LoadStudio_140B4F170(entity);
    Studio* studio = entity->studio;
    return studio && studio->header ? studio : nullptr;
}
}
using namespace ScriptBodyGroups;

// @decomp va=0x140c47cd0 symbol=SetWeaponBodyGroups_140C47CD0 status=cleaned name=SetWeaponBodyGroups subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetWeaponBodyGroups_140C47CD0(
    Entity* entity, const char* weapon, void* mods)
{
    Animating* anim = entity->methods->AsAnimating(entity);
    if (!anim)
    {
        ReportError_1408DDB70("Entity does not support bodygroups.\n");
        return;
    }
    WeaponInfo* info = FindWeapon_140C72F60(weapon);
    if (!info)
        ReportError_1408DDB70("Unrecognized weapon classname '%s'.\n", weapon);

    u32 mask = 0;
    if (mods)
    {
        VM* vm = GetScript_140C44B60(0)->vm->shared->current;
        if (vm->args->thirdType != 0x08000040)
        {
            ReportError_1408DDB70("third parameter is not an array");
            return;
        }
        if (!ParseMods_140C77A30(vm, 4, info, &mask))
        {
            ReportError_1408DDB70("Invalid mod list; see console");
            return;
        }
    }

    WeaponMods settings;
    settings.index = 0xffff;
    int mode = g_globals_14D4EC368->mode;
    if (!CalcWeaponMods_140C76CE0(mask, info, &settings, mode == 3, mode == 2, 0))
    {
        ReportError_1408DDB70("CalcWeaponMods() failed.");
        return;
    }
    int count = GetStudio(anim)->header->bodyParts;
    for (int i = 0; i < count; ++i)
        SetBodyGroup_140B4F520(anim, i, 0);
    ApplyBodyGroups_140B69A90(nullptr, anim, info, &settings);
}
} // namespace src_u1

// --- Merged from sw1_weapon_setting_large.cpp ---
namespace src_u2 {
// Server read weapon setting.

namespace WeaponSettings
{
struct Field
{
    const char* name;
    u8 pad[12];
    u16 offset;
};
struct KeyValues;
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Resolve_1408DFF40(const char*);
extern "C" int Resolve_1408DFE40(const char*);
extern "C" int Resolve_1408DFEC0(const char*);
extern "C" int Resolve_1408DFDB0(const char*);
extern "C" int Resolve_1408E1CE0(const char*);
extern "C" int ParseFlags_140C71530(u16, const char*, const char*, const char*);
extern "C" int g_defaultFlags_14D4E6F60;
extern "C" void Warning_140464C60(const char*, ...);

template<int (*Resolve)(const char*)>
static FORCEINLINE void ReadEnum(KeyValues* data, Field* field, u8* dest)
{
    int& out = *reinterpret_cast<int*>(dest + field->offset);
    const char* value = GetString_140474AE0(data, field->name, "");
    out = Resolve(value);
    if (*value && out < 0)
        Warning_140464C60("Weapon has unknown \"%s\" setting \"%s\"\n", field->name, value);
}
}
using namespace WeaponSettings;

// @decomp va=0x140c75290 symbol=ReadWeaponSetting_140C75290 status=cleaned name=ReadWeaponSetting subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadWeaponSetting_140C75290(
    u16 id, KeyValues* data, Field* field, u8* dest, const char* weapon)
{
    switch (id)
    {
    case 125:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        if (*value)
        {
            out = Resolve_1408E1CE0(value);
            if (out < 0)
                Warning_140464C60("Weapon has invalid \"%s\" setting \"%s\"\n", field->name, value);
        }
        else
            out = 0;
        break;
    }
    case 144:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_140C71530(144, value, weapon, field->name);
        break;
    }
    case 145:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_140C71530(144, value, weapon, field->name);
        if (!out)
            out = g_defaultFlags_14D4E6F60;
        break;
    }
    case 146:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_140C71530(146, value, weapon, field->name);
        break;
    }
    case 207:
    case 391:
        ReadEnum<Resolve_1408DFF40>(data, field, dest);
        break;
    case 211:
        ReadEnum<Resolve_1408DFE40>(data, field, dest);
        break;
    case 407:
    case 408:
    case 412:
        ReadEnum<Resolve_1408DFDB0>(data, field, dest);
        break;
    case 418:
        ReadEnum<Resolve_1408DFEC0>(data, field, dest);
        break;
    }
}
} // namespace src_u2

// --- Merged from sw2_activate_dissolve_large.cpp ---
namespace src_u3 {
// Server CEntityDissolve helper: activate dissolve.

namespace
{
struct Vector { float x, y, z; };
struct Entity;
struct Methods
{
    void* prefix[0xf8 / 8];
    void (*SetParent)(Entity*, Entity*, int);
    void* gap[(0x2e8 - 0x100) / 8];
    bool (*IsPlayer)(Entity*);
    void* tail[(0x6f8 - 0x2f0) / 8];
    void (*Changed)(Entity*, void*);
};
struct Entity
{
    Methods* methods;
    unsigned handle;
    byte pad[0x38 - 0xc];
    void (*think)(Entity*);
    byte pad0[0x18];
    short index;
    byte reserved[0x68 - 0x5a];
    const char* model;
    void* extra;
    const char* className;
    byte gap[0xdc - 0x80];
    byte renderFx, mode;
    short modelIndex;
    byte color[4];
    byte pad1[0x230 - 0xe4];
    unsigned eflags, flags;
    const char* name;
    byte gap2[0x48c - 0x240];
    int health;
    byte pad2[9];
    byte dead;
    byte pad3[0x554 - 0x49a];
    Vector local;
    byte pad4[0x578 - 0x560];
    unsigned key;
    Entity* prev;
    Entity* next;
    byte pad5[0x5c0 - 0x590];
    unsigned effect;
    byte pad6[0xb10 - 0x5c4];
    float start;
    byte pad7[0xb38 - 0xb14];
    bool kill;
    int type;
    Vector origin;
    int magnitude;
    byte pad8[0xd00 - 0xb50];
    float dissolveTime;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
static FORCEINLINE void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
}

template<class T>
static FORCEINLINE void Assign(Entity* self, T& field, T value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}
struct ModelPrecache
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual int PrecacheModel(const char*) = 0;
    virtual u8 IsModelPrecached(const char*) = 0;
};

struct PrecacheSetting
{
    u8 reserved[0x6c];
    int m_nValue;
};

extern ModelPrecache* precache_14D4EC388;
extern u8 allowLatePrecache_14D4E6F1B;
extern PrecacheSetting* strictPrecache_14231B898;
extern void RaiseError_1408DDB70(const char*, ...);
extern u32 (*GetCurrentThreadId_141296978)();
extern u32 mainThreadId_1641E443C;
extern void RegisterModel_140CFD4C0(int);
static FORCEINLINE void DefaultModel()
{
    const char* pszModel = "sprites/blueglow1.vmt";
    if (!precache_14D4EC388->IsModelPrecached(pszModel))
    {
        if (!allowLatePrecache_14D4E6F1B && strictPrecache_14231B898->m_nValue != 0)
        {
            RaiseError_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                pszModel,
                "PrecacheModel",
                pszModel);
        }
        if (GetCurrentThreadId_141296978() != mainThreadId_1641E443C)
            return;
    }
    s32 idx = precache_14D4EC388->PrecacheModel(pszModel);
    if (idx != -1)
        RegisterModel_140CFD4C0(idx);
}

struct ModelInfo
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual int Lookup(const char*) = 0;
};
extern "C" ModelInfo* g_models_14D4EC360;
extern "C" void BaseActivate_140CFA810(Entity*);
extern "C" int PrecacheModel_140CFDCC0(const char*);
extern "C" void Warning_1408DDC70(const char*, ...);
extern "C" void SetModel_140B61940(Entity*, int);
extern "C" void DissolveThink_140D36620(Entity*);
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
}

// @decomp va=0x140d36160 symbol=ActivateDissolve_140D36160 status=cleaned name=CEntityDissolve::Activate subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateDissolve_140D36160(Entity* self)
{
    BaseActivate_140CFA810(self);
    if (!self->model)
        DefaultModel();
    else
        PrecacheModel_140CFDCC0(self->model);
    const char* model = self->model ? self->model : "";
    int index = g_models_14D4EC360->Lookup(model);
    if (index < 0)
        Warning_1408DDC70("%i/%s - %s:  UTIL_SetModel:  modelname '%s' is not precached\n",
                          self->index != -1 ? self->index : 0, self->name ? self->name : "",
                          self->className ? self->className : "", model);
    else
        SetModel_140B61940(self, index);
    Assign(self, self->mode, byte(1));
    Assign(self, self->color[0], byte(255));
    Assign(self, self->color[1], byte(255));
    Assign(self, self->color[2], byte(255));
    Assign(self, self->color[3], byte(255));
    Assign(self, self->renderFx, byte(0));
    self->think = DissolveThink_140D36620;
    if (g_server_14D4EC368->time > self->start)
        DissolveThink_140D36620(self);
    else
        SetNextThink_140B5CEC0(self, g_server_14D4EC368->time + 0.01f, nullptr);
}
} // namespace src_u3

// --- Merged from sw2_anim_event_restore_large.cpp ---
namespace src_u4 {
// Server CUtlVectorDataOps helper: restore weapon anim events.

using namespace VectorDataOps;

struct FixedVector { u8 data[0x4100]; s64 size; };
extern "C" Map DataMap_141727130;

// @decomp va=0x140d21280 symbol=RestoreWeaponAnimEvents_140D21280 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" __declspec(noinline) void RestoreWeaponAnimEvents_140D21280(void*, FixedVector** info, Restore* restore)
{
    FixedVector* v = *info;
    Field field;
    InitField<10, &DataMap_141727130>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    s64& size = v->size;
    s64 n = count;
    size = 0;
    if (n)
        size = n;
    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->data + static_cast<intptr_t>(i) * 0x104, &map);
}
} // namespace src_u4

// --- Merged from sw2_append_chain_large.cpp ---
namespace src_u5 {
// Server append chain.

namespace
{
struct Node
{
    Node* freeNext;
    u64 data;
    int id;
    byte reserved[12];
    unsigned flags;
    Node* next;
    Node* previous;

    FORCEINLINE void Link(Node* other)
    {
        if (next)
            next->previous = nullptr;
        next = other;
        if (other)
        {
            if (other->previous)
                other->previous->next = nullptr;
            next->previous = this;
        }
    }

    FORCEINLINE Node* Tail()
    {
        Node* tail = this;
        while (tail->next)
            tail = tail->next;
        return tail;
    }
};
extern "C" Node* g_Free_1423A4440;
extern "C" int g_Count_1423A442C;
}

// @decomp va=0x140cbcc10 symbol=AppendChain_140CBCC10 status=cleaned name=AppendChain subsys=server_and_world
extern "C" DECOMP_NOINLINE void AppendChain_140CBCC10(Node* head, Node* other)
{
    Node* tail = head->Tail();
    tail->flags &= ~8u;
    if (tail->id != -1 && tail->id == other->id)
    {
        Node* next = other->next;
        if (other->next)
            other->next->previous = other->previous;
        if (other->previous)
            other->previous->next = other->next;
        --g_Count_1423A442C;
        other->freeNext = g_Free_1423A4440;
        g_Free_1423A4440 = other;
        tail->Link(next);
    }
    else
    {
        tail->Link(other);
    }
    tail->Tail()->flags |= 8;
}
} // namespace src_u5

// --- Merged from sw2_assault_behavior_large.cpp ---
namespace src_u6 {
// Server AI get assault behavior.
namespace AssaultBehaviorList
{
struct Behavior
{
    void** methods;
    char pad[0x41];
    bool enabled;
};
struct NPC
{
    void** methods;
    char pad[0x5a08 - 8];
    Behavior* current;
    Behavior** list;
    char pad2[0x10];
    int count;
    char pad3[4];
    bool consulted;
    char pad4[0x5a6c - 0x5a31];
    int state;
};
using List = Behavior** (*)(NPC*);
using Count = int (*)(NPC*);
using Check = bool (*)(Behavior*);
using Start = void (*)(Behavior*);
using Select = int (*)(Behavior*);
using Handle = bool (*)(Behavior*, const char*, const char*);
extern bool BaseHandle_140B5B2E0(NPC*, const char*, const char*);
extern int BaseSelect_140EDC5B0(NPC*);
extern char behaviorType_142897D80[];
extern char assaultType_142898288[];
extern void* DynamicCast_14119FA5C(void*, int, void*, void*, int);
}
using namespace AssaultBehaviorList;

// @decomp va=0x140d10580 symbol=AI_GetAssaultBehavior_140D10580 status=cleaned name=AI_GetAssaultBehavior subsys=server_and_world
extern "C" __declspec(noinline) bool AI_GetAssaultBehavior_140D10580(NPC* self, Behavior** __restrict output)
{
    Behavior** list = reinterpret_cast<List>(self->methods[415])(self);
    *output = nullptr;
    for (int i = 0; i < reinterpret_cast<Count>(self->methods[416])(self); ++i)
    {
        *output = static_cast<Behavior*>(DynamicCast_14119FA5C(list[i], 0, behaviorType_142897D80, assaultType_142898288, 0));
        if (*output)
            return true;
    }
    return false;
}
} // namespace src_u6

// --- Merged from sw2_attachment_angles_large.cpp ---
namespace src_u7 {
// Server VScript binding for attachment angles.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
extern const char g_AttachmentError_1413B2F08[];
extern "C" bool GetAttachment_140CC8140(void*, int, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);

// @decomp va=0x140d247a0 symbol=SQ_AttachmentAngles_140D247A0 status=cleaned name=SQ_AttachmentAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_AttachmentAngles_140D247A0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    static Matrix transform;
    static Vector value;
    if (!GetAttachment_140CC8140(entity, index, &transform))
        ScriptError_1408DDB70(g_AttachmentError_1413B2F08, index);
    MatrixAngles_14042AAA0(&transform, &value);
    Value result;
    result.type = 0x40000;
    float* data = reinterpret_cast<float*>(&result);
    data[1] = value.x;
    data[2] = value.y;
    data[3] = value.z;
    return Push(vm, result);
}
} // namespace src_u7

// --- Merged from sw2_base_factory_large.cpp ---
namespace src_u8 {
// Server entity factory instantiation helper.

namespace ServerFactory
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*Destroy)(Entity*, int);
        void* reserved[23];
        bool (*Init)(Entity*, const char*);
    }* methods;
};

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

}

using namespace ServerFactory;
extern "C" Entity* ConstructEntity_140CE3770(void*, bool);

// @decomp va=0x140d0fd50 symbol=CreateServerEntity_140D0FD50 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D0FD50(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = storage ? ConstructEntity_140CE3770(storage, false) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
} // namespace src_u8

// --- Merged from sw2_bind_player_large.cpp ---
namespace src_u9 {
// Server bind player.

namespace PlayerNetworkValues
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


struct Entry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Entry g_entries_14241F1A8[];

static FORCEINLINE u8* BoundPlayer(u32 handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    auto& slot = g_entries_14241F1A8[u16(handle)];
    if (slot.serial == handle >> 16)
        return slot.entity;
    return nullptr;
}

template<class T>
static FORCEINLINE T& Field(u8* entity, size_t offset)
{
    return *reinterpret_cast<T*>(entity + offset);
}

struct Message
{
    byte header[9];
    char text[271];
};
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void Report_141057610(void*, const char*);
extern void* g_VM_14D4EA680;
}
using namespace PlayerNetworkValues;

// @decomp va=0x140d07440 symbol=BindPlayer_140D07440 status=cleaned name=BindPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE void BindPlayer_140D07440(u8* entity, u8* player)
{
    using Test = bool (*)(u8*);
    if (player && (*reinterpret_cast<Test**>(player))[0x2e8 / 8](player))
    {
        if (BoundPlayer(Field<u32>(entity, 0x620)) != player)
        {
            NetworkStateChanged(entity);
            Field<u32>(entity, 0x620) = Field<u32>(player, 8);
        }
    }
    else
    {
        Message msg;
        Report_141057610(g_VM_14D4EA680, Format_140222110(&msg, "entity handle isn't a player\n")->text);
    }
}
} // namespace src_u9

// --- Merged from sw2_cascade_spawn_large.cpp ---
namespace src_u10 {
// Server CCascadeLight cascade light spawn.

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct CascadeLight;
struct Methods
{
    void* slots[24];
    void (*precache)(CascadeLight*);
};
struct CascadeLight
{
    Methods* methods;
    byte pad[0x58 - 8];
    short index;
    byte reserved[0x328 - 0x5a];
    byte collision[0xb28 - 0x328];
    bool enabled;
    bool startDisabled;

    template<class T>
    FORCEINLINE void Set(T& target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void Update_140D46650(CascadeLight*);
extern "C" void Finish_140CFA810(CascadeLight*);
}

// @decomp va=0x140d465a0 symbol=CascadeLightSpawn_140D465A0 status=cleaned name=CCascadeLight::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CascadeLightSpawn_140D465A0(CascadeLight* self)
{
    self->methods->precache(self);
    SetSolid_140B72690(self->collision, 0);
    if (self->startDisabled)
        self->Set(self->enabled, false);
    else
        self->Set(self->enabled, true);
    Update_140D46650(self);
    Finish_140CFA810(self);
}
} // namespace src_u10

// --- Merged from sw2_cell_proxy_large.cpp ---
namespace src_u11 {
// Server send cell x, send cell y, and send cell z.

namespace ServerCell
{
struct State
{
    byte reserved[4];
    bool valid;
    byte gap[0xd0 - 5];
    int cell[3];
};
struct Provider
{
    virtual void Reserved() = 0;
    virtual State* Get() = 0;
};
struct Entity
{
    byte base[0x22c];
    unsigned flags;
    byte gap[0x308 - 0x230];
    byte mode;
};
extern bool g_Enabled_14D4EBF4C;
extern Provider* g_Provider_14238DC98;
extern void Update_140D03560(Entity*, State*);

template<int axis>
static FORCEINLINE void Send(Entity* entity, const int* value, int* out)
{
    if (g_Enabled_14D4EBF4C && entity->mode == 3 && (byte(entity->flags >> 2) & 1))
    {
        State* state;
        if (!g_Provider_14238DC98)
            state = nullptr;
        else
            state = g_Provider_14238DC98->Get();
        Update_140D03560(entity, state);
        if (state->valid)
        {
            *out = state->cell[axis];
            return;
        }
    }
    *out = *value;
}
}
using namespace ServerCell;

// @decomp va=0x140ce0880 symbol=SendCellX_140CE0880 status=cleaned name=SendCellX subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendCellX_140CE0880(void*, Entity* entity, const int* value, int* out)
{
    Send<0>(entity, value, out);
}

// @decomp va=0x140ce0910 symbol=SendCellY_140CE0910 status=cleaned name=SendCellY subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendCellY_140CE0910(void*, Entity* entity, const int* value, int* out)
{
    Send<1>(entity, value, out);
}

// @decomp va=0x140ce09a0 symbol=SendCellZ_140CE09A0 status=cleaned name=SendCellZ subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendCellZ_140CE09A0(void*, Entity* entity, const int* value, int* out)
{
    Send<2>(entity, value, out);
}
} // namespace src_u11

// --- Merged from sw2_copy_keyvalues_large.cpp ---
namespace src_u12 {
// Server copy generic key values.

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
static IMemAlloc* g_pMemAlloc;
}
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

struct GenericKV { const char* name; const char* value; };
struct EntityKV { byte pad[0x20]; u32 count; GenericKV* pairs; };
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void* CopyMemory_14119E100(void*, const void*, size_t);

// @decomp va=0x140d07390 symbol=CopyGenericKeyValues_140D07390 status=cleaned name=CopyGenericKeyValues subsys=server_and_world
extern "C" DECOMP_NOINLINE void CopyGenericKeyValues_140D07390(EntityKV* self, const EntityKV* other)
{
    if (!other)
        return ReportError_1408DDB70("No other entity given\n");
    if (self->count)
        return ReportError_1408DDB70("Entity already has generic key values set\n");

    size_t bytes = sizeof(GenericKV) * other->count;
    self->pairs = static_cast<GenericKV*>(MemAlloc()->Alloc(bytes));
    CopyMemory_14119E100(self->pairs, other->pairs, bytes);
    self->count = other->count;
}
} // namespace src_u12

// --- Merged from sw2_entity_140D19680_large.cpp ---
namespace src_u13 {
// Server VScript binding for get index.

using namespace ScriptNumeric;
// @decomp va=0x140d19680 symbol=SQ_GetIndex status=cleaned name=SQ_GetIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetIndex(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    short& index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    int value = 0;
    if (index != -1)
        value = index;
    result.integer = value;
    return Push(vm, result);
}
} // namespace src_u13

// --- Merged from sw2_entity_140D19730_large.cpp ---
namespace src_u14 {
// Server VScript binding for get network index.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_NoIndex_14150A650[];
// @decomp va=0x140d19730 symbol=SQ_GetNetworkIndex status=cleaned name=SQ_GetNetworkIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetNetworkIndex(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    short& index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    if (index == -1)
        ScriptError_1408DDB70(g_NoIndex_14150A650);
    int value = 0;
    if (index != -1)
        value = index;
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
} // namespace src_u14

// --- Merged from sw2_entity_140D23EB0_large.cpp ---
namespace src_u15 {
// Server VScript binding for get body group.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_NoBodyGroup_141432DF0[];
extern "C" int GetBodyGroup_140B4F470(void*, const char*);
// @decomp va=0x140d23eb0 symbol=SQ_GetBodyGroup status=cleaned name=SQ_GetBodyGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetBodyGroup(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* name = vm->args[1].stringObject + 0x40;
    int value;
    if (name && *name)
        value = GetBodyGroup_140B4F470(receiver, name);
    else
    {
        ScriptError_1408DDB70(g_NoBodyGroup_141432DF0);
        value = -1;
    }
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = value;
    return Push(vm, result);
}
} // namespace src_u15

// --- Merged from sw2_entity_locks_large.cpp ---
namespace src_u16 {
// Server allocate entity locks.

namespace
{
struct Lock
{
    u64 criticalSection[5];
    u32 owner;
    u16 depth;
    bool locked;
};
static_assert(sizeof(Lock) == 48, "Lock layout");

struct Allocator
{
    virtual void Unused() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, unsigned long);

extern "C" Lock** g_Locks_14D4EC350;
extern "C" Lock** g_Locks_14D4EB6E8;
extern "C" Lock** g_Locks_14D4EBF20;
extern "C" Lock** g_Locks_14D4EB6F8;
static const int MaxEntries = 16384;

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc->Alloc(size);
}

static FORCEINLINE Lock* CreateLock()
{
    Lock* lock = static_cast<Lock*>(Allocate(sizeof(Lock)));
    if (lock)
    {
        InitializeCriticalSectionAndSpinCount(lock->criticalSection, 4000);
        lock->depth = 0;
        lock->owner = 0;
        lock->locked = false;
        return lock;
    }
    return nullptr;
}
}

// @decomp va=0x140ce02b0 symbol=AllocateEntityLocks status=cleaned name=AllocateEntityLocks subsys=server_and_world
extern "C" DECOMP_NOINLINE void AllocateEntityLocks()
{
    if (g_Locks_14D4EC350)
        return;
    g_Locks_14D4EC350 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    g_Locks_14D4EB6E8 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    g_Locks_14D4EBF20 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    g_Locks_14D4EB6F8 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    for (int i = 0; i < MaxEntries; ++i)
    {
        g_Locks_14D4EC350[i] = CreateLock();
        g_Locks_14D4EB6E8[i] = CreateLock();
        g_Locks_14D4EBF20[i] = CreateLock();
        g_Locks_14D4EB6F8[i] = CreateLock();
    }
}
} // namespace src_u16

// --- Merged from sw2_find_target_large.cpp ---
namespace src_u17 {
// Server find target.

namespace
{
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


static FORCEINLINE byte Lower(byte value)
{
    return byte(value - 'A') <= 25 ? byte(value + 32) : value;
}

static DECOMP_NOINLINE bool Matches_140CE36B0(const char* pattern, const char* value)
{
    while (*value && *pattern)
    {
        if (*value != *pattern && Lower(*value) != Lower(*pattern))
            break;
        ++value;
        ++pattern;
    }
    if (!*pattern)
        return !*value;
    if (*pattern != '*')
        return false;
    while (*pattern == '*')
        ++pattern;
    if (!*pattern)
        return true;
    while (*value)
    {
        if (Matches_140CE36B0(pattern, value))
            return true;
        ++value;
    }
    return false;
}

struct Entity
{
    struct Methods
    {
        void* pad[0x230 / 8];
        bool (*IsAI)(Entity*);
        void* gap[(0x2e8 - 0x238) / 8];
        bool (*IsPlayer)(Entity*);
    } *methods;
    int handle;
    byte reserved[0x78 - 12];
    const char* className;
    byte gap[0x238 - 0x80];
    const char* name;
};
struct Entry
{
    Entity* entity;
    byte reserved[16];
    Entry* next;
    byte pad[16];
};
struct Slots { byte pad[0x3c040]; Entity* items[1]; };
struct Globals { byte pad[0x78]; Slots* slots; };
struct Context { byte pad[0x6c]; int index; };
extern "C" Context* g_context_1423A4CC8;
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" Entry* g_First_14271F1A8;
extern "C" Entity* Current_140DC23C0(Entity*, int);
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE Entity* Next(Entity* previous)
{
    Entry* entry;
    if (!previous)
        entry = g_First_14271F1A8;
    else
    {
        unsigned index = previous->handle == -1 ? 0xffffu : previous->handle & 0xffffu;
        entry = &g_Entries_14241F1A8[index];
        if (!entry)
            return nullptr;
        entry = entry->next;
    }
    return entry ? entry->entity : nullptr;
}

static FORCEINLINE bool Match(Entity* entity, const char* name)
{
    const char* target = entity->name;
    if (target && (target == name || (!Compare_140466D30("!player", name)
        ? entity->methods->IsPlayer(entity) : Matches_140CE36B0(name, target))))
        return true;
    const char* cls = entity->className;
    return cls && (cls == name || Matches_140CE36B0(name, cls));
}
}

// @decomp va=0x140d304c0 symbol=FindTarget_140D304C0 status=cleaned name=FindTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* FindTarget_140D304C0(Entity* player, const char* name, Entity* previous)
{
    if (!Compare_140466D30(name, ""))
    {
        if (previous)
            return nullptr;
        return player ? Current_140DC23C0(player, g_context_1423A4CC8->index) : nullptr;
    }
    int index = ParseInt_1411ADD80(name);
    if (index > 0)
    {
        if (previous)
            return nullptr;
        return short(index) == -1 ? nullptr : g_server_14D4EC368->slots->items[short(index)];
    }
    if (!Compare_140466D30(name, "ai"))
    {
        while ((previous = Next(previous)) != nullptr)
            if (previous->methods->IsAI(previous))
                return previous;
    }
    else
    {
        while ((previous = Next(previous)) != nullptr)
            if (Match(previous, name))
                return previous;
    }
    return nullptr;
}
} // namespace src_u17

// --- Merged from sw2_find_weapon_large.cpp ---
namespace src_u18 {
// Server VScript binding for find weapon.

namespace ServerWeaponQuery
{
using namespace ScriptBinding;
struct Weapon { byte pad[0x2948]; u16 index; };
struct Data { byte pad[0x264]; int type; };
struct Record { byte pad[16]; Data* data; };
struct Slot { Weapon* weapon; unsigned serial; byte pad[36]; };
struct Entity;
struct Methods
{
    void* reserved[323];
    bool (*test)(Entity*, Weapon*, int);
};
struct Entity
{
    Methods* methods;
    byte pad[0x1690 - 8];
    unsigned handles[9];
};
extern Slot g_Slots_14241F1A8[];
extern Record* g_Records_142391238;
extern void PushEntity_140B38440(VM*, Weapon*);

static FORCEINLINE Weapon* Find(Entity* entity)
{
    for (s64 i = 0; i < 9; ++i)
    {
        int index = int(i);
        if (unsigned(index) >= 9)
            continue;
        unsigned handle = entity->handles[index];
        if (handle == 0xffffffff)
            continue;
        Slot& slot = g_Slots_14241F1A8[u16(handle)];
        if (slot.serial != handle >> 16)
            continue;
        Weapon* weapon = slot.weapon;
        if (weapon && g_Records_142391238[weapon->index].data->type == 1 && entity->methods->test(entity, weapon, 0))
            return weapon;
    }
    return nullptr;
}
}
using namespace ServerWeaponQuery;

// @decomp va=0x140d20f70 symbol=SQ_FindWeapon_140D20F70 status=cleaned name=SQ_FindWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_FindWeapon_140D20F70(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushEntity_140B38440(vm, Find(static_cast<Entity*>(receiver)));
    return Finish(vm, 1);
}
} // namespace src_u18

// --- Merged from sw2_global_tree_large.cpp ---
namespace src_u19 {
// Server new global node.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    char data[16];
    int value;
    int reserved;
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
    Iterator First() const { return !Valid(0) ? Iterator(0xffff) : Iterator(0); }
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

static Tree g_Tree_1423A3740 = { nullptr, nullptr, 0, 0, 0xffff, 0, 0xffff, 0xffff, nullptr };

// @decomp va=0x140d28190 symbol=NewGlobalNode_140D28190 status=cleaned name=NewGlobalNode subsys=server_and_world
extern "C" Index NewGlobalNode_140D28190()
{
    Tree* tree = &g_Tree_1423A3740;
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
    _ReadWriteBarrier();
    tree->memory[index].value = -1;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_u19

// --- Merged from sw2_grenade_restore_large.cpp ---
namespace src_u20 {
// Server CUtlVectorDataOps helper: restore shared grenade weapons.

using namespace VectorDataOps;

struct FixedVector { u8 data[80]; s64 size; };
extern "C" Map DataMap_14172AFC0;

// @decomp va=0x140d26da0 symbol=RestoreSharedGrenadeWeapons_140D26DA0 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" __declspec(noinline) void RestoreSharedGrenadeWeapons_140D26DA0(void*, FixedVector** info, Restore* restore)
{
    FixedVector* v = *info;
    Field field;
    InitField<10, &DataMap_14172AFC0>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    s64& size = v->size;
    s64 n = count;
    size = 0;
    if (n)
    {
        size = n;
        for (s64 i = 0; i < n; ++i)
            *reinterpret_cast<int*>(v->data + i * 16 + 8) = -1;
    }
    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->data + static_cast<intptr_t>(i) * 16, &map);
}
} // namespace src_u20

// --- Merged from sw2_handle_restore_large.cpp ---
namespace src_u21 {
// Server CUtlVectorDataOps helper: AI restore handles.

using namespace VectorDataOps;

extern "C" void GrowStorage_1401E9C50(DynamicVector*, s64);

static DECOMP_FORCEINLINE void GrowIntegers(DynamicVector* v, int n)
{
    s64 capacity = *reinterpret_cast<s64*>(v->storage + 8);
    s64 need = v->size + n - capacity;
    if (need > 0)
        GrowStorage_1401E9C50(v, need);
    v->size += n;
}

// @decomp va=0x140d26850 symbol=AI_RestoreHandles_140D26850 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" __declspec(noinline) void AI_RestoreHandles_140D26850(void*, DynamicVector** info, Restore* restore)
{
    RestoreValues<13, 4, GrowIntegers>(info, restore);
}
} // namespace src_u21

// --- Merged from sw2_helicopter_enemy_large.cpp ---
namespace src_u22 {
// Server CBaseHelicopter helper: update helicopter enemy.

namespace Helicopter
{
struct Entity;
struct Methods
{
    void* reserved[127];
    void* (*getEnemy)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte base[0x5a34 - 8];
    unsigned flags;
    byte reserved[0x6760 - 0x5a38];
    float targetTime, acquiredTime;
};
struct Globals { byte pad[16]; float time; };
extern Globals* g_Globals_14D4EC368;
extern void* ChooseEnemy_140E9A890(Entity*);
extern void SetEnemy_140EA3E40(Entity*, void*, bool);
extern void ChangeState_140E8F860(Entity*, int);
}
using namespace Helicopter;

// @decomp va=0x140d2f640 symbol=UpdateHelicopterEnemy_140D2F640 status=cleaned name=CBaseHelicopter::vfunc_484 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool UpdateHelicopterEnemy_140D2F640(Entity* entity)
{
    void* enemy = ChooseEnemy_140E9A890(entity);
    if (enemy != entity->methods->getEnemy(entity))
    {
        if (enemy)
        {
            SetEnemy_140EA3E40(entity, enemy, true);
            entity->targetTime = entity->acquiredTime = g_Globals_14D4EC368->time;
        }
        else
        {
            SetEnemy_140EA3E40(entity, nullptr, true);
            ChangeState_140E8F860(entity, 2);
        }
        return true;
    }
    entity->flags &= ~0x40000000u;
    return false;
}
} // namespace src_u22

// --- Merged from sw2_highlight_140D15EC0_large.cpp ---
namespace src_u23 {
// Server script get highlight.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d15ec0 symbol=Script_GetHighlight_140D15EC0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D15EC0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) <= 7)
        value = ((reinterpret_cast<volatile unsigned*>(static_cast<u8*>(entity) + 0x1e0)[index] >> 24) & 63);
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}
} // namespace src_u23
