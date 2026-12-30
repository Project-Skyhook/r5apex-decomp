// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_numeric.h"

// --- Merged from zqce_dispatch.cpp ---
namespace src_m0 {
// Client entities: compact virtual dispatch and forwarding thunks.

namespace
{
    using ClientMethod = void (*)(void*);

    template<unsigned Offset>
    inline void DispatchClientMethod(void* self)
    {
        auto methods = *static_cast<ClientMethod**>(self);
        methods[Offset / sizeof(ClientMethod)](self);
    }
}

// @decomp va=0x140693bf0 symbol=ClientDispatch_693BF0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_693BF0(void* self)
{
    static_cast<u8*>(self)[0x1300] = true;
    DispatchClientMethod<0x328>(self);
}

// @decomp va=0x140693c10 symbol=ClientDispatch_693C10 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_693C10(void* self)
{
    static_cast<u8*>(self)[0x1300] = false;
    DispatchClientMethod<0x328>(self);
}

extern "C" void* g_ClientInterface_0x14d4138f0;

// @decomp va=0x1405d3820 symbol=ClientDispatch_5D3820 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_5D3820()
{
    DispatchClientMethod<0x60>(g_ClientInterface_0x14d4138f0);
}

extern "C" void* g_ClientInterface_0x14d415040;

// @decomp va=0x140925220 symbol=ClientDispatch_925220 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_925220()
{
    DispatchClientMethod<0x1f0>(g_ClientInterface_0x14d415040);
}

// @decomp va=0x140925240 symbol=ClientDispatch_925240 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_925240()
{
    DispatchClientMethod<0x850>(g_ClientInterface_0x14d415040);
}

// @decomp va=0x140925260 symbol=ClientDispatch_925260 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_925260()
{
    DispatchClientMethod<0x858>(g_ClientInterface_0x14d415040);
}

// @decomp va=0x1407287e0 symbol=ClientDispatch_7287E0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_7287E0(void* self)
{
    DispatchClientMethod<0x78>(static_cast<u8*>(self) - 0x2c8);
}

// @decomp va=0x14061b660 symbol=ClientDispatch_61B660 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_61B660(void* self)
{
    using Method = void (*)(void*, int);
    auto methods = *static_cast<Method**>(self);
    methods[0x20 / sizeof(Method)](self, 0);
}

// @decomp va=0x14090ba90 symbol=ClientDispatch_90BA90 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_90BA90(void* self)
{
    using Method = void (*)(void*, float);
    auto methods = *static_cast<Method**>(self);
    methods[0x60 / sizeof(Method)](self, 0.0f);
}

// @decomp va=0x140682630 symbol=ClientDispatch_682630 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_682630()
{
    void* self = g_ClientInterface_0x14d415040;
    using Method = void (*)(void*, int);
    auto methods = *static_cast<Method**>(self);
    methods[0x148 / sizeof(Method)](self, 0);
}
} // namespace src_m0

