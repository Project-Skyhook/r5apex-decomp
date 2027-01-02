// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <new>
#include "game/shared/script_class_registration.h"
#include "tier0/pointer_bits.h"
#include <cstring>
#include <float.h>

// --- Merged from ce2_playerinit2_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitLocalPlayer.
// ---------------------------------------------------------------------------

namespace LocalPlayerInit
{
struct Player { byte pad[0x38]; int index; };
struct Entry { Player *player; unsigned serial; byte pad[20]; };
struct ConVar { byte pad[0x6c]; int value; };
struct CommandLine
{
    struct Table
    {
        void *pad[4];
        const char *(*CheckParm)(CommandLine*,const char*,const char**);
    } *vt;
};
struct Engine
{
    struct Table
    {
        void *pad[46];
        void (*Update)(Engine*);
    } *vt;
};
struct Request { void *data; int index; unsigned flags; };
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern bool g_Ready_1681A0A80[];
    extern unsigned g_Local_141732B04[];
    extern void *g_Root_141722308;
    extern void *g_Context_14D4D9700;
    extern bool g_Loading_14D475397;
    extern ConVar *g_Extra_1422E4568;
    extern ConVar *g_Defer_141F1BE88;
    extern bool g_Pending_14D4109DB;
    extern bool g_Valid_167208B0D;
    extern CommandLine g_Args_141F07600;
    extern Engine *g_Engine_14D415040;
    bool Ready_1407D93E0(Player*);
    void *Resource_1407D9330(Player*);
    void Submit_141055BF0(void*,void*,Request*,int,void*,void*);
    void Refresh_14061D4B0();
    void Init_140771F00();
    void Init_140782E80();
    void Enable_140201540(bool);
}
static FORCEINLINE Player *Resolve(unsigned value)
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[(u16)value];
    return entry.serial == value >> 16 ? entry.player : nullptr;
}
static FORCEINLINE void Update()
{
    CommandLine *line = &g_Args_141F07600;
    if (!g_Valid_167208B0D)
        line = nullptr;
    if (!line->vt->CheckParm(line,"-tools",nullptr))
        g_Engine_14D415040->vt->Update(g_Engine_14D415040);
}

// @decomp va=0x14067ae00 symbol=InitLocalPlayer_14067AE00 status=cleaned name=InitLocalPlayer subsys=client_entities
extern "C" void InitLocalPlayer_14067AE00(Player *player)
{
    if (g_Ready_1681A0A80[player->index-1] || !Ready_1407D93E0(player))
        return;

    auto root = g_Root_141722308;
    bool old = g_Loading_14D475397;
    g_Loading_14D475397 = true;
    Request request;
    auto data = Resource_1407D9330(player);
    request.flags = 0x230000;
    request.data = data;
    Submit_141055BF0(g_Context_14D4D9700,root,&request,1,nullptr,nullptr);
    g_Ready_1681A0A80[player->index-1] = true;
    g_Loading_14D475397 = old;
    Refresh_14061D4B0();

    if (g_Extra_1422E4568->value)
    {
        Init_140771F00();
        Init_140782E80();
    }
    Init_140771F00();
    Init_140782E80();
    auto slot = g_Local_141732B04;
    for (; slot == g_Local_141732B04; ++slot)
    {
        auto local = Resolve(*slot);
        if (!g_Ready_1681A0A80[local->index-1])
            goto done;
    }
    if (g_Defer_141F1BE88->value)
        g_Pending_14D4109DB = true;
    else
        Enable_140201540(true);
    Update();
done:
    Update();
}
}
} // namespace src_u0

// --- Merged from ce2_propbounds_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetPropBounds.
// ---------------------------------------------------------------------------

namespace PropBounds
{
struct Vector
{
    float x, y, z;

    FORCEINLINE void Copy(const Vector& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct Prop
{
    struct Functions
    {
        void *pad[11];
        void *(*GetModel)(Prop*);
    } *vt;
    byte pad[0xf1c - 8];
    int modelIndex;
    byte pad2[0x12f1 - 0xf20];
    bool useModelBounds;
    byte pad3[2];
    int boundsFrame;
    Vector mins, maxs;
};

struct ModelInfo
{
    struct Functions
    {
        void *pad[31];
        void *(*GetStudioModel)(ModelInfo*, void*);
    } *vt;
};

extern "C"
{
    extern ModelInfo *g_ModelInfo_14D413E20;
    extern int *g_Globals_14171F448;
    extern Vector g_Zero_167215060;
    void ComputeBounds_1405FA920(byte*, Vector&, Vector&);
    void GetBaseBounds_1405F5650(Prop*, Vector&, Vector&);
}

// @decomp va=0x140692df0 symbol=GetPropBounds_140692DF0 status=cleaned name=GetPropBounds subsys=client_entities
extern "C" void GetPropBounds_140692DF0(Prop *prop, Vector& mins, Vector& maxs)
{
    if (!prop->useModelBounds || !prop->vt->GetModel(prop))
        return GetBaseBounds_1405F5650(prop, mins, maxs);

    auto functions = g_ModelInfo_14D413E20->vt;
    if (functions->GetStudioModel(g_ModelInfo_14D413E20, prop->vt->GetModel(prop)) && prop->modelIndex != -1)
    {
        if (g_Globals_14171F448[2] != prop->boundsFrame)
        {
            ComputeBounds_1405FA920(reinterpret_cast<byte*>(prop) - 16, prop->mins, prop->maxs);
            prop->boundsFrame = g_Globals_14171F448[2];
        }
        mins.Copy(prop->mins);
        maxs.Copy(prop->maxs);
    }
    else
    {
        mins.Copy(g_Zero_167215060);
        maxs.Copy(g_Zero_167215060);
    }
}
}
} // namespace src_u1

// --- Merged from ce2_query_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Visibility_FreeSet.
// ---------------------------------------------------------------------------

namespace
{
struct Head
{
    u16 first, last, count, previous, next;
};

template<int Size>
struct List
{
    struct Node
    {
        byte prefix[12];
        u16 group, generation;
        byte data[Size - 16];
        u16 prev, next;
    };

    Node* nodes;
    s64 capacity, growSize;
    Head* heads;
    byte reserved[0x28];
    u16* owners;
    u16 firstFree, count;
    int total;
    byte tail[8];

    FORCEINLINE void LinkAfter(u16 list, u16 prev, u16 index)
    {
        Node& node = nodes[index];
        node.prev = prev;
        if (prev == 0xFFFF)
        {
            node.next = heads[list].first;
            heads[list].first = index;
        }
        else
        {
            node.next = nodes[prev].next;
            nodes[prev].next = index;
        }
        if (node.next == 0xFFFF)
            heads[list].last = index;
        else
            nodes[node.next].prev = index;
        ++heads[list].count;
        if (owners)
            owners[index] = list;
    }

    FORCEINLINE void Unlink(u16 list, u16 index)
    {
        if (index >= total || nodes[index].prev == index)
            return;
        Node& node = nodes[index];
        if (node.prev != 0xffff)
            nodes[node.prev].next = node.next;
        else
            heads[list].first = node.next;
        if (node.next != 0xffff)
            nodes[node.next].prev = node.prev;
        else
            heads[list].last = node.prev;
        node.prev = node.next = index;
        --heads[list].count;
        if (owners)
            owners[index] = 0xffff;
    }
};

struct Visibility
{
    List<20> sets;
    List<24> queries;
    u16 unused;
    u16 active;
    u16 free;
};

extern "C" Visibility g_Visibility_1422B7DC0;
extern "C" void Unlink_14069B380(List<20>*, u16 list, u16 index);
}

// @decomp va=0x1406497c0 symbol=Visibility_FreeSet status=cleaned name=Visibility_FreeSet subsys=client_entities
extern "C" void Visibility_FreeSet(u16 index)
{
    auto& manager = g_Visibility_1422B7DC0;
    auto& sets = manager.sets;
    Unlink_14069B380(&sets, manager.active, index);
    u16 freeList = manager.free;
    Unlink_14069B380(&sets, freeList, index);
    sets.LinkAfter(freeList, 0xFFFF, index);
    ++sets.nodes[index].generation;
}
} // namespace src_u2

// --- Merged from ce2_recvtext_large.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RecvProxy_PlayerText, RecvProxy_EntityText.
// ---------------------------------------------------------------------------

namespace
{
struct TextProp
{
    byte pad[24];
    int size;
};

struct TextProxyData
{
    byte pad[0x20];
    const char* text;
    byte pad1[16];
    TextProp* property;
    int element;
    int object;
};

struct TextEntity
{
    struct Functions
    {
        void* pad[170];
        TextEntity* (*asPlayer)(TextEntity*);
        void* slots[8];
        bool (*isPlayer)(TextEntity*);
    } *vtable;
};

static_assert(offsetof(TextEntity::Functions, isPlayer) == 0x598, "Player predicate slot");

struct EntityList
{
    struct Functions
    {
        TextEntity* (*get)(EntityList*, int);
    } *vtable;
};

struct TextEngine
{
    struct Functions
    {
        void* pad[323];
        void (*process)(TextEngine*, const char*, int, int, char*, int, void*);
    } *vtable;
};

extern "C" EntityList g_EntityList_1421B3FA8;
extern "C" TextEngine* g_Engine_14D415040;

FORCEINLINE void CopyText(const TextProxyData* data, char* out)
{
    if (data->property->size > 0)
    {
        for (int i = 0; i < data->property->size - 1; ++i)
            if (!(out[i] = data->text[i]))
                break;
        out[data->property->size - 1] = 0;
    }
}

FORCEINLINE void ProcessText(const char* text, char* output)
{
    output[0] = 0;
    if (text[0])
        g_Engine_14D415040->vtable->process(g_Engine_14D415040, text, 0, 0, output, 32, nullptr);
}
}

static FORCEINLINE TextEntity* GetPlayerByIndex(int index)
{
    auto entity = g_EntityList_1421B3FA8.vtable->get(&g_EntityList_1421B3FA8, index);
    if (entity)
        return entity->vtable->isPlayer(entity) ? entity : nullptr;
    return nullptr;
}

// @decomp va=0x1405da880 symbol=CopyLocalizedPlayerString_1405DA880 status=cleaned name=CopyLocalizedPlayerString subsys=client_entities
extern "C" DECOMP_NOINLINE void CopyLocalizedPlayerString_1405DA880(const TextProxyData* data, void*, char* output)
{
    auto player = PointerOps::ThroughCarry(GetPlayerByIndex(data->object));
    if (player)
        ProcessText(data->text, reinterpret_cast<char*>(player) + 0x19eb);
    CopyText(data, output);
}

// @decomp va=0x14064a6c0 symbol=RecvProxy_PlayerText status=cleaned name=RecvProxy_PlayerText subsys=client_entities
extern "C" void RecvProxy_PlayerText(const TextProxyData* data, void*, char* output)
{
    auto entity = g_EntityList_1421B3FA8.vtable->get(&g_EntityList_1421B3FA8, data->object);
    if (entity)
        entity = entity->vtable->asPlayer(entity);
    if (entity)
        ProcessText(data->text, reinterpret_cast<char*>(entity) + 0x3A98);
    CopyText(data, output);
}

// @decomp va=0x140693d20 symbol=RecvProxy_EntityText status=cleaned name=RecvProxy_EntityText subsys=client_entities
extern "C" void RecvProxy_EntityText(const TextProxyData* data, void*, char* output)
{
    auto entity = g_EntityList_1421B3FA8.vtable->get(&g_EntityList_1421B3FA8, data->object);
    if (entity)
        ProcessText(data->text, reinterpret_cast<char*>(entity) + 0x1340);
    CopyText(data, output);
}
} // namespace src_u3

// --- Merged from ce2_releasebytes_large.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClearParticleRecords.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleRecord
{
    char name[0x130];
    void* memory;
    s64 capacity;
    s64 growSize;
    s64 count;
    s64 cursor;
    bool active;
    byte pad[7];
    s64 begin;
    s64 end;
    byte tail[0x18];
};

struct ParticleList
{
    ParticleRecord* entries;
    byte pad[16];
    unsigned count;
};

struct ParticleAllocator
{
    void** vtable;
    FORCEINLINE void Free(void* ptr)
    {
        reinterpret_cast<void (*)(ParticleAllocator*, void*)>(vtable[5])(this, ptr);
    }
};

extern "C" ParticleList g_ParticleList_142348AC0;
static ParticleAllocator* g_Allocator_14D40B538;
extern "C" ParticleAllocator* CreateAllocator_140462930();
}

// @decomp va=0x140645320 symbol=ClearParticleRecords status=cleaned name=ClearParticleRecords subsys=client_entities
extern "C" int ClearParticleRecords(const char* name)
{
    unsigned count = g_ParticleList_142348AC0.count;
    int remaining = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        auto& record = g_ParticleList_142348AC0.entries[(int)i];
        if (strcmp(record.name, name) == 0)
        {
            record.count = 0;
            record.cursor = 0;
            record.end = 0;
            record.begin = 0;
            record.active = false;
            if (record.growSize >= 0)
            {
                if (record.memory)
                {
                    if (!g_Allocator_14D40B538)
                        g_Allocator_14D40B538 = CreateAllocator_140462930();
                    g_Allocator_14D40B538->Free(record.memory);
                    record.memory = nullptr;
                }
                record.capacity = 0;
            }
        }
        else if (record.capacity > 0)
            ++remaining;
    }
    return remaining;
}
} // namespace src_u4

// --- Merged from ce2_resnest4_large.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitPlayerResource.
// ---------------------------------------------------------------------------

namespace
{
struct Color
{
    unsigned rgba;
    Color() : rgba(0) {}
};
struct PlayerResource
{
    void* table;
    void* reserved;
    void* interfaces[4];
    byte base[0xa00 - 0x30];
    const char* names[129];
    const char* aliases[129];
    Color colors[128];
    byte state[0x1c38];
};
struct Localizer
{
    struct Methods
    {
        void* slots[323];
        void (*Localize)(Localizer*, const char*, int, int, char*, int, void*);
    }* methods;
};
extern "C" PlayerResource* g_PlayerResource_14D414740;
extern "C" Localizer* g_Localizer_14D415040;
extern "C" char g_DefaultName_1696CCE50[256];
extern "C" void InitBase_1406161B0(PlayerResource*);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* g_Table_1413E3980[];
extern "C" void* g_Table_1413D27C0[];
extern "C" void* g_Table_1413DD4D8[];
extern "C" void* g_Table_1413D7950[];
extern "C" void* g_Table_1413D84E0[];
}

// @decomp va=0x14068d1a0 symbol=InitPlayerResource_14068D1A0 status=cleaned name=InitPlayerResource subsys=client_entities
extern "C" DECOMP_NOINLINE PlayerResource* InitPlayerResource_14068D1A0(PlayerResource* self)
{
    InitBase_1406161B0(self);
    new (self->colors) Color[128];
    self->table = g_Table_1413E3980;
    self->interfaces[0] = g_Table_1413D27C0;
    self->interfaces[1] = g_Table_1413DD4D8;
    self->interfaces[2] = g_Table_1413D7950;
    self->interfaces[3] = g_Table_1413D84E0;
    for (int i = 0; i < 129; ++i)
    {
        if (!g_DefaultName_1696CCE50[0])
            g_Localizer_14D415040->methods->Localize(g_Localizer_14D415040, "#UNCONNECTED_PLAYER_NAME",
                0, 0, g_DefaultName_1696CCE50, 256, nullptr);
        self->names[i] = g_DefaultName_1696CCE50;
    }
    Clear_14119FFD0(self->state, 0, sizeof(self->state));
    Color defaultColor;
    defaultColor.rgba = 0xffcccccc;
    Color value;
    value.rgba = *reinterpret_cast<volatile unsigned*>(&defaultColor);
    for (int team = 0; team < 2; ++team)
        for (int i = 0; i < 64; ++i)
            self->colors[team * 64 + i] = value;
    g_PlayerResource_14D414740 = self;
    return self;
}
} // namespace src_u5

