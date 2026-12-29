// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client handle helpers: entity handle resolution, observer queries, and script slots.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

namespace HandleQuery
{
struct Entity;
struct Entry
{
    Entity* entity;
    u32 serial;
    u8 reserved[20];
};
static_assert(sizeof(Entry) == 0x20, "Unexpected client entity list stride");
struct Handle
{
    union { u32 raw; struct { u16 index, serial; }; };
};
extern Entry g_entries_141F33F58[];
extern Handle g_handle_141732B04;
extern Handle g_handle_14172E9CC;
extern Handle g_handle_1418751F8;
extern Handle g_handle_141871808;

static FORCEINLINE Entity* Resolve(u32 raw)
{
    // Materialize the packed handle once before splitting index and serial.
    u32 handle;
    _addcarry_u32(0, raw, 0, &handle);
    if (handle != 0xffffffff)
    {
        Entry& entry = g_entries_141F33F58[u16(handle)];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE Entity* ResolveGlobal(const Handle& handle)
{
    u32 raw = handle.raw;
    if (raw != 0xffffffff)
    {
        Entry& entry = g_entries_141F33F58[u16(raw)];
        if (entry.serial == handle.serial)
            return entry.entity;
    }
    return nullptr;
}

struct Instance
{
    u8 pad[8];
    struct Data { u8 reserved[0x28]; u32 handles[3]; }* data;
};

struct Observer;
struct Methods { void* pad[0xaa]; void (*update)(Observer*); };
struct Observer { Methods* methods; };

extern "C" const SQTypeTag g_instanceType_142317F20;
extern "C" const char g_invalidInstance_14143F260[];
extern "C" const char g_invalidIndex_14145B828[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void SQ_PushEntity_1405A90B0(VM*, Entity*);
extern "C" int GetMode_14066D190(Entity*);
extern "C" Observer* GetTarget_14066CF20(Entity*);
}

using namespace HandleQuery;

// @decomp va=0x14082aff0 symbol=Script_GetInstanceEntity_82AFF0 status=cleaned name=Script_GetInstanceEntity_82AFF0 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Script_GetInstanceEntity_82AFF0(Value* obj)
{
    if (obj)
    {
        auto* instance = static_cast<Instance*>(CastType(obj, obj, &g_instanceType_142317F20));
        if (instance)
            return Resolve(instance->data->handles[1]);
    }
    ScriptError_1408DDB70(g_invalidInstance_14143F260);
    return nullptr;
}

// @decomp va=0x14082b050 symbol=Script_GetInstanceEntity_82B050 status=cleaned name=Script_GetInstanceEntity_82B050 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Script_GetInstanceEntity_82B050(Value* obj)
{
    if (obj)
    {
        auto* instance = static_cast<Instance*>(CastType(obj, obj, &g_instanceType_142317F20));
        if (instance)
            return Resolve(instance->data->handles[0]);
    }
    ScriptError_1408DDB70(g_invalidInstance_14143F260);
    return nullptr;
}

// @decomp va=0x14082b0b0 symbol=Script_GetInstanceEntity_82B0B0 status=cleaned name=Script_GetInstanceEntity_82B0B0 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Script_GetInstanceEntity_82B0B0(Value* obj)
{
    if (obj)
    {
        auto* instance = static_cast<Instance*>(CastType(obj, obj, &g_instanceType_142317F20));
        if (instance)
            return Resolve(instance->data->handles[2]);
    }
    ScriptError_1408DDB70(g_invalidInstance_14143F260);
    return nullptr;
}

// @decomp va=0x1408f9820 symbol=Script_PushGlobalEntity_8F9820 status=cleaned name=Script_PushGlobalEntity_8F9820 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_PushGlobalEntity_8F9820(VM* vm)
{
    SQ_PushEntity_1405A90B0(vm, ResolveGlobal(g_handle_141732B04));
    return Finish(vm, 1);
}

// @decomp va=0x1408f9890 symbol=Script_PushGlobalEntity_8F9890 status=cleaned name=Script_PushGlobalEntity_8F9890 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_PushGlobalEntity_8F9890(VM* vm)
{
    SQ_PushEntity_1405A90B0(vm, ResolveGlobal(g_handle_14172E9CC));
    return Finish(vm, 1);
}

// @decomp va=0x1408fc510 symbol=Script_PushGlobalEntity_8FC510 status=cleaned name=Script_PushGlobalEntity_8FC510 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_PushGlobalEntity_8FC510(VM* vm)
{
    SQ_PushEntity_1405A90B0(vm, ResolveGlobal(g_handle_1418751F8));
    return Finish(vm, 1);
}

// @decomp va=0x140678270 symbol=Client_GetObservedEntity_678270 status=cleaned name=Client_GetObservedEntity_678270 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Client_GetObservedEntity_678270(Entity* self)
{
    if (GetMode_14066D190(self) == 5)
    {
        Observer* target = GetTarget_14066CF20(self);
        if (target)
            target->methods->update(target);
    }
    return Resolve(*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x2854));
}

// @decomp va=0x140869cb0 symbol=Client_GetObservedEntity_869CB0 status=cleaned name=Client_GetObservedEntity_869CB0 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Client_GetObservedEntity_869CB0(Entity* self)
{
    if (GetMode_14066D190(self) == 5)
    {
        Observer* target = GetTarget_14066CF20(self);
        if (target)
            target->methods->update(target);
    }
    return Resolve(*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x2848));
}

// @decomp va=0x140875d80 symbol=Script_GetEntitySlot_875D80 status=cleaned name=Script_GetEntitySlot_875D80 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Script_GetEntitySlot_875D80(u8* self, int index)
{
    if (unsigned(index) <= 12)
        return Resolve(reinterpret_cast<u32*>(self + 0xba8)[index]);
    ScriptError_1408DDB70(g_invalidIndex_14145B828, index, 13);
    return nullptr;
}

// @decomp va=0x14087a5b0 symbol=Script_GetEntitySlot_87A5B0 status=cleaned name=Script_GetEntitySlot_87A5B0 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Script_GetEntitySlot_87A5B0(u8* self, int index)
{
    if (unsigned(index) <= 7)
        return Resolve(reinterpret_cast<u32*>(self + 0xa08)[index]);
    ScriptError_1408DDB70(g_invalidIndex_14145B828, index, 8);
    return nullptr;
}

// @decomp va=0x14087ac60 symbol=Client_IsGlobalEntity_87AC60 status=cleaned name=Client_IsGlobalEntity_87AC60 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_IsGlobalEntity_87AC60(Entity* self)
{
    return self == ResolveGlobal(g_handle_1418751F8);
}

// @decomp va=0x14087aca0 symbol=Client_IsGlobalEntity_87ACA0 status=cleaned name=Client_IsGlobalEntity_87ACA0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_IsGlobalEntity_87ACA0(Entity* self)
{
    return self == ResolveGlobal(g_handle_141871808);
}

namespace HandleQuery
{
struct EntityMethods
{
    void* reserved[102];
    u64 (*query102)(Entity*, void*);
    bool (*query103)(Entity*, void*);
};
struct Renderable;
struct RenderMethods
{
    void* reserved[14];
    u64 (*query14)(Renderable*, void*);
};
struct Renderable { RenderMethods* methods; };
struct Entity
{
    EntityMethods* methods;
    u8 pad[8];
    Renderable renderable;
};

static FORCEINLINE Entity* ResolveField(u8* self, size_t offset)
{
    return Resolve(*reinterpret_cast<u32*>(self + offset));
}

extern "C" u64 BaseQuery102_140618120(u8*, void*);
extern "C" u64 BaseQuery14_1405F0D90(u8*, void*);
extern "C" u64 QueryRenderable_140A5E5E0(Renderable*, void*);
extern "C" void* GetRelated_140A13FF0(Entity*);
extern "C" Entity* GetFallback_14085E8C0(u8*, int);
}

// @decomp va=0x140625f30 symbol=Client_GetEnabledEntity_625F30 status=cleaned name=Client_GetEnabledEntity subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Client_GetEnabledEntity_625F30(u8* self)
{
    Entity* entity = ResolveField(self, 0xa00);
    if (entity && reinterpret_cast<u8*>(entity)[0x3a92])
        return entity;
    return nullptr;
}

// @decomp va=0x140626aa0 symbol=ViewmodelAttachment_Query102_626AA0 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_102 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 ViewmodelAttachment_Query102_626AA0(u8* self, void* arg)
{
    Entity* entity = ResolveField(self, 0x118);
    if (entity)
        return entity->methods->query102(entity, arg);
    return BaseQuery102_140618120(self, arg);
}

// @decomp va=0x140626af0 symbol=ViewmodelAttachment_Query103_626AF0 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_103 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ViewmodelAttachment_Query103_626AF0(u8* self, void* arg)
{
    Entity* entity = ResolveField(self, 0x118);
    if (entity)
        return entity->methods->query103(entity, arg);
    return (self[0x750] & 1) != 0;
}

// @decomp va=0x140626b40 symbol=ViewmodelAttachment_Query14_626B40 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_14 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 ViewmodelAttachment_Query14_626B40(u8* self, void* arg)
{
    Entity* entity = ResolveField(self, 0x108);
    if (entity)
        return entity->renderable.methods->query14(&entity->renderable, arg);
    return BaseQuery14_1405F0D90(self, arg);
}

// @decomp va=0x140627770 symbol=BaseViewModel_Query14_627770 status=cleaned name=C_BaseViewModel::vfunc_14 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 BaseViewModel_Query14_627770(u8* self, void* arg)
{
    Entity* entity = ResolveField(self, 0x1ab4);
    if (entity)
        return QueryRenderable_140A5E5E0(&entity->renderable, arg);
    return BaseQuery14_1405F0D90(self, arg);
}

// @decomp va=0x14085e9b0 symbol=Client_GetEntityOrFallback_85E9B0 status=cleaned name=Client_GetEntityOrFallback subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Client_GetEntityOrFallback_85E9B0(u8* self)
{
    Entity* entity = ResolveField(self, 0x1d14);
    if (entity)
        return entity;
    return GetFallback_14085E8C0(self, 0);
}

// @decomp va=0x140869d50 symbol=Client_HasRelatedEntity_869D50 status=cleaned name=Client_HasRelatedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_HasRelatedEntity_869D50(u8* self)
{
    Entity* entity = ResolveField(self, 0x2998);
    if (entity)
        return GetRelated_140A13FF0(entity) != nullptr;
    return false;
}

// @decomp va=0x140869da0 symbol=Client_GetRelatedFlag_869DA0 status=cleaned name=Client_GetRelatedFlag subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_GetRelatedFlag_869DA0(u8* self)
{
    if (ResolveField(self, 0x2998))
        return *reinterpret_cast<bool*>(self + 0x2a18);
    return false;
}

// @decomp va=0x14086d0d0 symbol=Client_GetActiveLink_86D0D0 status=cleaned name=Client_GetActiveLink subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* Client_GetActiveLink_86D0D0(u8* self)
{
    if (self[0x2800])
        return ResolveField(self, 0x27d8);
    return nullptr;
}