// --- Merged from zqce_distance.cpp ---
namespace src_m1 {
// Squirrel bindings returning client entities and NPCs within a given team, filter, and radius.

namespace
{
using namespace ScriptNumeric;
struct Npc
{
    void** methods;
    byte fields[0x518 - 8];
    const char* name;
    byte pad[0x730 - 0x520];
    bool hidden;
    byte pad2[0x1a38 - 0x731];
    int subclass;
};
struct List
{
    Npc** entries;
    s64 capacity, grow;
    int count;
};
struct Vector { float x, y, z; };
extern "C" List g_Npcs_14231EB30;
extern "C" List g_Entities_14233FEF8;
extern "C" bool Matches_14082D8A0(int, int);
extern "C" byte names_1647CCF48[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(Npc*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


}

// @decomp va=0x1408cdc00 symbol=EntitiesInRange_1408CDC00 status=cleaned name=EntitiesInRange subsys=client_entities
extern "C" DECOMP_NOINLINE int EntitiesInRange_1408CDC00(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    // The script bindings require numeric team, filter and radius arguments.
    int team, filter;
    if (vm->args[2].type & 0x4000000)
        team = vm->args[2].type == 0x5000004 ? int(vm->args[2].number) : vm->args[2].integer;
    if (vm->args[3].type & 0x4000000)
        filter = vm->args[3].type == 0x5000004 ? int(vm->args[3].number) : vm->args[3].integer;
    Vector* origin = vm->args[4].type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&vm->args[4]) + 4) : nullptr;
    float radius;
    if (vm->args[5].type & 0x4000000)
        radius = vm->args[5].type == 0x5000002 ? float(vm->args[5].integer) : vm->args[5].number;
    float distance = radius * radius;
    NewArray_141062040(vm, 0);
    auto** cursor = g_Entities_14233FEF8.count ? g_Entities_14233FEF8.entries : nullptr;
    int match = strcmp(name, "any");
    auto key = Intern_14047BD30(names_1647CCF48, name);
    if (!key)
        return 1;
    for (int i = 0; i < g_Entities_14233FEF8.count; ++i, ++cursor)
    {
        Npc* entity = *cursor;
        int id = reinterpret_cast<int(*)(Npc*)>(entity->methods[88])(entity);
        if (team > -1 && team != id)
            continue;
        if (filter > -1 && !Matches_14082D8A0(filter, id))
            continue;
        if (match && key != entity->name)
            continue;
        if (radius > 0.0f)
        {
            auto* location = reinterpret_cast<Vector*(*)(Npc*)>(entity->methods[8])(entity);
            Vector delta;
            delta.x = location->x - origin->x;
            _ReadBarrier();
            delta.y = location->y - origin->y;
            delta.z = location->z - origin->z;
            if (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z > distance)
                continue;
        }
        if (Value* instance = GetInstance_1407D9330(entity))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x1408cd510 symbol=NpcsInRange_1408CD510 status=cleaned name=NpcsInRange subsys=client_entities
extern "C" DECOMP_NOINLINE int NpcsInRange_1408CD510(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    // The script bindings require numeric team, filter and radius arguments.
    int team, filter;
    if (vm->args[2].type & 0x4000000)
        team = vm->args[2].type == 0x5000004 ? int(vm->args[2].number) : vm->args[2].integer;
    if (vm->args[3].type & 0x4000000)
        filter = vm->args[3].type == 0x5000004 ? int(vm->args[3].number) : vm->args[3].integer;
    Vector* origin = vm->args[4].type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&vm->args[4]) + 4) : nullptr;
    float radius;
    if (vm->args[5].type & 0x4000000)
        radius = vm->args[5].type == 0x5000002 ? float(vm->args[5].integer) : vm->args[5].number;
    float distance = radius * radius;
    NewArray_141062040(vm, 0);
    auto** cursor = g_Npcs_14231EB30.count > 0 ? g_Npcs_14231EB30.entries : nullptr;
    int match = strcmp(name, "any");
    auto key = Intern_14047BD30(names_1647CCF48, name);
    for (int i = 0; i < g_Npcs_14231EB30.count; ++i, ++cursor)
    {
        Npc* entity = *cursor;
        if (entity->hidden)
            continue;
        int id = reinterpret_cast<int(*)(Npc*)>(entity->methods[88])(entity);
        if (team > -1 && team != id)
            continue;
        if (filter > -1 && !Matches_14082D8A0(filter, id))
            continue;
        if (match && key != entity->name)
            continue;
        if (radius > 0.0f)
        {
            auto* location = reinterpret_cast<Vector*(*)(Npc*)>(entity->methods[8])(entity);
            Vector delta;
            delta.x = location->x - origin->x;
            _ReadBarrier();
            delta.y = location->y - origin->y;
            delta.z = location->z - origin->z;
            if (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z > distance)
                continue;
        }
        if (Value* instance = GetInstance_1407D9330(entity))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace src_m1

// --- Merged from zqce_dtors_5e0870.cpp ---
namespace src_m2 {
namespace ClientEntityDtor5E0870
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void* g_vtbl_5e0870_0[];
extern "C" void* g_vtbl_5e0870_1[];
extern "C" void* g_vtbl_5e0870_2[];
extern "C" void* g_vtbl_5e0870_3[];
extern "C" void* g_vtbl_5e0870_4[];

struct PtrVec
{
    void** m_pMemory;
    s64    m_nAllocationCount;
    s64    m_nGrowSize;
    s32    m_Size;
};
extern "C" PtrVec g_list_5e0870;

extern "C" void BaseEntityDtor_140616890(void* self);
extern "C" void FreeSized_1401B3280(void* p, size_t sz);
struct Ent5E0870
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0xd50];
};
static_assert(sizeof(Ent5E0870) == 0xd80, "Ent5E0870");

static FORCEINLINE void* FinishScalarDelete(void* self, u32 flags, size_t sz)
{
    BaseEntityDtor_140616890(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetMemAlloc()->Free(self);
        else
            FreeSized_1401B3280(self, sz);
    }
    return self;
}

} // namespace ClientEntityDtor5E0870
using namespace ClientEntityDtor5E0870;

extern "C" {

// @decomp va=0x1405e0870 symbol=Ent5E0870_ScalarDeletingDtor_1405E0870 status=cleaned name=sub_1405e0870 subsys=client_entities
DECOMP_NOINLINE void* Ent5E0870_ScalarDeletingDtor_1405E0870(Ent5E0870* self, u32 flags)
{
    self->v0 = g_vtbl_5e0870_0;
    self->v1 = g_vtbl_5e0870_1;
    self->v2 = g_vtbl_5e0870_2;
    self->v3 = g_vtbl_5e0870_3;
    self->v4 = g_vtbl_5e0870_4;
    for (s32 i = 0; i < g_list_5e0870.m_Size; ++i)
    {
        if (g_list_5e0870.m_pMemory[i] == self)
        {
            if (i != -1 && g_list_5e0870.m_Size > 0)
            {
                s32 last = g_list_5e0870.m_Size - 1;
                if (i != last)
                    g_list_5e0870.m_pMemory[i] = g_list_5e0870.m_pMemory[last];
                --g_list_5e0870.m_Size;
            }
            break;
        }
    }
    return FinishScalarDelete(self, flags, sizeof(Ent5E0870));
}
}
} // namespace src_m2