// --- Merged from ce2_script_player_large.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_RegisterClientPlayerClassFuncs.
// ---------------------------------------------------------------------------

namespace
{
using namespace ScriptClasses;
using Method = void (*)();
struct MemberFunction
{
    Method method;
    int adjustment;
    int vbtableOffset;
    int vbaseOffset;
};

static FORCEINLINE MemberFunction MakeMethod(Method target)
{
    return {target, 0, 0, 0};
}

static FORCEINLINE MemberFunction CopyMethod(const MemberFunction& method)
{
    return method;
}

using Binder = void (*)(Entry*, void*, MemberFunction);

extern "C" int Append_140697E40(Entry** list);
extern "C" Descriptor g_Class_141F2F8C0;
extern "C" Descriptor g_Class_1422B4510;
extern "C" bool g_Registered_16A2A6678;

extern "C" void Bind_140317360(Entry*, void*, MemberFunction);
extern "C" void Bind_1406981B0(Entry*, void*, MemberFunction);
extern "C" void Bind_140698220(Entry*, void*, MemberFunction);
extern "C" void Bind_140698290(Entry*, void*, MemberFunction);
extern "C" void Bind_140698D50(Entry*, void*, MemberFunction);
extern "C" void Bind_140698E30(Entry*, void*, MemberFunction);
extern "C" void Bind_140698EA0(Entry*, void*, MemberFunction);
extern "C" void Bind_1406990F0(Entry*, void*, MemberFunction);
extern "C" void Bind_1406993D0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699440(Entry*, void*, MemberFunction);
extern "C" void Bind_1406995A0(Entry*, void*, MemberFunction);
extern "C" void Bind_1406997E0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699BB0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699C20(Entry*, void*, MemberFunction);
extern "C" void Bind_140699C90(Entry*, void*, MemberFunction);
extern "C" void Bind_140699E40(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A750(Entry*, void*, MemberFunction);
extern "C" void Bind_14069B800(Entry*, void*, MemberFunction);
extern "C" void Bind_14069B870(Entry*, void*, MemberFunction);
extern "C" void Bind_14069B910(Entry*, void*, MemberFunction);
extern "C" void Bind_14069B980(Entry*, void*, MemberFunction);
extern "C" void Bind_14069B9F0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069BB60(Entry*, void*, MemberFunction);
extern "C" void Bind_14069BC00(Entry*, void*, MemberFunction);
extern "C" void Bind_14069BDA0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069BE90(Entry*, void*, MemberFunction);
extern "C" void Bind_14069BF00(Entry*, void*, MemberFunction);
extern "C" void Bind_14069BF70(Entry*, void*, MemberFunction);
extern "C" void Bind_14069C040(Entry*, void*, MemberFunction);
extern "C" void Bind_14069C0E0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069C1F0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069C2C0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069C360(Entry*, void*, MemberFunction);

extern "C" void Method_1401F9930();
extern "C" void Method_14066F9A0();
extern "C" void Method_14067AFC0();
extern "C" void Method_14067B3C0();
extern "C" void Method_14067B420();
extern "C" void Method_14067B4D0();
extern "C" void Method_14067B680();
extern "C" void Method_14067B720();
extern "C" void Method_14067C150();
extern "C" void Method_14067C1D0();
extern "C" void Method_14067DCC0();
extern "C" void Method_14067E540();
extern "C" void Method_14067E5A0();
extern "C" void Method_1406825B0();
extern "C" void Method_1406825C0();
extern "C" void Method_1406825F0();
extern "C" void Method_140682600();
extern "C" void Method_140683AB0();
extern "C" void Method_140683CF0();
extern "C" void Method_140683E20();
extern "C" void Method_14069BAC0();
extern "C" void Method_14069BB10();
extern "C" void Method_14069BD50();
extern "C" void Method_14069BE40();
extern "C" void Method_14069C150();
extern "C" void Method_14069C1A0();
extern "C" void Method_14069D3D0();
extern "C" void Method_14069D440();
extern "C" void Method_14069D4A0();
extern "C" void Method_14069D550();
extern "C" void Method_14069D600();
extern "C" void Method_14069D6B0();
extern "C" void Method_14069D720();
extern "C" void Method_14069D790();
extern "C" void Method_14069D820();
extern "C" void Method_14069D880();
extern "C" void Method_14069D930();
extern "C" void Method_14069D9E0();
extern "C" void Method_14069DA90();
extern "C" void Method_14069DB60();
extern "C" void Method_14069DBF0();
extern "C" void Method_14069DC80();
extern "C" void Method_14069DD10();
extern "C" void Method_14069DD80();
extern "C" void Method_14069DDD0();
extern "C" void Method_14069DE40();
extern "C" void Method_14069DEB0();
extern "C" void Method_14069DF70();
extern "C" void Method_14069E030();
extern "C" void Method_14069E0F0();
extern "C" void Method_14069E160();
extern "C" void Method_14069E210();
extern "C" void Method_14069E2C0();
extern "C" void Method_14069E340();
extern "C" void Method_14069E3C0();
extern "C" void Method_14069E440();
extern "C" void Method_14069E4C0();
extern "C" void Method_14069E560();
extern "C" void Method_14069E5C0();
extern "C" void Method_14069E620();
extern "C" void Method_14069E680();
extern "C" void Method_14069E730();
extern "C" void Method_14069E790();
extern "C" void Method_14069E7F0();
extern "C" void Method_14069E8A0();
extern "C" void Method_14069E950();
extern "C" void Method_14069E9B0();
extern "C" void Method_14069EA30();
extern "C" void Method_14069EA90();
extern "C" void Method_14069EAF0();
extern "C" void Method_14069EB50();
extern "C" void Method_14069EBB0();
extern "C" void Method_14069EC10();
extern "C" void Method_14069EC60();
extern "C" void Method_14069ECD0();
extern "C" void Method_14069ED30();
extern "C" void Method_14069ED90();
extern "C" void Method_14069EDF0();
extern "C" void Method_14069EE50();
extern "C" void Method_14069EF00();
extern "C" void Method_14069EFB0();
extern "C" void Method_14069F060();
extern "C" void Method_14069F110();
extern "C" void Method_14069F170();
extern "C" void Method_14069F220();
extern "C" void Method_14069F2D0();
extern "C" void Method_14069F330();
extern "C" void Method_14069F3B0();
extern "C" void Method_14069F460();
extern "C" void Method_14069F510();
extern "C" void Method_14069F5C0();
extern "C" void Method_14069F620();
extern "C" void Method_14069F6D0();
extern "C" void Method_14069F780();
extern "C" void Method_14069F830();
extern "C" void Method_14069F890();
extern "C" void Method_14069F8F0();
extern "C" void Method_14069F960();
extern "C" void Method_14069F9D0();
extern "C" void Method_14069FA30();
extern "C" void Method_14069FA80();
extern "C" void Method_14069FAD0();
extern "C" void Method_14069FB40();
extern "C" void Method_14069FB90();
extern "C" void Method_14069FBE0();
extern "C" void Method_14069FCB0();
extern "C" void Method_14069FD60();
extern "C" void Method_14069FE10();
extern "C" void Method_14069FE70();
extern "C" void Method_14069FED0();
extern "C" void Method_14069FF30();
extern "C" void Method_14069FF90();
extern "C" void Method_14069FFF0();
extern "C" void Method_1406A0050();
extern "C" void Method_1406A00B0();
extern "C" void Method_1406A0110();
extern "C" void Method_1406A01C0();
extern "C" void Method_1406A0270();
extern "C" void Method_1406A0320();
extern "C" void Method_1406A03D0();
extern "C" void Method_1406A0490();
extern "C" void Method_1406A0560();
extern "C" void Method_1406A05D0();
extern "C" void Method_1406A0620();
extern "C" void Method_1406A0670();
extern "C" void Method_1406A0710();
extern "C" void Method_1406A0770();
extern "C" void Method_1406A0840();
extern "C" void Method_1406A08A0();
extern "C" void Method_1406A0900();
extern "C" void Method_1406A0960();
extern "C" void Method_1406A09C0();
extern "C" void Method_1406A0A30();
extern "C" void Method_1406A0AA0();
extern "C" void Method_1406A0B10();
extern "C" void Method_1406A0BC0();
extern "C" void Method_1406A0C20();
extern "C" void Method_1406A0C70();
extern "C" void Method_1406A0CC0();
extern "C" void Method_1406A0D90();
extern "C" void Method_1406A0DF0();
extern "C" void Method_1406A0EC0();
extern "C" void Method_1406A0F20();
extern "C" void Method_1406A0F80();
extern "C" void Method_1406A1000();
extern "C" void Method_1406A10B0();
extern "C" void Method_1406A1100();
extern "C" void Method_1406A1150();
extern "C" void Method_1406A11B0();
extern "C" void Method_1406A1210();
extern "C" void Method_1406A1270();
extern "C" void Method_1406A12D0();
extern "C" void Method_1406A1380();
extern "C" void Method_1406A13F0();
extern "C" void Method_1406A1450();
extern "C" void Method_1406A14B0();
extern "C" void Method_1406A1530();
extern "C" void Method_1406A1590();
extern "C" void Method_1406A15F0();
extern "C" void Method_1406A1640();
extern "C" void Method_1406A16B0();
extern "C" void Method_1406A1710();
extern "C" void Method_1406A1770();
extern "C" void Method_1406A17D0();
extern "C" void Method_1406A1830();
extern "C" void Method_1406A1890();
extern "C" void Method_1406A1940();
extern "C" void Method_1406A19A0();
extern "C" void Method_1406A19F0();
extern "C" void Method_1406A1A40();
extern "C" void Method_1406A1AC0();
extern "C" void Method_1406A1B20();
extern "C" void Method_1406A1BF0();
extern "C" void Method_1406A1C50();
extern "C" void Method_1406A1CB0();
extern "C" void Method_1406A1D60();
extern "C" void Method_1406A1E10();
extern "C" void Method_1406A1EC0();
extern "C" void Method_1406A1F70();
extern "C" void Method_1406A1FD0();
extern "C" void Method_1406A2030();
extern "C" void Method_1406A20E0();
extern "C" void Method_1406A2190();
extern "C" void Method_1406A2240();
extern "C" void Method_1406A22F0();
extern "C" void Method_1406A2350();
extern "C" void Method_1406A23B0();
extern "C" void Method_1406A2410();
extern "C" void Method_1406A2470();
extern "C" void Method_1406A24D0();
extern "C" void Method_1406A2530();
extern "C" void Method_1406A2590();
extern "C" void Method_1406A25F0();
extern "C" void Method_1406A2650();
extern "C" void Method_1406A26B0();
extern "C" void Method_1406A2710();
extern "C" void Method_1406A2770();
extern "C" void Method_1406A27D0();
extern "C" void Method_1406A2830();
extern "C" void Method_1406A2890();
extern "C" void Method_1406A28F0();
extern "C" void Method_1406A29A0();
extern "C" void Method_1406A2A50();
extern "C" void Method_1406A2B00();
extern "C" void Method_1406A2B50();
extern "C" void Method_1406A2BA0();
extern "C" void Method_1406A2BF0();
extern "C" void Method_1406A2C40();
extern "C" void Method_1406A2CB0();
extern "C" void Method_1406A2D00();
extern "C" void Method_1406A2D50();
extern "C" void Method_1406A2DA0();
extern "C" void Method_1406A2DF0();
extern "C" void Method_1406A2E40();
extern "C" void Method_1406A2E90();
extern "C" void Method_1406A2F40();
extern "C" void Method_1406A2FF0();
extern "C" void Method_1406A3060();
extern "C" void Method_1406A30D0();
extern "C" void Method_1406A3150();
extern "C" void Method_1406A31B0();
extern "C" void Method_1406A3210();
extern "C" void Method_1406A32C0();
extern "C" void Method_1406A3320();
extern "C" void Method_1406A33C0();
extern "C" void Method_1406A3460();
extern "C" void Method_1406A34F0();
extern "C" void Method_1406A35D0();
extern "C" void Method_1406A3690();
extern "C" void Method_1406A3750();
extern "C" void Method_1406A37C0();
extern "C" void Method_1406A3850();
extern "C" void Method_1406A38E0();
extern "C" void Method_1406A3970();
extern "C" void Method_1406A3A00();
extern "C" void Method_1406A3A90();
extern "C" void Method_1406A3B40();
extern "C" void Method_1406A3BC0();
extern "C" void Method_1406A3C30();
extern "C" void Method_1406A3C90();
extern "C" void Method_1406A3D40();
extern "C" void Method_1406A3DB0();
extern "C" void Method_1406A3E00();
extern "C" void Method_1406A3E80();
extern "C" void Method_1406A3EF0();
extern "C" void Method_1406A3F70();
extern "C" void Method_1406A4000();
extern "C" void Method_1406A4090();
extern "C" void Method_1406A4120();
extern "C" void Method_1406A41B0();
extern "C" void Method_1406A4240();
extern "C" void Method_1406A4340();
extern "C" void Method_1406A43A0();
extern "C" void Method_1406A4400();
extern "C" void Method_1406A44B0();
extern "C" void Method_1406A4560();
extern "C" void Method_1406A4610();
extern "C" void Method_1406A46D0();
extern "C" void Method_1406A4760();
extern "C" void Method_1406A4810();
extern "C" void Method_1406A48C0();
extern "C" void Method_1406A4970();
extern "C" void Method_1406A49D0();
extern "C" void Method_1406A4A30();
extern "C" void Method_1406A4AC0();
extern "C" void Method_1406A4B50();
extern "C" void Method_1406A4BE0();
extern "C" void Method_1406A4C70();
extern "C" void Method_1406A4CD0();
extern "C" void Method_1406A4D30();
extern "C" void Method_1406A4E20();
extern "C" void Method_1406A4E80();
extern "C" void Method_1406A4EE0();
extern "C" void Method_1406A4F90();
extern "C" void Method_1406A5060();
extern "C" void Method_1406A5130();
extern "C" void Method_1406A5200();
extern "C" void Method_1406A52D0();
extern "C" void Method_1406A5330();
extern "C" void Method_1406A53A0();
extern "C" void Method_1406A5400();
extern "C" void Method_1406A5460();
extern "C" void Method_1406A54C0();
extern "C" void Method_1406A5510();
extern "C" void Method_1406A5560();
extern "C" void Method_1406A5610();
extern "C" void Method_1406A5670();
extern "C" void Method_1406A56C0();
extern "C" void Method_1406A5710();
extern "C" void Method_1406A5770();
extern "C" void Method_1406A57C0();
extern "C" void Method_1406A5810();
extern "C" void Method_1406A5870();
extern "C" void Method_1406A58D0();
extern "C" void Method_1406A59A0();
extern "C" void Method_1406A5A20();
extern "C" void Method_1406A5AA0();
extern "C" void Method_1406A5B40();
extern "C" void Method_1406A5C10();
extern "C" void Method_1406A5C70();
extern "C" void Method_1406A5D40();
extern "C" void Method_1406A5DA0();
extern "C" void Method_1407D0C60();
extern "C" void Method_140859020();
extern "C" void Method_1408590B0();
extern "C" void Method_14085E880();
extern "C" void Method_14085E8A0();
extern "C" void Method_14085F210();
extern "C" void Method_14085F370();
extern "C" void Method_140864740();
extern "C" void Method_140864750();
extern "C" void Method_140864790();
extern "C" void Method_1408647A0();
extern "C" void Method_140867E00();
extern "C" void Method_140867E20();
extern "C" void Method_140867E40();
extern "C" void Method_140867E60();
extern "C" void Method_140867E90();
extern "C" void Method_140867EB0();
extern "C" void Method_140867EE0();
extern "C" void Method_140868280();
extern "C" void Method_140868630();
extern "C" void Method_1408686E0();
extern "C" void Method_1408688E0();
extern "C" void Method_140868920();
extern "C" void Method_140868CA0();
extern "C" void Method_140869090();
extern "C" void Method_140869120();
extern "C" void Method_140869170();
extern "C" void Method_1408691C0();
extern "C" void Method_140869360();
extern "C" void Method_1408693D0();
extern "C" void Method_140869F40();
extern "C" void Method_14086AF80();
extern "C" void Method_14086AF90();
extern "C" void Method_14086D0A0();
extern "C" void Method_14086D160();
extern "C" void Method_14086DD60();
extern "C" void Method_14086E7A0();
extern "C" void Method_14086E7B0();
extern "C" void Method_14086E7C0();
extern "C" void Method_14086E7D0();
extern "C" void Method_14086EAB0();
extern "C" void Method_14086EBD0();
extern "C" void Method_14086EC80();
extern "C" void Method_14086ED30();
extern "C" void Method_14086EE40();
extern "C" void Method_140871030();
extern "C" void Method_1408710D0();
extern "C" void Method_140871370();
extern "C" void Method_140871390();
extern "C" void Method_1408713F0();
extern "C" void Method_140871770();

static DECOMP_FORCEINLINE void AddMethod(Entry*& list, const char* name, const char* native,
                                          const char* help, Method callback, int type,
                                          Binder bind = nullptr, Method target = nullptr,
                                          const char* result = nullptr, const char* params = nullptr,
                                          const char* signature = nullptr, int count = 0)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.signature = const_cast<char*>(signature);
    e.code = 0;
    e.optional = 0;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.paramCount = count;
    if (bind)
        bind(&e, nullptr, CopyMethod(MakeMethod(target)));
    else
        e.type = type;
    e.callback = reinterpret_cast<void*>(callback);
}

static DECOMP_FORCEINLINE void AddNativeMethod(Entry*& list, const char* name, const char* native,
                                          const char* help, Method callback,
                                          Binder bind, Method target,
                                          const char* result = nullptr, const char* params = nullptr)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.signature = nullptr;
    e.code = 0;
    e.optional = 0;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.paramCount = 0;
    bind(&e, nullptr, MakeMethod(target));
    e.callback = reinterpret_cast<void*>(callback);
}