// --- Merged from zqce_ent_7be910.cpp ---
namespace src_m3 {
namespace
{
struct GlobalStateClient
{
    u8 pad[0x16fe];
    u8 m_bFlag;
    u8 pad2[0x3c9];
};
extern "C" GlobalStateClient* g_pGlobalState_16570C5C0;

}

// @decomp va=0x1407be910 symbol=Ent_CheckGlobalFlagClient status=cleaned name=sub_1407be910 subsys=client_entities
extern "C" bool Ent_CheckGlobalFlagClient(u8* pSelf)
{
    s32 nIdx = *reinterpret_cast<s32*>(pSelf + 0x1a34);
    return g_pGlobalState_16570C5C0[nIdx].m_bFlag != 0 && (*reinterpret_cast<u32*>(pSelf + 0x1a0c) & 0x800u) != 0;
}
} // namespace src_m3

// --- Merged from zqce_entity_init.cpp ---
namespace src_m4 {
// Client entities: initializes a client entity instance and assigns its vtables.
extern "C" void BaseEntityInit_1406161B0(void*);
extern "C" void* g_ClientEntity_14D4D9660;
extern "C" void* g_vtable_14144C030[];
extern "C" void* g_vtable_141446278[];
extern "C" void* g_vtable_141448FD8[];
extern "C" void* g_vtable_1414490A0[];
extern "C" void* g_vtable_14144C9D8[];

// @decomp va=0x14082ae80 symbol=ClientEntityInit_14082AE80 status=cleaned subsys=client_entities
extern "C" void* ClientEntityInit_14082AE80(void** __restrict self)
{
    BaseEntityInit_1406161B0(self);

    self[0] = g_vtable_14144C030;
    self[2] = g_vtable_141446278;
    self[3] = g_vtable_141448FD8;
    self[4] = g_vtable_1414490A0;
    self[5] = g_vtable_14144C9D8;

    g_ClientEntity_14D4D9660 = self;
    return self;
}
} // namespace src_m4

// --- Merged from zqce_entity_name_8e7080.cpp ---
namespace src_m5 {
// Client lookup helpers resolving entity names.

namespace ClientEntityNames
{
static FORCEINLINE int Compare(const char* left, const char* right)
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
using namespace ClientEntityNames;

extern "C" const char** g_names_164C7C978;


// @decomp va=0x1408e7080 symbol=FindEntityNameIndex_1408E7080 status=cleaned name=sub_1408e7080 subsys=client_entities
extern "C" DECOMP_NOINLINE bool FindEntityNameIndex_1408E7080(const char* name, const byte* entity, u32* result)
{
    u32 count = *reinterpret_cast<const u32*>(entity + 0x4538);
    for (u32 i = 0; i < count; ++i)
    {
        auto index = *reinterpret_cast<const short*>(entity + 0x2438 + 8ull * i);
        if (!Compare(g_names_164C7C978[index], name))
        {
            *result = i;
            return true;
        }
    }
    return false;
}
} // namespace src_m5