static DECOMP_FORCEINLINE void AddTypedMethod(Entry*& list, const char* name, const char* native,
                                               const char* help, Method callback,
                                               const char* result, const char* params)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.flags = 0;
    e.paramCount = 0;
    e.callback = reinterpret_cast<void*>(callback);
}
}

// @decomp va=0x140661d00 symbol=Script_RegisterClientPlayerClassFuncs status=cleaned name=Script_RegisterClientPlayerClassFuncs subsys=client_entities
extern "C" void Script_RegisterClientPlayerClassFuncs()
{
    if (g_Registered_16A2A6678)
        return;
    g_Registered_16A2A6678 = true;
    Descriptor& desc = g_Class_141F2F8C0;
    desc.description = "Base player client-side";
    desc.name = "C_Player";
    desc.native = "C_Player";
    desc.parent = &g_Class_1422B4510;
    desc.next = nullptr;

    Entry*& methods = desc.entries;
    Entry*& extended = *reinterpret_cast<Entry**>(reinterpret_cast<u8*>(&desc) + 0x40);
    AddMethod(methods, "GetViewModelEntity", "GetViewModelEntity_Script", "Returns the view model entity.", Method_1406A5DA0, 13);
    AddMethod(methods, "GetViewModelArmsAttachment", "GetViewModelArmsAttachment_Script", "Returns the view model arms attachment entity.", Method_1406A5D40, 13);
    AddNativeMethod(methods, "TransformAttackSpreadToScreenSpace", "TransformAttackSpreadToScreenSpace", "Transforms a weapon attack spread angle to screen pixels.", Method_1406A5C70, Bind_14069B800, Method_14067AFC0);
    AddMethod(methods, "GetTargetInCrosshairRange", "ScriptGetTargetInCrosshairRange", "Returns an enemy target if the player is aiming at it and it is in maximum damage range.", Method_1406A5C10, 13);
    AddMethod(methods, "GetCrosshairTraceEndPos", "ScriptGetCrosshairTraceEndPos", "Gets the end position for the crosshair trace that we do all the time", Method_1406A5B40, 3);
    AddNativeMethod(methods, "SniperCam_Activate", "SniperCam_Activate", "Activate the sniper cam to target this entity", Method_1406A5AA0, Bind_14069B870, Method_1401F9930);
    AddNativeMethod(methods, "SniperCam_Deactivate", "SniperCam_Deactivate", "Fade out and deactivate the sniper cam", Method_1406A5A20, Bind_140699BB0, Method_1401F9930);
    AddNativeMethod(methods, "SniperCam_SetParams", "SniperCam_SetParams", "Set sniper cam parameters", Method_1406A59A0, Bind_14069B910, Method_1401F9930);
    AddMethod(methods, "SniperCam_GetParams", "SniperCam_GetParams", "Get sniper cam parameters", Method_1406A58D0, 36);
    AddMethod(methods, "SniperCam_IsActive", "SniperCam_IsActive", "Does sniper cam exist and is it active", Method_1406A5870, 6);
    AddNativeMethod(methods, "ClientCommand", "ScriptClientCommand", "Execute command on this client", Method_1406A5810, Bind_140698E30, Method_14067B3C0);
    AddMethod(methods, "SetScriptMenuOn", "ScriptSetScriptMenuOn", "Hint to the client system that script has a menu up.", Method_1406A57C0, 0);
    AddMethod(methods, "SetScriptMenuOff", "ScriptSetScriptMenuOff", "Hint to the client system that script has turned off its menu.", Method_1406A5770, 0);
    AddMethod(methods, "IsScriptMenuOn", "ScriptIsScriptMenuOn", "", Method_1406A5710, 6, nullptr, nullptr, "bool", "", nullptr, 0);
    AddMethod(methods, "FreezeControlsOnClient", "ScriptFreezeControlsOnClient", "Freeze player's controls.", Method_1406A56C0, 0);
    AddMethod(methods, "UnfreezeControlsOnClient", "ScriptUnfreezeControlsOnClient", "Unfreeze player's controls.", Method_1406A5670, 0);
    AddMethod(methods, "LowHealthEffectsEnabled", "ScriptLowHealthEffectsEnabled", "Checks to see if the low health effects should be on", Method_1406A5610, 6);
    AddMethod(methods, "GetBleedoutState", "ScriptGetBleedoutState", "", Method_1406A5560, 5);
    AddMethod(methods, "HideCrosshairNames", "ScriptHideCrosshairNames", "Suppress drawing of player/AI names on the HUD.", Method_1406A5510, 0);
    AddMethod(methods, "UnhideCrosshairNames", "ScriptUnhideCrosshairNames", "Suppress drawing of player/AI names on the HUD.", Method_1406A54C0, 0);
    AddNativeMethod(methods, "SetLCDPlayerClassSettingsEnabled", "ScriptSetLCDPlayerClassSettingsEnabled", "", Method_1406A5460, Bind_140698EA0, Method_14067B4D0, "void", "bool isEnabled");
    AddMethod(methods, "IsThirdPersonShoulderModeOn", "ScriptIsThirdPersonShoulderModeOn", "", Method_1406A5400, 6, nullptr, nullptr, "bool", "", nullptr, 0);
    AddMethod(methods, "HasUsePrompt", "ScriptHasUsePrompt", "Whether player has a use prompt", Method_1406A53A0, 6);
    AddNativeMethod(methods, "SetHoldToSwapSlot", "ScriptSetHoldToSwapSlot", "", Method_1406A5330, Bind_140698290, Method_14067B420);
    AddMethod(methods, "GetUsePromptEntity", "ScriptGetUsePromptEntity", "Returns current entity for which the use prompt is displayed, if any.", Method_1406A52D0, 13);
    AddMethod(methods, "GetUsePromptPosition", "ScriptGetUsePromptPosition", "Returns the use position for the current use entity.", Method_1406A5200, 3);
    AddMethod(methods, "GetViewVector", "GetViewVector", "Get the forward view vector of the player", Method_1406A5130, 3);
    AddMethod(methods, "GetViewForward", "GetViewVector", "Get the forward view vector of the player", Method_1406A5130, 3);
    AddMethod(methods, "GetViewRight", "GetViewRight", "Get the right view vector of the player", Method_1406A5060, 3);
    AddMethod(methods, "GetViewUp", "GetViewUp", "Get the up view vector of the player", Method_1406A4F90, 3);
    AddMethod(methods, "GetFOV", "GetFOV", "Get FOV of the player", Method_1406A4EE0, 1);
    AddMethod(methods, "CameraPosition", "CameraPosition", "Get current camera position", Method_1406A4E80, 3);
    AddMethod(methods, "CameraAngles", "CameraAngles", "Get current camera angles", Method_1406A4E20, 3);
    AddNativeMethod(methods, "UseableEyePosition", "UseableEyePosition", "pass in ent you want to get player eye position for", Method_1406A4D30, Bind_14069B980, Method_14085F210);
    AddMethod(methods, "HasThirdPersonAttackFocus", "Script_HasThirdPersonAttackFocus", "", Method_1406A4CD0, 6, nullptr, nullptr, "bool", "", nullptr, 0);
    AddMethod(methods, "GetThirdPersonAttackFocus", "Script_GetThirdPersonAttackFocus", "", Method_1406A4C70, 3, nullptr, nullptr, "vector", "", nullptr, 0);
    AddMethod(methods, "GetPlayerName", "GetPlayerName", "Get the player's name.", Method_1406A4BE0, 34);
    AddMethod(methods, "GetPlayerNameWithClanTag", "GetPlayerNameWithClanTag", "Get the player's name with their clan tag in front.", Method_1406A4B50, 34);
    AddMethod(methods, "GetPlatformUID", "GetPlatformUID", "Gets the player's UID", Method_1406A4AC0, 34);
    AddMethod(methods, "GetHardware", "GetHardware", "Gets the name of the player's current hardware", Method_1406A4A30, 34);
    AddMethod(methods, "IsPartyLeader", "IsPartyLeader", "Returns true if this player is our party leader.", Method_1406A49D0, 6);
    AddMethod(methods, "GetPetTitan", "Script_GetPetTitan", "Returns the players pet titan.", Method_1406A4970, 13);
    AddMethod(methods, "GetPetTitanMode", "Script_GetPetTitanMode", "Returns the players pet titan mode.", Method_1406A48C0, 5);
    AddMethod(methods, "GetPlayerModHealthPerSegment", "Script_GetPlayerModHealthPerSegment", "", Method_1406A4810, 1, nullptr, nullptr, "float", "", nullptr, 0);
    AddMethod(methods, "GetPlayerModHealth", "Script_GetPlayerModHealth", "", Method_1406A4760, 1);
    AddNativeMethod(methods, "CreateClientPointCamera", "Script_CreateClientPointCamera", "Creates a client point camera.", Method_1406A46D0, Bind_14069B9F0, Method_1406825B0);
    AddNativeMethod(methods, "AmmoPool_GetCount", "Script_AmmoPool_GetCount", "Get the ammo count in the ammo pool.", Method_1406A4610, Bind_140698D50, Method_14085F370);
    AddMethod(methods, "AmmoPool_GetCapacity", "Script_AmmoPool_GetCapacity", "Get the capacity of the ammo pool", Method_1406A4560, 5);
    AddTypedMethod(extended, "ModInventory_Get", "Script_ModInventory_Get", "Get the mod inventory.", Method_14069BAC0, "array< ModInventoryItem >", "");
    AddMethod(methods, "ModInventory_GetCount", "Script_ModInventory_GetCount", "Get the number of filled slots in the mod inventory.", Method_1406A44B0, 5);
    AddTypedMethod(extended, "ConsumableInventory_Get", "Script_ConsumableInventory_Get", "Get the consumable inventory.", Method_14069BB10, "array< ConsumableInventoryItem >", "");
    AddMethod(methods, "ConsumableInventory_GetCount", "Script_ConsumableInventory_GetCount", "Get the number of filled slots in the consumable inventory.", Method_1406A4400, 5);
    AddMethod(methods, "IsInventoryOpen", "IsInventoryOpen", "Returns true if code thinks the player's inventory screen is open", Method_1406A43A0, 6);
    AddNativeMethod(methods, "JoltCockpitOrigin", "Script_JoltCockpitOrigin", "", Method_1406A4340, Bind_14069BB60, Method_14067C150, "void", "vector offset, vector velocity");
    AddNativeMethod(methods, "JoltCockpitAngles", "Script_JoltCockpitAngles", "", Method_1406A4240, Bind_14069BC00, Method_14067C1D0, "void", "float offsetPitch, float offsetYaw, float offsetRoll, float velocityPitch, float velocityYaw, float velocityRoll");
    AddMethod(methods, "GetPINNucleusId", "GetPINNucleusId", "", Method_1406A41B0, 34);
    AddMethod(methods, "GetPINNucleusPid", "GetPINNucleusPid", "", Method_1406A4120, 34);
    AddMethod(methods, "GetPINPlatformId", "GetPINPlatformId", "", Method_1406A4090, 34);
    AddMethod(methods, "GetPlayerPINPlatformName", "GetPlayerPINPlatformName", "", Method_1406A4000, 34);
    AddMethod(methods, "GetPlayerPINTitleId", "GetPlayerPINTitleId", "", Method_1406A3F70, 34);
    AddNativeMethod(methods, "SetMenuCameraEntity", "SetMenuCameraEntity", "Overrides the view entity on the client only", Method_1406A3EF0, Bind_1406997E0, Method_1406825C0);
    AddNativeMethod(methods, "SetMenuCameraNearZ", "SetMenuCameraNearZScriptOverride", "Overrides the near z value when using the menu camera.", Method_1406A3E80, Bind_1406993D0, Method_1406825F0, "void", "float nearZval");
    AddNativeMethod(methods, "SetMenuCameraEntityWithAudio", "SetMenuCameraEntityWithAudio", "Overrides the view entity on the client only, also brings audio listener position along.", Method_1406A3E00, Bind_1406997E0, Method_140682600);
    AddMethod(methods, "ClearMenuCameraEntity", "ClearMenuCameraEntity", "Clears overrides of the view entity on the client only", Method_1406A3DB0, 0);
    AddNativeMethod(methods, "DoesUserHaveTwitchPrimeReward", "DoesUserHaveTwitchPrimeReward", "Returns true if this player has a Twitch Prime reward", Method_1406A3D40, Bind_140317360, Method_140871770);
    AddMethod(methods, "GetNextTitanRespawnAvailable", "GetNextTitanRespawnAvailable", "", Method_1406A3C90, 1);
    AddMethod(methods, "GetHardpointEntity", "Script_GetHardpointEntity", "Returns the players current hardpoint.", Method_1406A3C30, 13);
    AddTypedMethod(extended, "GetPlayerSettingsMods", "GetPlayerSettingsMods_Script", "Get an array of mods active on this player", Method_14069BD50, "array< string >", "");
    AddNativeMethod(methods, "HasClassMod", "HasClassMod_Script", "Given (string), returns true if mod is active on this player", Method_1406A3BC0, Bind_140317360, Method_140859020);
    AddNativeMethod(methods, "IsClassModAvailableForPlayerSetting", "IsClassModAvailableForPlayerSetting_Script", "Given (string), returns true if given mod is available to use for this player", Method_1406A3B40, Bind_14069BDA0, Method_1408590B0);
    AddMethod(methods, "GetClassPosCount", "GetClassPosCount_Script", "", Method_1406A3A90, 5);
    AddMethod(methods, "GetPlayerRequestedClass", "ScriptGetPlayerRequestedClassName", "What class has the player requested", Method_1406A3A00, 41);
    AddMethod(methods, "GetPlayerSettings", "GetPlayerClassName", "What class is the player", Method_1406A3970, 41);
    AddMethod(methods, "GetPlayerRequestedSettings", "GetPlayerRequestedClassName", "What class has the player requested", Method_1406A38E0, 41);
    AddMethod(methods, "GetPlayerClass", "GetPlayerGeneralClassName", "What general class is the player (pilot/titan)", Method_1406A3850, 34);
    AddMethod(methods, "GetPlayerSubClass", "GetPlayerSubClassName", "What class is the player (wallrun/boost)", Method_1406A37C0, 34);
    AddTypedMethod(extended, "GetPlayerSettingsBlock", "GetPlayerSettingsBlock", "Gets the player's player settings as a settings block for calls into GetSettingsBlockInt/Float/etc", Method_14069BE40, "var", "");
    AddNativeMethod(methods, "GetPlayerSettingBool", "GetPlayerSettingBool", "Gets the value of the given player settings field for the player's current settings", Method_1406A3750, Bind_140317360, Method_140867E00);
    AddNativeMethod(methods, "GetPlayerSettingInt", "GetPlayerSettingInt", "Gets the value of the given player settings field for the player's current settings", Method_1406A3690, Bind_1406981B0, Method_140867E20);
    AddNativeMethod(methods, "GetPlayerSettingFloat", "GetPlayerSettingFloat", "Gets the value of the given player settings field for the player's current settings", Method_1406A35D0, Bind_140699440, Method_140867E40);
    AddNativeMethod(methods, "GetPlayerSettingVector", "GetPlayerSettingVector", "Gets the value of the given player settings field for the player's current settings", Method_1406A34F0, Bind_14069BE90, Method_140867E60);
    AddNativeMethod(methods, "GetPlayerSettingString", "GetPlayerSettingString", "Gets the value of the given player settings field for the player's current settings", Method_1406A3460, Bind_140699E40, Method_140867E90);
    AddNativeMethod(methods, "GetPlayerSettingAsset", "GetPlayerSettingAsset", "Gets the value of the given player settings field for the player's current settings", Method_1406A33C0, Bind_14069BF00, Method_140867EB0);
    AddNativeMethod(methods, "GetPlayerSettingStringAsAsset", "GetPlayerSettingStringAsAsset", "Gets the value of the given player settings field for the player's current settings", Method_1406A3320, Bind_14069BF00, Method_140867EE0);
    AddMethod(methods, "GetCockpit", "ScriptGetCockpit", "Gets the player cockpit entity.", Method_1406A32C0, 13);
    AddMethod(methods, "GetAdsFraction", "GetZoomFrac", "Get the current ADS fraction amount [0-1]", Method_1406A3210, 1);
    AddMethod(methods, "GetFirstPersonProxy", "ScriptGetFirstPersonProxy", "Create and get the player's first person proxy", Method_1406A31B0, 13);
    AddMethod(methods, "GetPredictedFirstPersonProxy", "ScriptGetPredictedFirstPersonProxy", "Create and get the player's predicted first person proxy", Method_1406A3150, 13);
    AddNativeMethod(methods, "ViewOffsetEntity_SetEntity", "Script_ViewOffsetEntity_SetEntity", "Set view offset entity for first-person animation.", Method_1406A30D0, Bind_1406997E0, Method_140869F40);
    AddNativeMethod(methods, "ViewOffsetEntity_SetLerpInTime", "ViewOffsetEntity_SetLerpInTime", "Sets the lerp-in duration for the anim view entity (and view offset entity). Setting the entity resets the time to zero, so call this after setting the view entity.", Method_1406A3060, Bind_1406993D0, Method_14086AF80);
    AddNativeMethod(methods, "ViewOffsetEntity_SetLerpOutTime", "ViewOffsetEntity_SetLerpOutTime", "Sets the lerp-out duration for the anim view entity (and view offset entity). Setting the entity resets the time to zero, so call this after setting the view entity.", Method_1406A2FF0, Bind_1406993D0, Method_14086AF90);
    AddNativeMethod(methods, "GetAbilityDownBinding", "ScriptGetAbilityDownBinding", "Gets the TAPPED or HELD binding for the given +ability command.", Method_1406A2F40, Bind_1406990F0, Method_14067B680);
    AddNativeMethod(methods, "GetAbilityUpBinding", "ScriptGetAbilityUpBinding", "Gets the TAPPED or HELD binding for the given +ability command.", Method_1406A2E90, Bind_1406990F0, Method_14067B720);
    AddMethod(methods, "SetLookStickDebounce", "Script_SetLookStickDebounce", "", Method_1406A2E40, 0, nullptr, nullptr, "void", "", nullptr, 0);
    AddMethod(methods, "ClearLookStickDebounce", "Script_ClearLookStickDebounce", "", Method_1406A2DF0, 0, nullptr, nullptr, "void", "", nullptr, 0);
    AddMethod(methods, "DisableWeapon", "Weapon_Disable_Script", "Disable the player's weapon", Method_1406A2DA0, 0);
    AddMethod(methods, "DisableWeaponWithSlowHolster", "Weapon_DisableWithSlowHolster_Script", "", Method_1406A2D50, 0);
    AddMethod(methods, "EnableWeapon", "Weapon_Enable_Script", "Enable the player's weapon", Method_1406A2D00, 0);
    AddMethod(methods, "EnableWeaponWithSlowDeploy", "Weapon_EnableWithSlowDeploy_Script", "", Method_1406A2CB0, 0);
    AddNativeMethod(methods, "DelayEnableWeaponWithSlowDeploy", "Weapon_DelayEnableWithSlowDeploy_Script", "", Method_1406A2C40, Bind_1406993D0, Method_1407D0C60);
    AddMethod(methods, "HolsterWeapon", "Weapon_Holster_Script", "Holster player's weapon with slower holster animation", Method_1406A2BF0, 0);
    AddMethod(methods, "DeployWeapon", "Weapon_Deploy_Script", "Pull out the player's weapon using slow deploy animation", Method_1406A2BA0, 0);
    AddMethod(methods, "DisableWeaponViewModel", "Weapon_DisableViewModel", "Disable the player's weapon viewmodel", Method_1406A2B50, 0);
    AddMethod(methods, "EnableWeaponViewModel", "Weapon_EnableViewModel", "Enable the player's weapon viewmodel", Method_1406A2B00, 0);
    AddMethod(methods, "GetDodgePower", "Script_GetDodgePower", "Gets the raw dodge power of the suit", Method_1406A2A50, 1);
    AddMethod(methods, "GetSuitPower", "Script_GetSuitPower", "Gets the percentage of \"suit power\" remaining (used for sprint, etc)", Method_1406A2A50, 1);
    AddMethod(methods, "GetSuitJumpPower", "Script_GetSuitJumpPower", "Gets the percentage of \"suit jump power\" remaining (used for double jump)", Method_1406A29A0, 1);
    AddMethod(methods, "GetSuitGrapplePower", "Script_GetSuitGrapplePower", "Gets the percentage of \"grapple power\" remaining", Method_1406A28F0, 1);
    AddMethod(methods, "IsTalking", "Script_IsTalking", "Returns true if the player is currently speaking over voice chat (and we can hear them)", Method_1406A2890, 6);
    AddMethod(methods, "HasMic", "Script_HasMic", "Returns true if the player has a mic plugged in", Method_1406A2830, 6);
    AddMethod(methods, "InPartyChat", "Script_InPartyChat", "Returns true if the player is in party chat", Method_1406A27D0, 6);
    AddMethod(methods, "IsVoiceMuted", "Script_IsVoiceMuted", "Returns true if the player is muted", Method_1406A2770, 6);
    AddMethod(methods, "IsTextMuted", "Script_IsTextMuted", "Returns true if the player is muted", Method_1406A2710, 6);
    AddMethod(methods, "GetUseEntity", "Script_GetUseEntity", "Gets the use entity that would be found if the player tried to use something this frame", Method_1406A26B0, 13);
    AddMethod(methods, "IsWallRunning", "IsWallRunning", "Returns whether the player is wallrunning", Method_1406A2650, 6);
    AddMethod(methods, "IsWallHanging", "IsWallHanging", "Returns whether the player is wall-hanging.", Method_1406A25F0, 6);
    AddMethod(methods, "IsSprinting", "IsSprinting", "Returns whether the player is sprinting", Method_1406A2590, 6);
    AddMethod(methods, "IsDoubleJumping", "IsDoubleJumping", "Returns whether the player is in the middle of a double-jump.", Method_1406A2530, 6);
    AddMethod(methods, "IsDodging", "IsDodging", "Returns whether the player is dodging.", Method_1406A24D0, 6);
    AddMethod(methods, "IsTraversing", "IsTraversing", "Returns whether the player is traversing (i.e. mantle or window anims).", Method_1406A2470, 6);
    AddMethod(methods, "IsMantling", "IsMantling", "Returns whether the player is mantling.", Method_1406A2410, 6);
    AddMethod(methods, "HasGrapple", "HasGrapple", "Returns whether this player has grapple available in general.", Method_1406A23B0, 6);
    AddMethod(methods, "MayGrapple", "MayGrapple", "Returns whether this player can grapple the surface they're looking at.", Method_1406A2350, 6);
    AddMethod(methods, "IsSliding", "IsSliding", "Returns whether the player is sliding", Method_1406A22F0, 6);
    AddMethod(methods, "Player_GetFreefallStartTime", "Player_GetFreefallStartTime", "Return time freefall started", Method_1406A2240, 1);
    AddMethod(methods, "Player_GetFreefallEndTime", "Player_GetFreefallEndTime", "Return time freefall ended", Method_1406A2190, 1);
    AddMethod(methods, "Player_GetFreefallAnticipateStartTime", "Player_GetFreefallAnticipateStartTime", "Return time freefall anticipation started", Method_1406A20E0, 1);
    AddMethod(methods, "Player_GetFreefallAnticipateEndTime", "Player_GetFreefallAnticipateEndTime", "Return time freefall anticipation ended", Method_1406A2030, 1);
    AddMethod(methods, "Player_IsFreefalling", "Player_IsFreefalling", "Returns true if the player is freefalling", Method_1406A1FD0, 6);
    AddMethod(methods, "Player_IsFreefallAnticipating", "Player_IsFreefallAnticipating", "Returns true if the player is freefalling and about to land", Method_1406A1F70, 6);
    AddMethod(methods, "Player_GetFreefallDistanceToLand", "Player_GetFreefallDistanceToLand", "", Method_1406A1EC0, 1);
    AddMethod(methods, "Skydive_GetStrafeAngle", "Skydive_GetStrafeAngle", "", Method_1406A1E10, 1);
    AddMethod(methods, "Skydive_GetSpeed", "Skydive_GetSpeed", "", Method_1406A1D60, 1);
    AddMethod(methods, "Skydive_GetDiveAngle", "Skydive_GetDiveAngle", "", Method_1406A1CB0, 1);
    AddNativeMethod(methods, "Skydive_SetFreelookMode", "Skydive_SetFreelookMode", "", Method_1406A1C50, Bind_140698EA0, Method_140871030);
    AddMethod(methods, "Skydive_IsFreelooking", "Skydive_IsFreelooking", "", Method_1406A1BF0, 6);
    AddMethod(methods, "Skydive_GetFreelookLockedAngle", "Skydive_GetFreelookLockedAngle", "", Method_1406A1B20, 3);
    AddMethod(methods, "Skydive_IsFollowing", "Skydive_IsFollowing", "", Method_1406A1AC0, 6);
    AddNativeMethod(methods, "Skydive_FollowPlayer", "Skydive_FollowPlayer", "", Method_1406A1A40, Bind_1406997E0, Method_1408710D0);
    AddMethod(methods, "Skydive_StopFollowing", "Skydive_StopFollowing", "", Method_1406A19F0, 0);
    AddMethod(methods, "Skydive_QueueStopFollowing", "Skydive_QueueStopFollowing", "", Method_1406A19A0, 0);
    AddMethod(methods, "IsObserver", "IsObserver", "Returns whether the player is in an observer mode", Method_1406A1940, 6);
    AddMethod(methods, "GetObserverMode", "GetObserverMode", "Returns the player's observer mode", Method_1406A1890, 5);
    AddMethod(methods, "GetObserverTarget", "GetObserverTarget", "Returns the player's observer target", Method_1406A1830, 13);
    AddMethod(methods, "IsThirdPersonObserver", "IsThirdPersonObserver", "", Method_1406A17D0, 6);
    AddMethod(methods, "IsInThirdPersonReplay", "IsInThirdPersonReplay", "Returns if this player is in a third person replay (usually when killed by AI)", Method_1406A1770, 6);
    AddMethod(methods, "IsBot", "IsBot", "Returns true if this player is a bot", Method_1406A1710, 6);
    AddMethod(methods, "IsPlayback", "IsPlayback", "Returns true if this player is a a bot created to play back a recording from 'bot_record'", Method_1406A16B0, 6);
    AddNativeMethod(methods, "PlayerMelee_StartAttack", "PlayerMelee_StartAttack", "Let code know a melee attack has started", Method_1406A1640, Bind_140698290, Method_140868280);
    AddMethod(methods, "PlayerMelee_EndAttack", "PlayerMelee_EndAttack", "Let code know a melee attack has ended", Method_1406A15F0, 0);
    AddMethod(methods, "PlayerMelee_IsAttackActive", "PlayerMelee_IsAttackActive", "Let script query whether a melee attack is currently started", Method_1406A1590, 6);
    AddMethod(methods, "PlayerMelee_IsSprintAttack", "PlayerMelee_IsSprintAttack", "Returns true if currently doing a melee attack and the attack was started while sprinting", Method_1406A1530, 6);
    AddNativeMethod(methods, "PlayerMelee_SetAttackHitEntity", "PlayerMelee_SetAttackHitEntity", "Let code know the melee attack hit something (so code will stop the lunge movement)", Method_1406A14B0, Bind_1406997E0, Method_140868630);
    AddNativeMethod(methods, "PlayerMelee_SetAttackRecoveryShouldBeQuick", "PlayerMelee_SetAttackRecoveryShouldBeQuick", "", Method_1406A1450, Bind_140698EA0, Method_1408686E0);
    AddMethod(methods, "PlayerMelee_GetAttackHitEntity", "PlayerMelee_GetAttackHitEntity", "Let script query whether the melee attack hit flag has been set", Method_1406A13F0, 13);
    AddNativeMethod(methods, "PlayerMelee_SetState", "PlayerMelee_Script_SetState", "Sets scripted melee state (arbitrary integer)", Method_1406A1380, Bind_140698290, Method_140869360);
    AddMethod(methods, "PlayerMelee_GetState", "PlayerMelee_Script_GetState", "Gets scripted melee state (arbitrary integer)", Method_1406A12D0, 5);
    AddNativeMethod(methods, "SetTitanEmbarkEnabled", "SetTitanEmbarkEnabled", "", Method_1406A1270, Bind_140698EA0, Method_14085E880);
    AddMethod(methods, "GetTitanEmbarkEnabled", "GetTitanEmbarkEnabled", "", Method_1406A1210, 6);
    AddNativeMethod(methods, "SetTitanDisembarkEnabled", "SetTitanDisembarkEnabled", "", Method_1406A11B0, Bind_140698EA0, Method_14085E8A0);
    AddMethod(methods, "GetTitanDisembarkEnabled", "GetTitanDisembarkEnabled", "", Method_1406A1150, 6);
    AddMethod(methods, "SetMeleeDisabled", "Script_SetMeleeDisabled", "Increments disabled melee counter", Method_1406A1100, 0);
    AddMethod(methods, "ClearMeleeDisabled", "Script_ClearMeleeDisabled", "Decrements disabled melee counter", Method_1406A10B0, 0);
    AddMethod(methods, "GetMeleeDisabled", "Script_GetMeleeDisabled", "Gets the disabled melee counter", Method_1406A1000, 5);
    AddNativeMethod(methods, "Lunge_SetTargetEntity", "Lunge_SetTargetEntity", "Make the player lerp towards the given target", Method_1406A0F80, Bind_140699C20, Method_140868920);
    AddMethod(methods, "Lunge_GetTargetEntity", "Lunge_GetTargetEntity", "Get the current lunge target", Method_1406A0F20, 13);
    AddNativeMethod(methods, "Lunge_SetTargetPosition", "Lunge_SetTargetPosition", "Make the player lerp towards the given position", Method_1406A0EC0, Bind_140699C90, Method_140868CA0);
    AddMethod(methods, "Lunge_GetTargetPosition", "Lunge_GetTargetPosition", "Get the position the player is lunging towards", Method_1406A0DF0, 3);
    AddNativeMethod(methods, "Lunge_SetEndPositionOffset", "Lunge_SetEndPositionOffset", "", Method_1406A0D90, Bind_140699C90, Method_1408688E0);
    AddMethod(methods, "Lunge_GetEndPositionOffset", "Lunge_GetEndPositionOffset", "", Method_1406A0CC0, 3);
    AddMethod(methods, "Lunge_ClearTarget", "Lunge_ClearTarget", "Clears any lunging currently going on", Method_1406A0C70, 0);
    AddMethod(methods, "Lunge_EnableFlying", "Lunge_EnableFlying", "Allow the lunge to fly into the air, if it needs to", Method_1406A0C20, 0);
    AddNativeMethod(methods, "Lunge_LockPitch", "Lunge_LockPitch", "Whether lunging to adjust the player's view pitch", Method_1406A0BC0, Bind_140698EA0, Method_140869090);
    AddMethod(methods, "Lunge_GetSmoothTime", "Lunge_GetSmoothTime", "Returns how long the lunge will last for", Method_1406A0B10, 1);
    AddNativeMethod(methods, "Lunge_SetSmoothTime", "Lunge_SetSmoothTime", "Sets how long it takes to lunge to the target", Method_1406A0AA0, Bind_1406993D0, Method_140869120);
    AddNativeMethod(methods, "Lunge_SetMaxTime", "Lunge_SetMaxTime", "Sets maximum time for how long a lunge will go on for", Method_1406A0A30, Bind_1406993D0, Method_140869170);
    AddNativeMethod(methods, "Lunge_SetMaxEndSpeed", "Lunge_SetMaxEndSpeed", "Sets the maximum speed the player can end lunging with", Method_1406A09C0, Bind_1406993D0, Method_1408691C0);
    AddMethod(methods, "Lunge_IsActive", "Lunge_IsActive", "Is the player lunging.", Method_1406A0960, 6);
    AddMethod(methods, "Lunge_IsLungingToEntity", "Lunge_IsLungingToEntity", "Is the player lunging towards an entity", Method_1406A0900, 6);
    AddMethod(methods, "Lunge_IsLungingToPosition", "Lunge_IsLungingToPosition", "Is the player lunging towards a position", Method_1406A08A0, 6);
    AddMethod(methods, "Lunge_IsGroundExecute", "Lunge_IsGroundExecute", "Is the player lunging to ground execute", Method_1406A0840, 6);
    AddMethod(methods, "Lunge_GetStartPositionOffset", "Lunge_GetStartPositionOffset", "Returns the initial relative position of the player from the lunge target", Method_1406A0770, 3);
    AddMethod(methods, "GetPlayerRagdoll", "Script_GetPlayerRagdoll", "Gets the ragdoll of the player on the client", Method_1406A0710, 13);
    AddNativeMethod(methods, "RumbleEffect", "Script_RumbleEffect", "Plays a controller rumble on the current player. Takes three parameters: rumble index (the wave pattern of the vibration or 0 to stop all rumbles), rumble data (optional data for the rumble flags parameter that follows), and rumble flags (additional flags for the rumble). See rumble_shared.h for further details.", Method_1406A0670, Bind_14069BF70, Method_1408693D0);
    AddMethod(methods, "EnableSlowMo", "Script_EnableSlowMo", "", Method_1406A0620, 0);
    AddMethod(methods, "DisableSlowMo", "Script_DisableSlowMo", "", Method_1406A05D0, 0);
    AddNativeMethod(methods, "CockpitJolt", "CockpitJolt", "", Method_1406A0560, Bind_14069C040, Method_14067DCC0);
    AddMethod(methods, "GetCrosshairPos", "Script_GetCrosshairPos", "Gets crosshair position as a fraction of screen size (0..1)", Method_1406A0490, 36);
    AddNativeMethod(methods, "GetPlayerGameStat", "Script_GetPlayerGameStat", "Gets the defense score for this player", Method_1406A03D0, Bind_140698D50, Method_14067E540);
    AddMethod(methods, "GetZoomFrac", "GetZoomFrac", "Get how zoomed-in a player is. Result is between (0.0, 1.0).", Method_1406A3210, 1);
    AddMethod(methods, "GetLastTimeDamagedByOtherPlayer", "GetLastTimeDamagedByOtherPlayer", "", Method_1406A0320, 1, nullptr, nullptr, "float", "", nullptr, 0);
    AddMethod(methods, "GetLastTimeDamagedByNPC", "GetLastTimeDamagedByNPC", "", Method_1406A0270, 1, nullptr, nullptr, "float", "", nullptr, 0);
    AddMethod(methods, "GetLastTimeDidDamageToOtherPlayer", "GetLastTimeDidDamageToOtherPlayer", "", Method_1406A01C0, 1, nullptr, nullptr, "float", "", nullptr, 0);
    AddMethod(methods, "GetLastTimeDidDamageToNPC", "GetLastTimeDidDamageToNPC", "", Method_1406A0110, 1, nullptr, nullptr, "float", "", nullptr, 0);
    AddMethod(methods, "GetPlayerMins", "GetPlayerMins", "Returns player's minimum bounds", Method_1406A00B0, 3);
    AddMethod(methods, "GetPlayerMaxs", "GetPlayerMaxs", "Returns player's maximum bounds", Method_1406A0050, 3);
    AddMethod(methods, "IsZiplining", "Zipline_IsZiplining", "Returns true if the player is ziplining (in either direction)", Method_14069FFF0, 6);
    AddMethod(methods, "IsZipliningInReverse", "Zipline_IsZipliningInReverse", "Returns true if the player is ziplining in reverse", Method_14069FF90, 6);
    AddMethod(methods, "Zipline_IsZipliningVertically", "Zipline_IsZipliningVertically", "Returns true if the player is ziplining vertically", Method_14069FF30, 6);
    AddMethod(methods, "IsMountingZipline", "Zipline_IsMountingZipline", "Returns true if the player is mounting a zipline", Method_14069FED0, 6);
    AddMethod(methods, "Zipline_GetActiveZipline", "Zipline_GetActiveZipline", "Get the zipline entity the player is currently using", Method_14069FE70, 13);
    AddMethod(methods, "Zipline_GetLastZipline", "Zipline_GetLastZipline", "Get the zipline entity the player was last using", Method_14069FE10, 13);
    AddMethod(methods, "SmartAmmo_GetHighestLockOnMeFraction", "SmartAmmo_GetHighestLockOnMeFraction", "Returns the highest fraction value a smart-ammo-enabled weapon has locked onto this entity right now", Method_14069FD60, 1);
    AddMethod(methods, "SmartAmmo_GetPreviousHighestLockOnMeFraction", "SmartAmmo_GetPreviousHighestLockOnMeFraction", "Returns the previous highest fraction value", Method_14069FCB0, 1);
    AddMethod(methods, "SmartAmmo_GetHighestLocksOnMeEntities", "SmartAmmo_Script_GetHighestLocksOnMeEntities", "Returns an array of the weapon entities with the highest fraction/locks on us", Method_14069FBE0, 36, nullptr, nullptr, "array< entity >", "", nullptr, 0);
    AddMethod(methods, "SetOneHandedWeaponUsageOn", "Script_SetOneHandedWeaponUsageOn", "Enable one-handed weapon anims.", Method_14069FB90, 0);
    AddMethod(methods, "SetOneHandedWeaponUsageOff", "Script_SetOneHandedWeaponUsageOff", "Disable one-handed weapon anims.", Method_14069FB40, 0);
    AddNativeMethod(methods, "SetSafeHealthFrac", "SetSafeHealthFrac", "Set the safe health fraction used by some titan material proxies.", Method_14069FAD0, Bind_1406993D0, Method_14067E5A0);
    AddMethod(methods, "StartArcCannon", "StartArcCannon", "Tell code that we are starting the arc cannon effect on this player.", Method_14069FA80, 0);
    AddMethod(methods, "StopArcCannon", "StopArcCannon", "Tell code to stop the arc cannon effect on this player.", Method_14069FA30, 0);
    AddNativeMethod(methods, "SetActivateBoost", "Script_SetActivateBoost", "Sets if boost should be activated", Method_14069F9D0, Bind_140698EA0, Method_140864740);
    AddNativeMethod(methods, "SetBoostMeter", "Script_SetBoostMeter", "", Method_14069F960, Bind_1406993D0, Method_140864750);
    AddNativeMethod(methods, "CanUseJetpack", "Script_CanUseJetpack", "", Method_14069F8F0, Bind_14069C0E0, Method_140864790);
    AddNativeMethod(methods, "SetActivateJetpack", "Script_SetActivateJetpack", "Set if jetpack should be activated", Method_14069F890, Bind_140698EA0, Method_1408647A0);
    AddMethod(methods, "GetSyncedEntity", "Script_GetSyncedEntity", "Gets the entity that should be time-aligned with the player", Method_14069F830, 13);
    AddMethod(methods, "GetHotDropImpactTime", "GetHotDropImpactTime", "Returns time of the hot drop impact", Method_14069F780, 1);
    AddMethod(methods, "GetOutOfBoundsDeadTime", "GetOutOfBoundsDeadTime", "Returns time that the player will die if he stays out of bounds", Method_14069F6D0, 1);
    AddMethod(methods, "GetObjectiveIndex", "GetObjectiveIndex", "Get index that client script can use for objective info", Method_14069F620, 5);
    AddMethod(methods, "GetObjectiveEntity", "GetObjectiveEntity", "Get entity that client script can use for objectives", Method_14069F5C0, 13);
    AddMethod(methods, "GetObjectiveEndTime", "GetObjectiveEndTime", "Get time when the object will expire", Method_14069F510, 1);
    AddMethod(methods, "GetVoicePackIndex", "GetVoicePackIndex", "Get index that client script can use for voice pack info", Method_14069F460, 5);
    AddMethod(methods, "GetCinematicEventFlags", "GetCinematicEventFlags", "", Method_14069F3B0, 5);
    AddNativeMethod(methods, "HasPassive", "HasPassive", "", Method_14069F330, Bind_140698220, Method_14066F9A0);
    AddMethod(methods, "GetForcedDialogueOnly", "GetForcedDialogueOnly", "", Method_14069F2D0, 6);
    AddMethod(methods, "GetTitanBuildTime", "GetTitanBuildTime", "", Method_14069F220, 1);
    AddMethod(methods, "GetTitanBubbleShieldTime", "GetTitanBubbleShieldTime", "", Method_14069F170, 1);
    AddMethod(extended, "GetPersistentVar", "GetPersistentVar", "", Method_14069C150, 33, nullptr, nullptr, "result", "\"variableName\"", ".s", 0);
    AddMethod(extended, "GetPersistentVarAsInt", "GetPersistentVarAsInt", "", Method_14069C1A0, 5, nullptr, nullptr, "int", "\"variableName\"", ".s", 0);
    AddMethod(methods, "HasBadReputation", "DoesPlayerHaveBadReputation", "Returns true if this player has a bad reputation", Method_14069F110, 6);
    AddMethod(methods, "GetXP", "GetXP", "Gets the player's XP", Method_14069F060, 5);
    AddMethod(methods, "GetLevel", "GetLevel", "Gets the player's Level", Method_14069EFB0, 5);
    AddMethod(methods, "GetGen", "GetGen", "Gets the player's generation", Method_14069EF00, 5);
    AddMethod(methods, "GetRank", "GetRank", "Gets the player's rank", Method_14069EE50, 5);
    AddMethod(methods, "IsPlayingRanked", "IsPlayingRanked", "Find out if the player is playing in ranked mode", Method_14069EDF0, 6);
    AddMethod(methods, "IsStanding", "IsStanding", "Returns if the player is standing.", Method_14069ED90, 6);
    AddMethod(methods, "IsCrouched", "IsCrouched", "Returns if the player is crouched.", Method_14069ED30, 6);
    AddMethod(methods, "CanStand", "CanStand", "Returns true if the player is already standing or has space to stand", Method_14069ECD0, 6);
    AddNativeMethod(methods, "Grapple", "Grapple", "Toggles grapple", Method_14069EC60, Bind_14069C0E0, Method_14086D160);
    AddMethod(methods, "GrappleDetach", "GrappleDetach", "", Method_14069EC10, 0);
    AddMethod(methods, "IsGrappleActive", "IsGrappleActive", "Checks if grapple hook is deployed (not necessarily attached).", Method_14069EBB0, 6);
    AddMethod(methods, "IsGrappleAttached", "IsGrappleAttached", "Checks if grapple hook is attached (not necessarily pulling yet).", Method_14069EB50, 6);
    AddMethod(methods, "IsGrapplePulling", "IsGrapplePulling", "Checks if grapple hook is pulling the player.", Method_14069EAF0, 6);
    AddMethod(methods, "IsGrapplingZipline", "IsGrapplingZipline", "", Method_14069EA90, 6);
    AddMethod(methods, "GetGrappleHook", "Script_GetGrappleHook", "Gets the grapple hook entity for this player.", Method_14069EA30, 13);
    AddNativeMethod(methods, "SetGrappleAutoAimTarget", "SetGrappleAutoAimTarget", "Make grapple seek out this target when it is fired", Method_14069E9B0, Bind_1406997E0, Method_14086D0A0);
    AddMethod(methods, "GetGrappleAutoAimTarget", "GetGrappleAutoAimTarget", "", Method_14069E950, 13);
    AddMethod(methods, "GetSkillMU", "GetSkillMU", "", Method_14069E8A0, 1);
    AddMethod(methods, "GetPilotClassIndex", "GetPilotClassIndex", "Get the players pilot class index.", Method_14069E7F0, 5);
    AddMethod(methods, "IsBoosting", "IsBoosting", "Returns true if the player is currently boosting", Method_14069E790, 6);
    AddMethod(methods, "IsGliding", "IsGliding", "Returns true if the player is currently gliding", Method_14069E730, 6);
    AddMethod(methods, "GetGlideMeter", "GetGlideMeter", "Returns current glide meter value", Method_14069E680, 1);
    AddMethod(methods, "IsHovering", "IsHovering", "Returns true if the player is currently hovering", Method_14069E620, 6);
    AddMethod(methods, "IsHoverEnabled", "IsHoverEnabled", "Returns true if the player can hover", Method_14069E5C0, 6);
    AddMethod(methods, "IsInAirSlowMo", "IsInAirSlowMo", "Returns true if the player is in air slowmo", Method_14069E560, 6);
    AddNativeMethod(methods, "GetTitanTarget", "Script_GetTitanTarget", "Get a titan available for smart targeting type uses.", Method_14069E4C0, Bind_14069C1F0, Method_14086DD60);
    AddNativeMethod(methods, "IsInputCommandHeld", "IsInputCommandHeld", "Indicates if the specified input command is being pressed. Only works for the local view player.", Method_14069E440, Bind_140698220, Method_14086E7A0);
    AddNativeMethod(methods, "IsInputCommandPressed", "IsInputCommandPressed", "Indicates if the specified input command was pressed this frame. Only works for the local view player.", Method_14069E3C0, Bind_140698220, Method_14086E7B0);
    AddNativeMethod(methods, "IsInputCommandReleased", "IsInputCommandReleased", "Indicates if the specified input command was released this frame. Only works for the local view player.", Method_14069E340, Bind_140698220, Method_14086E7C0);
    AddNativeMethod(methods, "IsUserCommandButtonHeld", "IsUserCommandButtonHeld", "Looks at the latest raw usercommand input for the given local player.", Method_14069E2C0, Bind_140698220, Method_14086E7D0);
    AddMethod(methods, "GetInputAxisForward", "ScriptGetInputAxisForward", "Gets the amount the left stick or WASD keys are pressed forward between -1 to 1.", Method_14069E210, 1);
    AddMethod(methods, "GetInputAxisRight", "ScriptGetInputAxisRight", "Gets the amount the left stick or WASD keys are pressed right between -1 to 1.", Method_14069E160, 1);
    AddNativeMethod(methods, "GetPlayerNetBool", "Script_GetPlayerNetBool", "Gets a bool network variable on the player (see RegisterNetworkedVariable)", Method_14069E0F0, Bind_140317360, Method_14086EAB0);
    AddNativeMethod(methods, "GetPlayerNetInt", "Script_GetPlayerNetInt", "Gets an int network variable on the player (see RegisterNetworkedVariable)", Method_14069E030, Bind_1406981B0, Method_14086EBD0);
    AddNativeMethod(methods, "GetPlayerNetFloat", "Script_GetPlayerNetFloat", "Gets a float network variable on the player (see RegisterNetworkedVariable)", Method_14069DF70, Bind_140699440, Method_14086EC80);
    AddNativeMethod(methods, "GetPlayerNetTime", "Script_GetPlayerNetTime", "Gets a time (float) network variable on the player (see RegisterNetworkedVariable)", Method_14069DEB0, Bind_140699440, Method_14086ED30);
    AddNativeMethod(methods, "GetPlayerNetEnt", "Script_GetPlayerNetEnt", "Gets an entity network variable on the player (see RegisterNetworkedVariable)", Method_14069DE40, Bind_14069A750, Method_14086EE40);
    AddNativeMethod(methods, "StartEffectOnPlayerHands", "Script_StartEffectOnPlayerHands", "", Method_14069DDD0, Bind_14069C2C0, Method_140683AB0, "void", "asset, string");
    AddMethod(methods, "StopEffectOnPlayerHands", "Script_StopEffectOnPlayerHands", "", Method_14069DD80, 0);
    AddNativeMethod(methods, "SetHandsEffectControlPoint", "Script_SetHandsEffectControlPoint", "Sets a value of a control point on the player hands effect", Method_14069DD10, Bind_14069C360, Method_140683CF0);
    AddNativeMethod(methods, "SetFOVScale", "SetFOVScale", "TEMPDEV_SetFOVScale( scale, lerp_time ). Sets a scale on FOV, lerping to the desired scale over the specified duration.", Method_14069DC80, Bind_1406995A0, Method_140683E20);
    AddMethod(methods, "GetCommunityName", "GetCommunityName", "Gets the name of the community this player is currently playing in", Method_14069DBF0, 34);
    AddMethod(methods, "GetFaction", "GetFaction", "Gets the name of the faction this player is currently playing for", Method_14069DB60, 34);
    AddMethod(methods, "GetLocalGravityDirection", "GetLocalGravityDirection", "", Method_14069DA90, 3);
    AddMethod(methods, "GetLocalGravityStrength", "GetLocalGravityStrength", "", Method_14069D9E0, 1);
    AddMethod(methods, "GetMinimapTargetZoomScale", "Script_GetMinimapTargetZoomScale", "Zoom scale lerps over time, this returns the final target after the lerp", Method_14069D930, 1);
    AddMethod(methods, "GetMinimapCurrentZoomScale", "Script_GetMinimapCurrentZoomScale", "Zoom scale lerps over time, this returns the current value of the minimap zoom scale", Method_14069D880, 1);
    AddMethod(methods, "GetGrappleWeapon", "Script_GetGrappleWeapon", "", Method_14069D820, 13);
    AddMethod(methods, "GetTrackEntityDistanceMode", "GetTrackEntityDistanceMode", "\"scriptOffset\", \"scriptOffsetClientOnly\" or \"convar\". Returns whether it uses the old method: distance set by convars c_maxdistance and cam_idealdist, or uses the new offset set by SetTrackEntityOffset.", Method_14069D790, 34);
    AddNativeMethod(methods, "SetTrackEntityOffsetDistance", "SetTrackEntityOffsetDistance", "", Method_14069D720, Bind_1406993D0, Method_140871370);
    AddNativeMethod(methods, "SetTrackEntityOffsetHeight", "SetTrackEntityOffsetHeight", "", Method_14069D6B0, Bind_1406993D0, Method_140871390);
    AddMethod(methods, "GetTrackEntityOffsetDistance", "GetTrackEntityOffsetDistance", "", Method_14069D600, 1);
    AddMethod(methods, "GetTrackEntityOffsetHeight", "GetTrackEntityOffsetHeight", "", Method_14069D550, 1);
    AddMethod(methods, "GetLastCycleSlot", "Script_GetLastCycleSlot", "Returns the last main weapon slot that the player had cycled to.", Method_14069D4A0, 5);
    AddMethod(methods, "IsShadowForm", "Script_IsShadowForm", "Is this player in shadow form?", Method_14069D440, 6);
    AddNativeMethod(methods, "KnockBack", "KnockBack", "", Method_14069D3D0, Bind_14069C040, Method_1408713F0);
}
} // namespace src_u6

// --- Merged from ce2_sentry_large.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_NPC_SentryTurret::vfunc_232 (TurretEvent).
// ---------------------------------------------------------------------------

namespace Sentry
{
struct Inventory
{
    byte pad[0x44];
    unsigned active;
};
struct Turret
{
    struct Functions
    {
        void *pad[265];
        Inventory *(*GetInventory)(Turret*);
    } *vt;
    byte pad[0x19e9 - 8];
    bool enabled;
    byte pad2[0x1a34 - 0x19ea];
    int config;
    byte pad3[0x20];
    int next;
};
struct Config
{
    byte pad[0x17c8];
    int count;
    int attachments[191];
};
struct Weapon
{
    byte pad[0x1a44];
    int alternate;
    byte pad2[0x2880 - 0x1a48];
    const char *effects[13];
};
struct Entry
{
    Weapon *entity;
    unsigned serial;
    byte pad[20];
};

extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern Config *g_Config_16570C5C0;
    void BaseEvent_140602850(Turret*, void*, void*, int, const char*, void*, void*);
    void Effect_140A00B50(Weapon*, const char*, const char*, int, int, int, bool, bool, int);
}

// @decomp va=0x140640510 symbol=TurretEvent_140640510 status=cleaned name=C_NPC_SentryTurret::vfunc_232 subsys=client_entities
extern "C" void TurretEvent_140640510(Turret *turret, void *origin, void *angles, int event,
                                     const char *options, void *context, void *data)
{
    if (event != 16 && event != 18 && event != 105)
    {
        if (event != 55)
            return BaseEvent_140602850(turret, origin, angles, event, options, context, data);
        turret->enabled = *options == '1';
        return;
    }

    unsigned handle = turret->vt->GetInventory(turret)->active;
    if (handle == ~0u)
        return;
    Entry& entry = g_Entities_141F33F58[(u16)handle];
    Weapon *weapon = entry.serial == (handle >> 16) ? entry.entity : nullptr;
    if (!weapon)
        return;

    Config& cfg = g_Config_16570C5C0[turret->config];
    int attachment = cfg.attachments[turret->next++];
    if (turret->next >= cfg.count)
        turret->next = 0;

    const char *first, *second;
    if (weapon->alternate > 0 && ((turret->next - 1) & 1))
    {
        first = weapon->effects[12];
        second = weapon->effects[4];
    }
    else
    {
        first = weapon->effects[8];
        second = weapon->effects[0];
    }
    if (*first)
        Effect_140A00B50(weapon, "", first, -1, attachment, -1, false, false, 0);
    if (*second)
        Effect_140A00B50(weapon, "", second, -1, attachment, -1, false, false, 0);
}
}
} // namespace src_u7

// --- Merged from ce2_shattered_large.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitMaterials.
// ---------------------------------------------------------------------------

namespace Shattered
{

static FORCEINLINE byte Lower(byte c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static FORCEINLINE char *FindText(char *text, const char *search)
{
    if (!text || !search)
        return nullptr;
    for (; *text; ++text)
    {
        if (Lower(*text) != Lower(*search))
            continue;
        const char* match = text + 1;
        const char* test = search + 1;
        while (*test)
        {
            if (!*match)
                return nullptr;
            if (Lower(*match) != Lower(*test))
                break;
            ++match;
            ++test;
        }
        if (!*test)
            return text;
    }
    return nullptr;
}

struct Material
{
    struct Functions
    {
        void *pad[12];
        void (*AddRef)(Material*);
        void (*Release)(Material*);
        void *pad2[30];
        bool (*IsBorrowed)(Material*);
    } *vt;
};
struct Materials
{
    struct Functions
    {
        void *pad[103];
        Material *(*Find)(Materials*, const char*, byte, int, bool, void*);
    } *vt;
};
struct Renderable
{
    struct Functions
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct ModelInfo
{
    struct Functions
    {
        void *pad[20];
        const char *(*GetName)(ModelInfo*, void*);
    } *vt;
};

extern "C" ModelInfo *g_ModelInfo_14D413E20;
extern "C" Materials *g_Materials_14D40B378;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

struct MaterialRef
{
    Material *material;
    bool borrowed;
    FORCEINLINE void Set(Material *replacement)
    {
        if (material == replacement)
            return;
        if (material && g_Materials_14D40B378)
        {
            if (!borrowed)
                material->vt->Release(material);
            material = nullptr;
        }
        material = replacement;
        if (replacement)
        {
            replacement->vt->AddRef(replacement);
            borrowed = material->vt->IsBorrowed(material);
        }
    }
};
struct EdgeTexture
{
    int index, style;
    MaterialRef ref;
};
struct Surface
{
    byte pad[16];
    Renderable render;
    byte pad2[0xd88 - 24];
    MaterialRef solid;
    byte pad3[0x18];
    EdgeTexture edges[4][3];
};

extern "C" void InitMaterial_14032C440(MaterialRef*, Material*);

static FORCEINLINE Material *FindMaterial(const char *name, int group)
{
    return g_Materials_14D40B378->vt->Find(g_Materials_14D40B378, name, 6, group, true, nullptr);
}

// @decomp va=0x140638e00 symbol=InitMaterials_140638E00 status=cleaned name=InitMaterials subsys=client_entities
extern "C" void InitMaterials_140638E00(Surface *self)
{
    auto functions = g_ModelInfo_14D413E20->vt;
    const char *name = functions->GetName(g_ModelInfo_14D413E20, self->render.vt->GetModel(&self->render));
    if (!name)
        return;

    char path[512], base[512], solid[512];
    strcpy(path, name);
    char *marker = FindText(path, "breakable");
    *marker = 0;
    strcpy(base, path);
    strcat(base, "shattered");
    strcat(base, marker + 9);
    strcpy(solid, base);
    strcat(solid, "_solid");
    InitMaterial_14032C440(&self->solid, FindMaterial(solid, 3));

    for (int edge = 0; edge < 4; ++edge)
    {
        for (int style = 0; style < 3; ++style)
        {
            Format_14047CBE0(path, sizeof(path), "%s_0%d%c", base, 3 - style, "abcd"[edge]);
            Materials *system = g_Materials_14D40B378;
            EdgeTexture& texture = self->edges[edge][style];
            texture.index = 0xffff;
            texture.style = style;
            texture.ref.Set(system->vt->Find(system, path, 6, 9, true, nullptr));
        }
    }
}
}
} // namespace src_u8

// --- Merged from ce2_startparticle_large.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystem::vfunc_2 (ParticleSystem_Start).
// ---------------------------------------------------------------------------

namespace
{
struct ParticleState
{
    byte pad[0xF8];
    int parent;
    byte pad1[0x9E0 - 0xFC];
    int index;
    byte pad2[4];
    bool restart;
    bool active;
    byte pad3[0x9F8 - 0x9EA];
    int parentMode;
    byte pad4[0xA80 - 0x9FC];
    const char* name;
};
struct ParticleOwner
{
    struct Functions
    {
        void* pad[116];
        void (*start)(ParticleOwner*, float);
    } *vtable;
    int handle;
};
struct EntitySlot
{
    void* entity;
    unsigned serial;
    byte pad[20];
};
struct EffectTable
{
    struct Functions
    {
        void* pad[4];
        int (*count)(EffectTable*);
        void* pad1[5];
        const char* (*name)(EffectTable*, int);
    } *vtable;
};
struct ParticleSetting
{
    byte pad[0x6C];
    int enabled;
};

extern "C" EntitySlot g_Entities_141F33F58[];
extern "C" EffectTable* g_EffectTable_14D414768;
extern "C" bool g_DeferEffects_16432AAC4;
extern "C" ParticleSetting* g_DeferSetting_1422E44C8;
extern "C" int g_NumPending_141F20910;
extern "C" int g_Pending_141F20914[16];
extern "C" void StartEffect_140643460(ParticleOwner*);

FORCEINLINE bool IsValid(unsigned handle)
{
    auto& slot = g_Entities_141F33F58[(u16)handle];
    return slot.serial == (handle >> 16) && slot.entity;
}
}

// @decomp va=0x140643680 symbol=ParticleSystem_Start status=cleaned name=C_ParticleSystem::vfunc_2 subsys=client_entities
extern "C" void ParticleSystem_Start(ParticleState* state)
{
    if (!state->active)
        return;
    int handle = -1;
    if (state->parentMode && (state->parent == handle || !IsValid(state->parent)))
        return;

    if (state->restart)
    {
        auto owner = reinterpret_cast<ParticleOwner*>(reinterpret_cast<byte*>(state) - 0x20);
        owner->vtable->start(owner, -1.0f);
    }
    int index = state->index;
    const char* name = index < g_EffectTable_14D414768->vtable->count(g_EffectTable_14D414768)
        ? g_EffectTable_14D414768->vtable->name(g_EffectTable_14D414768, index) : "";
    state->name = !*name ? "error" : name;
    if (!state->name || !state->name[0])
        return;

    if (g_DeferEffects_16432AAC4 && g_DeferSetting_1422E44C8->enabled && g_NumPending_141F20910 < 16)
    {
        int& slot = g_Pending_141F20914[g_NumPending_141F20910++];
        auto owner = reinterpret_cast<ParticleOwner*>(reinterpret_cast<byte*>(state) - 0x20);
        if (owner)
            handle = owner->handle;
        slot = handle;
    }
    else
        StartEffect_140643460(reinterpret_cast<ParticleOwner*>(reinterpret_cast<byte*>(state) - 0x20));
}
} // namespace src_u9

// --- Merged from ce2_unload_large.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientPak_Unload.
// ---------------------------------------------------------------------------

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" int g_LoadedCount_14D41474C;
extern "C" int g_LoadedPaks_167F508E0[20];
extern "C" int g_PendingPak_14171FB24;
extern "C" const char* g_PakStatus_141319920[];
extern "C" int GetPakStatus_140441A50(int);
extern "C" void UnloadPak_140441ED0(int);

// @decomp va=0x1406407f0 symbol=ClientPak_Unload status=cleaned name=ClientPak_Unload subsys=client_entities
extern "C" int ClientPak_Unload(int handle)
{
    if (handle == -1)
    {
        ScriptError_1408DDB70("Unloading an invalid pak file.");
        return 13;
    }
    int status = GetPakStatus_140441A50(handle);
    if (status != 9)
    {
        ScriptError_1408DDB70("Tried to unload a pak file that isn't loaded. Pak status %s.\n", g_PakStatus_141319920[status]);
        return 13;
    }
    if (g_PendingPak_14171FB24 != -1)
    {
        ScriptError_1408DDB70("Tried to unload a pak while a ClientPakFile_RequestAsyncLoad is still pending.\n");
        return 13;
    }
    UnloadPak_140441ED0(handle);
    for (int i = 0; i < g_LoadedCount_14D41474C; ++i)
    {
        if (g_LoadedPaks_167F508E0[i] == handle)
        {
            g_LoadedPaks_167F508E0[i] = g_LoadedPaks_167F508E0[--g_LoadedCount_14D41474C];
            break;
        }
    }
    return 0;
}
} // namespace src_u10

// --- Merged from ce2_visibility_destroy_large.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyList.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Create_140462930();
struct Storage
{
    void* memory;
    s64 capacity, growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = Create_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct List
{
    Storage elements;
    Storage heads;
    byte reserved[0x18];
    u16* owners;
};
extern "C" void ClearSets_1406B38B0(List*);
extern "C" void ClearHeads_1406B7A60(Storage*);
}

// @decomp va=0x14069b460 symbol=DestroyList_14069B460 status=cleaned name=DestroyList subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyList_14069B460(List* self)
{
    ClearSets_1406B38B0(self);
    if (self->owners)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = Create_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self->owners);
    }
    ClearHeads_1406B7A60(&self->heads);
    self->heads.Purge();
    self->elements.Purge();
}
} // namespace src_u11

// --- Merged from ce2_vmchanged_large.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_BaseViewModel::vfunc_9 (ViewModelChanged).
// ---------------------------------------------------------------------------

namespace ViewChanges
{
struct Entry
{
    byte *entity;
    unsigned serial;
    byte pad[20];
};
struct List
{
    byte **entries;
    byte pad[16];
    int count;
    FORCEINLINE int Find(byte *model)
    {
        int index = 0;
        if (index >= count)
            return -1;
        byte **iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == model)
                return index;
        return -1;
    }
};

extern "C"
{
    extern List g_Models_16434DC40;
    extern Entry g_Entities_141F33F58[];
    extern bool g_InPrediction_1423312E8;
    extern bool g_FirstTime_1423312F8;
    extern float *g_Globals_14171F448;
    void BaseChange_1405F5FC0(byte*, int, float, float);
    void Reset_1409048D0(byte*, int);
    int GetActivity_1405FA690(byte*, int);
    void Update_140899250(byte*, float, int);
}

template<class T>
static FORCEINLINE T& Field(byte *self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE byte *Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_141F33F58[(u16)handle];
    return entry.serial == (handle >> 16) ? PointerOps::ThroughSimd(entry.entity) : nullptr;
}

// @decomp va=0x140628ca0 symbol=ViewModelChanged_140628CA0 status=cleaned name=C_BaseViewModel::vfunc_9 subsys=client_entities
extern "C" void ViewModelChanged_140628CA0(byte *self, int updateType, float oldTime, float newTime)
{
    BaseChange_1405F5FC0(self, updateType, oldTime, newTime);
    int model = Field<short>(self, 0x90);
    if (Field<int>(self, 0x1ae4) != model && model != Field<int>(self, 0x1ae8)
        && (!g_InPrediction_1423312E8 || g_FirstTime_1423312F8))
    {
        byte *owner = Resolve(Field<unsigned>(self, 0x1aac));
        if (owner && owner[0x26b2])
            Reset_1409048D0(self + 0x808, 0);
        Field<int>(self, 0x1ae8) = model;
    }

    if (!self[0x7e4])
        return;
    byte *viewModel = self - 0x18;
    if (g_Models_16434DC40.Find(viewModel) != -1 &&
        Field<int>(self, 0x1ae4) != Field<short>(self, 0x90) &&
        Field<int*>(self, 0xc0)[24] != Field<int*>(self, 0xc8)[24])
    {
        int activity = GetActivity_1405FA690(viewModel, Field<int>(self, 0xf14));
        if (activity == 451 || activity == 455)
            Update_140899250(self + 0xba8, g_Globals_14171F448[10], Field<int>(self, 0x1a38));
    }
}
}
} // namespace src_u12

// --- Merged from ce2_vmreset_large.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_BaseViewModel::vfunc_73 (ResetAppearance).
// ---------------------------------------------------------------------------

struct ViewModelAppearance
{
    byte pad[0x520];
    bool clientOnly;
    byte pad2[0x7fc - 0x521];
    bool predicted;
    byte pad3[0xe48 - 0x7fd];
    int skin;
    u16 body;
    byte pad4[6];
    int camo;
};

extern "C"
{
    void ResetBase_1405EC2D0(ViewModelAppearance*);
    void AppearanceChanged_14061A4D0(ViewModelAppearance*);
    void ScriptError_1408DDB70(const char*, ...);
    extern int *g_ClientState_14D4D9700;
    extern bool g_InPrediction_1423312E8;
    extern int *g_Camos_14D40B2C0;
}

// @decomp va=0x1406285a0 symbol=ResetAppearance_1406285A0 status=cleaned name=C_BaseViewModel::vfunc_73 subsys=client_entities
extern "C" void ResetAppearance_1406285A0(ViewModelAppearance *model)
{
    ResetBase_1405EC2D0(model);
    if (g_ClientState_14D4D9700[13] > 0)
    {
        if (model->predicted)
        {
            if (!g_InPrediction_1423312E8)
            {
                ScriptError_1408DDB70("This field may be set on the client only in prediction.");
                goto resetBody;
            }
        }
        else if (!model->clientOnly)
        {
            ScriptError_1408DDB70("This is a non-predicted server entity. This field may be set on the client only on predicted entities, in prediction.");
            goto resetBody;
        }
    }
    if (model->skin)
    {
        model->skin = 0;
        AppearanceChanged_14061A4D0(model);
    }
resetBody:
    if (model->body)
    {
        model->body = 0;
        AppearanceChanged_14061A4D0(model);
    }
    if (g_Camos_14D40B2C0[4] <= 0)
        ScriptError_1408DDB70("Tried to set camo out of valid range\n");
    else
        model->camo = 0;
}
} // namespace src_u13

// --- Merged from ce3_camera_view.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CInput::CAM_ToFirstPerson.
// ---------------------------------------------------------------------------

namespace
{
struct Angles
{
    float pitch, yaw, roll;
};

struct Engine
{
    struct Methods
    {
        void* reserved[58];
        void (*GetViewAngles)(Engine*, Angles*);
    }* methods;
};

struct CameraInput
{
    byte reserved0[0x8d];
    bool hasCameraOffset;
    byte reserved1[2];
    Angles cameraOffset;
    byte reserved2[0x190 - 0x9c];
    int cameraTransition;
};

struct Player
{
    byte reserved[0x31a8];
    bool separateCamera;
};

struct Entry
{
    Player* player;
    u32 serial;
    byte reserved[20];
};

union Handle
{
    u32 raw;
    struct { u16 index, serial; };
};

struct Camera
{
    struct Methods
    {
        void* reserved[15];
        void (*SetDistance)(Camera*, float);
    }* methods;
};

struct CameraSettings
{
    byte reserved[0x68];
    float distance;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" Entry g_entries_141F33F58[];
extern "C" volatile Handle g_CameraPlayer_14172E9CC;
extern "C" Camera* g_Camera_1422C5AB8;
extern "C" CameraSettings* g_CameraSettings_1422D5308;
extern "C" void UpdateCameraObjects_140617C30();

static DECOMP_FORCEINLINE Player* GetCameraPlayer()
{
    const u32 handle = g_CameraPlayer_14172E9CC.raw;
    if (handle != 0xffffffff)
    {
        auto* entry = &g_entries_141F33F58[static_cast<u16>(handle)];
        return entry->serial == g_CameraPlayer_14172E9CC.serial ? entry->player : nullptr;
    }
    return nullptr;
}
}

// @decomp va=0x1406fcbf0 symbol=SetClientCameraView status=cleaned name=CInput::CAM_ToFirstPerson subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientCameraView(CameraInput* input)
{
    Angles view;
    g_Engine_14D415040->methods->GetViewAngles(g_Engine_14D415040, &view);
    if (GetCameraPlayer()->separateCamera)
        g_Camera_1422C5AB8->methods->SetDistance(g_Camera_1422C5AB8, g_CameraSettings_1422D5308->distance);

    if (!input->hasCameraOffset)
    {
        const float yaw = view.yaw;
        const float pitch = view.pitch;
        input->hasCameraOffset = true;
        _ReadWriteBarrier();
        input->cameraOffset.yaw = yaw;
        input->cameraOffset.pitch = pitch;
        input->cameraOffset.roll = 30.0f;
        UpdateCameraObjects_140617C30();
    }
    input->cameraTransition = 0;
}
} // namespace src_u14

// --- Merged from ce3_caption_complete_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CompleteCaptionEmitCommand.
// ---------------------------------------------------------------------------

namespace
{
struct CaptionTable
{
    struct Methods
    {
        void* reserved[20];
        const char* (*GetName)(CaptionTable*, int index);
        void* reserved1;
        int (*First)(CaptionTable*);
        int (*Next)(CaptionTable*, int index);
    }* methods;
};

extern "C" CaptionTable* g_CaptionTable_14D40B388;
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

static DECOMP_FORCEINLINE int UpperAscii(int c)
{
    return static_cast<unsigned>(c - 'a') <= 'z' - 'a' ? c - ('a' - 'A') : c;
}

static DECOMP_FORCEINLINE bool CaptionPrefixMatches(const char* name, const char* prefix, size_t length)
{
    if (prefix && length)
    {
        do
        {
            int a = static_cast<signed char>(*name++);
            const int b = static_cast<signed char>(*prefix++);
            --length;
            if (a != b)
            {
                a = UpperAscii(a);
                if (a != UpperAscii(b))
                    return false;
            }
            if (!a)
                break;
        } while (length);
    }
    return true;
}
}

// @decomp va=0x1406f9d70 symbol=CompleteCaptionEmitCommand status=cleaned name=CompleteCaptionEmitCommand subsys=client_entities
extern "C" DECOMP_NOINLINE int CompleteCaptionEmitCommand(const char* query, char (*commands)[128])
{
    int count = 0;
    if (!g_CaptionTable_14D40B388)
        return 0;

    const char* prefix = nullptr;
    size_t prefixLength = 0;
    if (strstr(query, "cc_emit") && strlen(query) > 8)
    {
        prefix = query + 8;
        prefixLength = strlen(prefix);
    }

    int index = g_CaptionTable_14D40B388->methods->First(g_CaptionTable_14D40B388);
    while (index != -1)
    {
        if (count >= 128)
            break;
        const char* name = g_CaptionTable_14D40B388->methods->GetName(g_CaptionTable_14D40B388, index);
        if (name && (!prefix || CaptionPrefixMatches(name, prefix, prefixLength)))
        {
            Format_14047CBE0(commands[count], sizeof(commands[count]), "%s %s", "cc_emit", name);
            ++count;
        }
        index = g_CaptionTable_14D40B388->methods->Next(g_CaptionTable_14D40B388, index);
    }

    return count;
}
} // namespace src_u15

// --- Merged from ce3_caption_panel_dtor_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyCaptionPanel, DestroyHudElement.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct Storage
{
    void* pad00;
    void* memory;
    int64_t capacity;
    int64_t growSize;
};
struct Tree
{
    Storage storage;
    byte pad20[8];
    int root;
    int last;
};
struct CaptionPanel
{
    void* primary;
    byte pad08[0x48];
    void* panel;
    byte pad58[0x288];
    Tree firstTree;
    Storage entries;
    int entryCount;
    byte pad334[0xc4];
    Tree secondTree;
};

static_assert(offsetof(CaptionPanel, firstTree) == 0x2e0, "");
static_assert(offsetof(CaptionPanel, entries) == 0x310, "");
static_assert(offsetof(CaptionPanel, secondTree) == 0x3f8, "");

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" char g_CaptionPrimaryVTable_1413F6F38;
extern "C" char g_CaptionPanelVTable_1413FFF58;
extern "C" void ClearCaptionTree_14070AD40(Tree*);
extern "C" void FreeCaptionTreeValues_14070FDB0(Tree*);
extern "C" void ResetCaptionTree_14070FF50(Tree*);
extern "C" void DestroyVGuiPanel_1404C3050(void*);
extern "C" void DestroyHudElement_1406F0B70(CaptionPanel*);

FORCEINLINE void PurgeStorage(Storage* storage)
{
    if (storage->memory) {
        auto* allocator = g_Allocator_14D40B538;
        void* memory = storage->memory;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            memory = storage->memory;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
        storage->memory = nullptr;
    }
    storage->capacity = 0;
}
}

// @decomp va=0x1406f6410 symbol=DestroyCaptionPanel_1406F6410 status=cleaned name=DestroyCaptionPanel subsys=client_entities
extern "C" void DestroyCaptionPanel_1406F6410(CaptionPanel* panel)
{
    panel->primary = &g_CaptionPrimaryVTable_1413F6F38;
    panel->panel = &g_CaptionPanelVTable_1413FFF58;
    auto* firstTree = &panel->firstTree;
    ClearCaptionTree_14070AD40(firstTree);
    auto* secondTree = &panel->secondTree;
    FreeCaptionTreeValues_14070FDB0(secondTree);
    ResetCaptionTree_14070FF50(secondTree);
    ResetCaptionTree_14070FF50(secondTree);
    if (secondTree->storage.growSize >= 0)
        PurgeStorage(&secondTree->storage);
    panel->entryCount = 0;
    if (panel->entries.growSize >= 0) {
        PurgeStorage(&panel->entries);
        _ReadWriteBarrier();
        if (panel->entries.growSize >= 0)
            PurgeStorage(&panel->entries);
    }

    ClearCaptionTree_14070AD40(firstTree);
    firstTree->root = -1;
    if (firstTree->storage.growSize >= 0)
        PurgeStorage(&firstTree->storage);
    firstTree->last = -1;
    _ReadWriteBarrier();
    if (firstTree->storage.growSize >= 0)
        PurgeStorage(&firstTree->storage);
    DestroyVGuiPanel_1404C3050(&panel->panel);
    return DestroyHudElement_1406F0B70(panel);
}

namespace
{
struct HudElement
{
    void* methods;
    byte pad08[0x18];
    bool registered;
    byte pad21[7];
    void* items;
    int64_t capacity;
    int64_t growSize;
    int count;
};
struct Registrations
{
    void** entries;
    char pad08[0x10];
    int count;
};
extern "C" Registrations g_HudElements_1422CAE20;
extern "C" Registrations g_HudPanels_1422CAE40;
extern "C" char g_HudElementVTable_1413FEDD0;
extern "C" char g_HudElementType_14288AAF0;
extern "C" char g_PanelType_1428825B0;
extern "C" void* RuntimeCast_14119FA5C(HudElement*, int, const void*, const void*, int);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

template <bool FirstList>
FORCEINLINE void RemoveRegistration(Registrations& registrations, const void* target)
{
    int count = registrations.count;
    int index = 0;
    if (count > 0) {
        auto** entries = registrations.entries;
        size_t offset = FirstList ? static_cast<unsigned>(index) : 0;
        do {
            const uintptr_t address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + reinterpret_cast<uintptr_t>(entries);
            if (*reinterpret_cast<void**>(address) == target) {
                if (index != -1) {
                    const int64_t remaining = count - index - 1;
                    if (remaining > 0) {
                        MoveBytes_14119E100(entries + index, entries + (index + 1), remaining * sizeof(void*));
                        count = registrations.count;
                    }
                    registrations.count = count - 1;
                }
                break;
            }
            ++index;
            if (FirstList)
                offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + sizeof(void*);
            else
                offset += sizeof(void*);
        } while (index < count);
    }
}
}

// @decomp va=0x1406f0b70 symbol=DestroyHudElement_1406F0B70 status=cleaned name=DestroyHudElement subsys=client_entities
extern "C" void DestroyHudElement_1406F0B70(CaptionPanel* panel)
{
    auto* hud = reinterpret_cast<HudElement*>(panel);
    hud->methods = &g_HudElementVTable_1413FEDD0;
    if (hud->registered) {
        RemoveRegistration<true>(g_HudElements_1422CAE20, hud);
        auto* ownPanel = RuntimeCast_14119FA5C(hud, 0, &g_HudElementType_14288AAF0, &g_PanelType_1428825B0, 0);
        RemoveRegistration<false>(g_HudPanels_1422CAE40, ownPanel);
    }
    hud->count = 0;
    auto* storage = reinterpret_cast<Storage*>(reinterpret_cast<byte*>(hud) + 0x20);
    if (hud->growSize >= 0) {
        PurgeStorage(storage);
        _ReadWriteBarrier();
        if (hud->growSize >= 0)
            PurgeStorage(storage);
    }
}
} // namespace src_u16

// --- Merged from ce3_client_entity_reference.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: AssignClientEntityReference.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    byte reserved0[0x7a0];
    byte flagsLow, flagsHigh;
    byte reserved1[0x8e4 - 0x7a2];
    int references;
};

extern "C" bool CanRelease_140B18CA0(Entity*);
}

// @decomp va=0x140709540 symbol=AssignClientEntityReference status=cleaned name=AssignClientEntityReference subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* AssignClientEntityReference(Entity** slot, Entity* replacement)
{
    Entity* current = *slot;
    if (replacement != current)
    {
        if (replacement)
        {
            ++replacement->references;
            current = *slot;
        }

        if (current && --current->references == 0 && (current->flagsHigh & 1) && CanRelease_140B18CA0(current))
            current->flagsLow |= 0x20;
        *slot = replacement;
    }
    return replacement;
}
} // namespace src_u17

// --- Merged from ce3_compare_proxy_init.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CLessOrEqualProxy::vfunc_0 (InitLessOrEqualProxy).
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues;

struct Material
{
    struct Methods
    {
        void* reserved[100];
        short (*FindVar)(Material*, const char*, const int*, int, int, int*);
    }* methods;
};

struct LessOrEqualProxy
{
    byte base[0x22];
    short compareVar;
    byte padding[0xc];
    short lessEqualVar;
    short greaterVar;
    int lessEqualType;
    int greaterType;
};

extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" bool InitFunctionProxy_1406E7D10(void*, Material*, KeyValues*);
}

// @decomp va=0x140708df0 symbol=InitLessOrEqualProxy status=cleaned name=CLessOrEqualProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitLessOrEqualProxy(LessOrEqualProxy* proxy, Material* material, KeyValues* config)
{
    const char* name = GetString_140474AE0(config, "lessEqualVar", "");
    if (!name)
        return false;

    int types[] = {0, 1, 2, 3, 4};
    proxy->lessEqualVar = material->methods->FindVar(material, name, types, 5, 0, &proxy->lessEqualType);
    if (proxy->lessEqualVar == -1)
        return false;

    name = GetString_140474AE0(config, "greaterVar", "");
    if (!name)
        return false;

    proxy->greaterVar = material->methods->FindVar(material, name, types, 5, 0, &proxy->greaterType);
    if (proxy->greaterVar == -1)
        return false;

    return InitFunctionProxy_1406E7D10(proxy, material, config) && proxy->compareVar != -1;
}
} // namespace src_u18

// --- Merged from ce3_fill_channels_large.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FillChannels.
// ---------------------------------------------------------------------------

namespace
{
struct ChannelValue
{
    byte reserved[8];
    bool first;
    float value;
};
struct Channels
{
    float first[30];
    float second[30];
};
}

// @decomp va=0x1406c6290 symbol=FillChannels_1406C6290 status=cleaned name=FillChannels subsys=client_entities
extern "C" DECOMP_NOINLINE void FillChannels_1406C6290(Channels* channels, const ChannelValue* input)
{
    for (int i = 0; i < 30; ++i)
    {
        if (input->first)
            channels->first[i] = input->value;
        else
            channels->second[i] = input->value;
    }
}
} // namespace src_u19

// --- Merged from ce3_float_proxy_init.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CGaussianNoiseProxy::vfunc_0, CExponentialProxy::vfunc_0, and 3 more.
// ---------------------------------------------------------------------------

namespace
{
struct Material;
struct KeyValues;
struct MaterialParam
{
    byte data[0x18];
};

struct GaussianNoiseProxy
{
    byte base[0x20];
    MaterialParam mean;
    MaterialParam halfWidth;
    MaterialParam minimum;
    MaterialParam maximum;
};

struct ExponentialProxy
{
    byte base[0x30];
    MaterialParam scale;
    MaterialParam offset;
    MaterialParam minimum;
    MaterialParam maximum;
};

struct LinearRampProxy
{
    byte base[0x20];
    MaterialParam rate;
    MaterialParam initialValue;
};

struct UniformNoiseProxy
{
    byte base[0x20];
    MaterialParam minimum;
    MaterialParam maximum;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(RandomStream*, float, float);
    }* methods;
};

extern "C" RandomStream* g_RandomStream_14D415020;
extern "C" float ReadMaterialParam_1406E76A0(MaterialParam*);
extern "C" float __vectorcall RandomGaussian_1405A0240(float, float, float);
extern "C" void SetProxyValue_1406E7A50(void*, float);
extern "C" bool InitFunctionProxy_1406E7D10(void*, Material*, KeyValues*);
extern "C" bool InitResultVar_1406E7910(void*, Material*, KeyValues*);
extern "C" unsigned char InitMaterialParam_1406E74C0(MaterialParam*, Material*, KeyValues*, const char*, bool, float);
}

// @decomp va=0x140708720 symbol=InitGaussianNoiseProxy status=cleaned name=CGaussianNoiseProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitGaussianNoiseProxy(GaussianNoiseProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->mean, material, config, "mean", true, 0.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->halfWidth, material, config, "halfwidth", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->minimum, material, config, "minVal", true, -FLT_MAX))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->maximum, material, config, "maxVal", true, FLT_MAX) != 0;
}

// @decomp va=0x1407088f0 symbol=InitExponentialProxy status=cleaned name=CExponentialProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitExponentialProxy(ExponentialProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitFunctionProxy_1406E7D10(proxy, material, config))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->scale, material, config, "scale", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->offset, material, config, "offset", true, 0.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->minimum, material, config, "minVal", true, -FLT_MAX))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->maximum, material, config, "maxVal", true, FLT_MAX) != 0;
}


// @decomp va=0x140708820 symbol=BindGaussianNoiseProxy status=cleaned name=CGaussianNoiseProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindGaussianNoiseProxy(GaussianNoiseProxy* proxy)
{
    const float mean = ReadMaterialParam_1406E76A0(&proxy->mean);
    const float halfWidth = ReadMaterialParam_1406E76A0(&proxy->halfWidth);
    const float noise = RandomGaussian_1405A0240(halfWidth, mean, halfWidth);
    float maximum = ReadMaterialParam_1406E76A0(&proxy->maximum);
    float minimum = ReadMaterialParam_1406E76A0(&proxy->minimum);
    if (minimum > maximum)
    {
        const float oldMin = minimum;
        minimum = maximum;
        maximum = oldMin;
    }

    if (minimum <= noise)
        minimum = maximum < noise ? maximum : noise;
    SetProxyValue_1406E7A50(proxy, minimum);
}



// @decomp va=0x140708460 symbol=InitLinearRampProxy status=cleaned name=CLinearRampProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitLinearRampProxy(LinearRampProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->rate, material, config, "rate", true, 1.0f))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->initialValue, material, config, "initialValue", true, 0.0f) != 0;
}

// @decomp va=0x140708670 symbol=BindUniformNoiseProxy status=cleaned name=CUniformNoiseProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindUniformNoiseProxy(UniformNoiseProxy* proxy)
{
    auto* methods = g_RandomStream_14D415020->methods;
    const float maximum = ReadMaterialParam_1406E76A0(&proxy->maximum);
    SetProxyValue_1406E7A50(proxy, methods->RandomFloat(g_RandomStream_14D415020, ReadMaterialParam_1406E76A0(&proxy->minimum), maximum));
}
} // namespace src_u20

// --- Merged from ce3_function_proxy_init.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitFunctionProxy, InitBinaryFunctionProxy.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues;

struct Material
{
    struct Methods
    {
        void* reserved[100];
        short (*FindVar)(Material*, const char*, const int*, int, int, int*);
    }* methods;
};

struct FunctionProxy
{
    byte base[0x20];
    short source1;
    short source2;
    int source1Type;
    int source2Type;
};

extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" bool InitResultVar_1406E7910(void*, Material*, KeyValues*);
}

// @decomp va=0x1406e7d10 symbol=InitFunctionProxy_1406E7D10 status=cleaned name=InitFunctionProxy subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitFunctionProxy_1406E7D10(FunctionProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;

    const char* name = GetString_140474AE0(config, "srcVar1", "");
    if (!name)
        return false;

    int types[] = {0, 1, 2, 3, 4};
    proxy->source1 = material->methods->FindVar(material, name, types, 5, 0, &proxy->source1Type);
    if (proxy->source1 == -1)
        return false;

    name = GetString_140474AE0(config, "srcVar2", "");
    if (name && *name)
    {
        proxy->source2 = material->methods->FindVar(material, name, types, 5, 0, &proxy->source2Type);
        if (proxy->source2 == -1)
            return false;
    }
    else
    {
        proxy->source2 = -1;
    }

    return true;
}

// @decomp va=0x1407072d0 symbol=InitBinaryFunctionProxy status=cleaned name=InitBinaryFunctionProxy subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitBinaryFunctionProxy(FunctionProxy* proxy, Material* material, KeyValues* config)
{
    return InitFunctionProxy_1406E7D10(proxy, material, config) && proxy->source2 != -1;
}
} // namespace src_u21

// --- Merged from ce3_group_purge_large.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: PurgeGroupList.
// ---------------------------------------------------------------------------

namespace
{
struct Item
{
    byte pad00[0x18];
    void* memory;
    byte pad20[8];
};
template <typename T>
struct Storage
{
    T** memory;
    int64_t capacity;
    int64_t growSize;
    int count;
};
struct Group
{
    byte pad00[0x4fd8];
    Storage<Item> items;
};
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

template <typename T>
FORCEINLINE void PurgeStorage(Storage<T>& storage)
{
    if (storage.memory) {
        auto* allocator = g_Allocator_14D40B538;
        void* memory = storage.memory;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            memory = storage.memory;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
        storage.memory = nullptr;
    }
    storage.capacity = 0;
}
}

// @decomp va=0x14070add0 symbol=PurgeGroupList_14070ADD0 status=cleaned name=PurgeGroupList subsys=client_entities
extern "C" void PurgeGroupList_14070ADD0(Storage<Group>* groups)
{
    int index = 0;
    if (groups->count > 0) {
        size_t offset = 0;
        do {
            auto** list = groups->memory;
            auto* group = *reinterpret_cast<Group**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + reinterpret_cast<uintptr_t>(list));
            if (group) {
                auto& items = group->items;
                int count = items.count;
                if (count > 0) {
                    do {
                        auto** memory = items.memory;
                        const int64_t remaining = count - 1;
                        auto* item = *memory;
                        if (remaining > 0) {
                            MoveBytes_14119E100(memory, memory + 1, remaining * sizeof(Item*));
                            count = items.count;
                        }
                        items.count = count - 1;
                        if (item) {
                            auto* allocator = g_Allocator_14D40B538;
                            auto* buffer = item->memory;
                            if (!allocator)
                                g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
                            allocator->methods->Free(allocator, buffer);
                            item->memory = nullptr;
                            SizedDelete_14117FCF0(item, sizeof(Item));
                        }
                        count = items.count;
                    } while (count > 0);
                }
                items.count = 0;
                if (items.growSize >= 0) {
                    PurgeStorage(items);
                    _ReadWriteBarrier();
                    if (items.growSize >= 0)
                        PurgeStorage(items);
                }
                SizedDelete_14117FCF0(group, sizeof(Group));
            }
            ++index;
            offset += sizeof(Group*);
        } while (index < groups->count);
    }
    groups->count = 0;
    if (groups->growSize >= 0)
        PurgeStorage(*groups);
}
} // namespace src_u22

// --- Merged from ce3_hud_chat_delete.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CBaseHudChat::vfunc_37 (DeleteHudChat).
// ---------------------------------------------------------------------------

namespace
{
struct HudChat
{
    void* methods;
    byte reserved[0x330 - sizeof(void*)];
    HudChat* next;
    HudChat* previous;
};

extern "C" byte g_HudChatMethods_1413EED80;
extern "C" HudChat* g_HudChatList_14D415190;
extern "C" void DestroyEditablePanel_14049E930(HudChat*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x1406f31c0 symbol=DeleteHudChat status=cleaned name=CBaseHudChat::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE HudChat* DeleteHudChat(HudChat* chat, unsigned flags)
{
    chat->methods = &g_HudChatMethods_1413EED80;
    auto* next = chat->next;
    if (next || chat->previous != next || g_HudChatList_14D415190 == chat)
    {
        u64 linked;
        _addcarry_u64(0, reinterpret_cast<u64>(next), 0, &linked);
        next = reinterpret_cast<HudChat*>(linked);
        if (next)
            next->previous = chat->previous;
        if (chat->previous)
            chat->previous->next = chat->next;
        if (g_HudChatList_14D415190 == chat)
            g_HudChatList_14D415190 = chat->next;
        u64 zero;
        _addcarry_u64(0, 0, 0, &zero);
        chat->next = reinterpret_cast<HudChat*>(zero);
        chat->previous = reinterpret_cast<HudChat*>(zero);
    }
    DestroyEditablePanel_14049E930(chat);
    if (flags & 1)
        SizedDelete_14117FCF0(chat, sizeof(HudChat));
    return chat;
}
} // namespace src_u23
