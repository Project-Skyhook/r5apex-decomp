// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// --- Merged from ce2_brushdestroy_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyBrush.
// ---------------------------------------------------------------------------

namespace BrushCleanup
{
struct Allocator
{
    struct Functions
    {
        void *pad[5];
        void (*Free)(Allocator*, void*);
    } *vt;
};
static Allocator *g_Allocator_14D40B538;
extern "C" Allocator *Create_140462930();

struct Storage
{
    void *data;
    s64 capacity, growth;
    FORCEINLINE void Purge()
    {
        if (growth < 0)
            return;
        if (data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = Create_140462930();
            g_Allocator_14D40B538->vt->Free(g_Allocator_14D40B538, data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct List
{
    Storage memory;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        memory.Purge();
        memory.Purge();
    }
};

struct Entity
{
    void *slots[6];
    byte pad[0xa00 - 48];
    int index;
    List lists[3];
};
struct Dependent
{
    byte pad[0xac0];
    int first, second;
    Entity *brush;
};
struct Registry
{
    Dependent **items;
    byte pad[16];
    int count;
};

struct Manager
{
    struct Functions
    {
        void *pad;
        void (*Register)(Manager*, int, Entity*);
        void *pad2[46];
        void (*SetHandle)(Manager*, int, Entity*);
    } *vt;
};

extern "C"
{
    extern Manager *g_BrushManager_14D412788;
    extern Manager *g_ModelManager_14D415040;
    extern Registry g_First_16447CA40, g_Second_16447CA10;
    extern byte g_Base_1413D0650[], g_Render_1413DBD80[], g_Network_1413EA1D0[];
    extern byte g_Think_1413EA2B0[], g_Interface_1413DD5A0[];
    void Unregister_1405E2870(int, Entity*);
    void Unregister_1406CA360(int, Entity*);
    void Unregister_1406441A0(int, Entity*);
    void DestroyBase_140616890(Entity*);
}

// @decomp va=0x14063b880 symbol=DestroyBrush_14063B880 status=cleaned name=DestroyBrush subsys=client_entities
extern "C" void DestroyBrush_14063B880(Entity *self)
{
    self->slots[0] = g_Base_1413D0650;
    self->slots[2] = g_Render_1413DBD80;
    self->slots[3] = g_Network_1413EA1D0;
    self->slots[4] = g_Think_1413EA2B0;
    self->slots[5] = g_Interface_1413DD5A0;
    if (self->index != -1)
    {
        g_BrushManager_14D412788->vt->Register(g_BrushManager_14D412788, self->index, nullptr);
        g_ModelManager_14D415040->vt->SetHandle(g_ModelManager_14D415040, self->index, nullptr);
        int index = self->index;
        s64 count = g_First_16447CA40.count;
        if (count > 0)
        {
            s64 i = 0;
            do
            {
                Dependent *item = g_First_16447CA40.items[i];
                if (item->first == index)
                    item->brush = nullptr;
            } while (++i < count);
        }
        index = self->index;
        count = g_Second_16447CA10.count;
        if (count > 0)
        {
            s64 i = 0;
            do
            {
                Dependent *item = g_Second_16447CA10.items[i];
                if (item->second && item->second == index)
                    item->brush = nullptr;
            } while (++i < count);
        }
        Unregister_1405E2870(self->index, self);
        Unregister_1406CA360(self->index, self);
        Unregister_1406441A0(self->index, self);
    }
    self->lists[2].Destroy();
    self->lists[1].Destroy();
    self->lists[0].Destroy();
    DestroyBase_140616890(self);
}
}
} // namespace src_u0

// --- Merged from ce2_brushspawn2_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SpawnClientBrush.
// ---------------------------------------------------------------------------

namespace ClientBrush
{
struct Data { const char *text,*current,*next; };
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Brush
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(Brush*,const char*,int);
    } *vt;
    void *handle;
    Renderable render;
    byte pad[0xa00-24];
    void *collision;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void *Alloc(u64) = 0;
};
struct Models
{
    struct Table
    {
        void *pad[2];
        int (*Find)(Models*,const char*);
        void *pad2[26];
        void *(*GetCollision)(Models*,void*);
    } *vt;
};
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Allocator *g_Allocator_14D40B538;
    extern Models *g_Models_14D413E20;
    extern s64 g_Count_16434DB80;
    extern Brush *g_Brushes_16434D9F0[];
    Allocator *GetAllocator_140462930();
    Brush *Construct_1406381B0(void*);
    void Parse_1407D57A0(Brush*,Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SetModel_1407DBE00(Brush*,int);
    void *GetSolid_1402EC0C0(void*,int);
}

static FORCEINLINE void ParseModel(Brush *self, const char *text)
{
    char token[2048], model[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,"model"))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(model,token,2048);
            model[2047] = 0;
            int index = 0;
            if (*model)
            {
                int found = g_Models_14D413E20->vt->Find(g_Models_14D413E20,model);
                index = found < 0 ? 0 : found;
            }
            SetModel_1407DBE00(self,index);
            break;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
}

// @decomp va=0x140637f00 symbol=SpawnClientBrush_140637F00 status=cleaned name=SpawnClientBrush subsys=client_entities
extern "C" const char *SpawnClientBrush_140637F00(Data *data)
{
    ++g_Creating_14D4138EC;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    void *memory = g_Allocator_14D40B538->Alloc(0xa40);
    memset(memory,0,0xa40);
    Brush *self = memory ? Construct_1406381B0(memory) : nullptr;
    --g_Creating_14D4138EC;
    if (self)
    {
        self->vt->Init(self,nullptr,0);
        Parse_1407D57A0(self,data);
        ParseModel(self,data->text);
        if (auto model = self->render.vt->GetModel(&self->render))
        {
            auto collision = g_Models_14D413E20->vt->GetCollision(g_Models_14D413E20,model);
            self->collision = GetSolid_1402EC0C0(collision,0);
            s64 index = g_Count_16434DB80++;
            g_Brushes_16434D9F0[index] = self;
        }
    }
    return data->next;
}
}
} // namespace src_u1

// --- Merged from ce2_cascade_light_init_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitLight.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    void* table;
    void* reserved;
    void* interfaces[4];
    byte pad[0x742 - 0x30];
    u16 symbol;
    byte extra[0xa00 - 0x744];
};
extern "C" void InitBase_1406161B0(Entity*);
extern "C" void* g_Table_1413CD498[];
extern "C" void* g_Table_1413DB5A0[];
extern "C" void* g_Table_1413DB010[];
extern "C" void* g_Table_1413CA780[];
extern "C" void* g_Table_1413EA460[];
struct Light : Entity
{
    float direction[3];
    byte pad[12];
    float shadowDirection[3];
    float sunScale, skyScale;
    unsigned flags, color;
    byte gap[0xb38 - 0xa34];
    void *sun, *sky;
};
}

// @decomp va=0x1406333f0 symbol=InitLight_1406333F0 status=cleaned name=InitLight subsys=client_entities
extern "C" DECOMP_NOINLINE Light* InitLight_1406333F0(Light* self)
{
    InitBase_1406161B0(self);
    self->table = g_Table_1413CD498;
    self->interfaces[0] = g_Table_1413DB5A0;
    self->interfaces[1] = g_Table_1413DB010;
    self->interfaces[2] = g_Table_1413CA780;
    self->interfaces[3] = g_Table_1413EA460;
    self->direction[0] = self->direction[1] = 0;
    self->direction[2] = -1;
    _ReadWriteBarrier();
    self->shadowDirection[0] = self->shadowDirection[1] = 0;
    self->shadowDirection[2] = -1;
    self->skyScale = self->sunScale = 1;
    self->flags = 0xff000100;
    _ReadWriteBarrier();
    self->sun = nullptr;
    self->sky = nullptr;
    self->color = 0xffffff;
    return self;
}
} // namespace src_u2

// --- Merged from ce2_destruct_large.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_ColorCorrection::vfunc_1, C_CombatWeaponClone::vfunc_1, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    void* vtable[6];
};

struct EntityList
{
    Entity** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(Entity* item)
    {
        int index = 0;
        if (index >= count)
            return -1;
        Entity** iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == item)
                return index;
        return -1;
    }

    FORCEINLINE void Remove(Entity* item, bool fromEnd = false)
    {
        int index = Find(item);
        if (index != -1 && count > 0)
        {
            if (index != count - 1)
                memcpy(&entries[index], fromEnd ? entries + count - 1 : &entries[count - 1], sizeof(Entity*));
            --count;
        }
    }
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void DeleteSized_1401B3280(void*, size_t);
extern "C" void DestroyBase_140616890(Entity*);
extern "C" void DestroyAnimating_1405EB920(Entity*);
extern "C" void RemoveGib_1407D76A0(Entity*);
extern "C" void RemoveCorrection_1405AB110(void*, void*);
extern "C" byte g_Manager_141F11FD0[];
extern "C" EntityList g_Corrections_141F12200;
extern "C" EntityList g_Clones_16434DB88;
struct GibList
{
    int count;
    Entity* entries[1];
};
extern "C" GibList g_Gibs_16434DCE0;

FORCEINLINE void FreeEntity(Entity* entity, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->Free(entity);
        }
        else
            DeleteSized_1401B3280(entity, size);
    }
}

extern "C" byte VTable_1413D4FE8[];
extern "C" byte VTable_1413DB410[];
extern "C" byte VTable_1413D6C68[];
extern "C" byte VTable_1413DB1B8[];
extern "C" byte VTable_1413DC738[];
extern "C" byte VTable_1413DFB70[];
extern "C" byte VTable_1413CB608[];
extern "C" byte VTable_1413CBFF0[];
extern "C" byte VTable_1413CB798[];
extern "C" byte VTable_1413D84C8[];
extern "C" byte VTable_1413CF218[];
extern "C" byte VTable_1413CDBE8[];
extern "C" byte VTable_1413E4A68[];
extern "C" byte VTable_1413D5FC0[];
extern "C" byte VTable_1413D7128[];
}

// @decomp va=0x14062c0b0 symbol=C_ColorCorrection_Destroy status=cleaned name=C_ColorCorrection::vfunc_1 subsys=client_entities
extern "C" Entity* C_ColorCorrection_Destroy(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1413D4FE8;
    self->vtable[2] = VTable_1413DB410;
    self->vtable[3] = VTable_1413D6C68;
    self->vtable[4] = VTable_1413DB1B8;
    self->vtable[5] = VTable_1413DC738;
    void* handle = *reinterpret_cast<void**>(reinterpret_cast<byte*>(self) + 0xB48);
    RemoveCorrection_1405AB110(g_Manager_141F11FD0, handle);
    g_Corrections_141F12200.Remove(self, true);
    DestroyBase_140616890(self);
    FreeEntity(self, flags, 0xB80);
    return self;
}

// @decomp va=0x14062cb10 symbol=C_CombatWeaponClone_Destroy status=cleaned name=C_CombatWeaponClone::vfunc_1 subsys=client_entities
extern "C" Entity* C_CombatWeaponClone_Destroy(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1413DFB70;
    self->vtable[2] = VTable_1413CB608;
    self->vtable[3] = VTable_1413CBFF0;
    self->vtable[4] = VTable_1413CB798;
    self->vtable[5] = VTable_1413D84C8;
    byte* owner = *reinterpret_cast<byte**>(reinterpret_cast<byte*>(self) + 0x1338);
    *reinterpret_cast<Entity**>(owner + 0x2A80) = nullptr;
    g_Clones_16434DB88.Remove(self);
    DestroyAnimating_1405EB920(self);
    FreeEntity(self, flags, 0x13C0);
    return self;
}

// @decomp va=0x14063bfe0 symbol=C_Gib_Destroy status=cleaned name=C_Gib::vfunc_1 subsys=client_entities
extern "C" Entity* C_Gib_Destroy(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1413CF218;
    self->vtable[2] = VTable_1413CDBE8;
    self->vtable[3] = VTable_1413E4A68;
    self->vtable[4] = VTable_1413D5FC0;
    self->vtable[5] = VTable_1413D7128;
    RemoveGib_1407D76A0(self);
    if (reinterpret_cast<byte*>(self)[0x184])
    {
        for (int i = 0; i < g_Gibs_16434DCE0.count; ++i)
        {
            if (g_Gibs_16434DCE0.entries[i] == self)
            {
                g_Gibs_16434DCE0.entries[i] = nullptr;
                if (i == g_Gibs_16434DCE0.count - 1)
                    --g_Gibs_16434DCE0.count;
                break;
            }
        }
    }
    DestroyAnimating_1405EB920(self);
    FreeEntity(self, flags, 0x1300);
    return self;
}
} // namespace src_u3

// --- Merged from ce2_dissolve_large.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: EntityDissolve_Init.
// ---------------------------------------------------------------------------

namespace
{
template<typename T>
FORCEINLINE T& Field(byte* object, size_t offset)
{
    return *reinterpret_cast<T*>(object + offset);
}

extern "C" void InitBaseEntity_1406161B0(byte*);
extern "C" byte VTable_1413CDFF0[];
extern "C" byte VTable_1413DBA08[];
extern "C" byte VTable_1413DB940[];
extern "C" byte VTable_1413D3F80[];
extern "C" byte VTable_1413DF3B0[];
extern "C" byte VTable_1413CB280[];
}

// @decomp va=0x140631ae0 symbol=EntityDissolve_Init status=cleaned name=EntityDissolve_Init subsys=client_entities
extern "C" byte* EntityDissolve_Init(byte* self)
{
    InitBaseEntity_1406161B0(self);
    Field<void*>(self, 0x0) = VTable_1413CDFF0;
    Field<void*>(self, 0x10) = VTable_1413DBA08;
    Field<void*>(self, 0x18) = VTable_1413DB940;
    Field<void*>(self, 0x20) = VTable_1413D3F80;
    Field<void*>(self, 0x28) = VTable_1413DF3B0;
    Field<void*>(self, 0xA00) = VTable_1413CB280;
    _ReadWriteBarrier();
    Field<int>(self, 0xA50) = -1;
    Field<void*>(self, 0xA58) = nullptr;
    Field<void*>(self, 0xA68) = nullptr;
    Field<bool>(self, 0xA4C) = false;
    Field<bool>(self, 0xA60) = true;
    Field<bool>(self, 0xA38) = true;
    return self;
}
} // namespace src_u4

// --- Merged from ce2_entity_sort_large.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FindEntity, InsertEntity.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    byte pad[0x38];
    int index;
    byte base[0x764 - 0x3c];
    int order;
};
struct List
{
    Entity** data;
    s64 capacity, growth;
    int count;
};

static FORCEINLINE bool Less(const Entity* a, const Entity* b)
{
    int first = a->index;
    int second = b->index;
    if (first < 0)
    {
        if (second < 0)
            return a->order < b->order;
        first = 0x4000;
    }
    if (second < 0)
        second = 0x4000;
    return first < second;
}

template<bool Insert>
static FORCEINLINE int Search(const List* list, Entity* const& entity)
{
    int first = 0, last = list->count - 1;
    while (first <= last)
    {
        int mid = (first + last) >> 1;
        if (Less(list->data[mid], entity))
            first = mid + 1;
        else if (Less(entity, list->data[mid]))
            last = mid - 1;
        else
            return mid;
    }
    return Insert ? last : -1;
}
extern "C" void Grow_1406B65D0(List*, s64);
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140698620 symbol=FindEntity_140698620 status=cleaned name=FindEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int FindEntity_140698620(const List* list, Entity* const& entity)
{
    return Search<false>(list, entity);
}

// @decomp va=0x1406984d0 symbol=InsertEntity_1406984D0 status=cleaned name=InsertEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int InsertEntity_1406984D0(List* list, Entity* const& entity)
{
    int index = Search<true>(list, entity) + 1;
    s64 grow = s64(list->count + 1) - list->capacity;
    if (grow > 0)
        Grow_1406B65D0(list, grow);
    ++list->count;
    s64 move = list->count - index - 1;
    if (move > 0)
        Move_14119E100(&list->data[index + 1], &list->data[index], move * sizeof(Entity*));
    list->data[index] = entity;
    return index;
}
} // namespace src_u5

// --- Merged from ce2_fast_remove_large.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FastRemove.
// ---------------------------------------------------------------------------

namespace
{
struct Record
{
    byte data[0x98];
};
struct List
{
    Record* entries;
    s64 capacity, growSize;
    int count;
};
}

// @decomp va=0x140697f90 symbol=FastRemove_140697F90 status=cleaned name=FastRemove subsys=client_entities
extern "C" DECOMP_NOINLINE void FastRemove_140697F90(List* list, int index)
{
    if (list->count > 0)
    {
        if (index != list->count - 1)
            memcpy(&list->entries[index], &list->entries[list->count - 1], sizeof(Record));
        --list->count;
    }
}
} // namespace src_u6

// --- Merged from ce2_findquery_large.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Visibility_FindQuery.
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

};

struct alignas(16) Visibility
{
    List<20> sets;
    List<24> queries;
    u16 unused;
    u16 active;
    u16 free;
    byte pad[10];
    __m128i counts;
};

extern "C" Visibility g_Visibility_1422B7DC0;

struct Query
{
    byte pad[12];
    int start, end;
    u16 flags, view;
};

FORCEINLINE Query& GetQuery(u16 i)
{
    return *reinterpret_cast<Query*>(&g_Visibility_1422B7DC0.queries.nodes[i]);
}

}

// @decomp va=0x140649b00 symbol=Visibility_FindQuery status=cleaned name=Visibility_FindQuery subsys=client_entities
extern "C" DECOMP_NOINLINE u16 Visibility_FindQuery(List<20>::Node* set, void*, int view)
{
    auto& queries = g_Visibility_1422B7DC0.queries;
    for (u16 index = queries.heads[set->group].first; index != 0xFFFF; index = queries.nodes[index].next)
    {
        Query& query = GetQuery(index);
        if ((query.view & 0xFEFF) == (view & ~0x100) && query.flags < 0x1000)
            return index;
    }
    return 0xFFFF;
}
} // namespace src_u7

// --- Merged from ce2_flushfx_large.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FlushPendingEffects.
// ---------------------------------------------------------------------------

namespace PendingEffects
{
struct Entry
{
    void *entity;
    unsigned serial;
    byte pad[20];
};
struct Request
{
    byte data[0xa8];
};
struct Vector
{
    float x, y, z;
};
struct Event
{
    unsigned handle;
    Vector start, end, normal;
    int type, flags;
    float scale;
    bool local, predicted;
};

extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern int g_RequestCount_16432AAC0;
    extern Request g_Requests_16432AAC8[];
    extern int g_UpdateCount_141F20910;
    extern unsigned g_Updates_141F20914[];
    extern int g_EventCount_1422CC570;
    extern Event g_Events_1422CC574[];
    extern int g_RefreshCount_14233FE70;
    extern unsigned g_Refresh_14233FE74[];
    void *Create_140646800(Request*, int);
    void Update_140643460(void*);
    void Flush_1407FB960();
    void Flush_1405F3700();
    void Flush_1409FFE80();
    void Dispatch_1406E8840(void*, Vector&, Vector&, Vector&, int, int, float, bool, bool);
    void Refresh_1409E66E0(void*, bool);
}

static FORCEINLINE void *Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    int index = handle == ~0u ? 0xffff : (u16)handle;
    Entry& slot = g_Entities_141F33F58[index];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

// @decomp va=0x140644f10 symbol=FlushPendingEffects_140644F10 status=cleaned name=FlushPendingEffects subsys=client_entities
extern "C" void FlushPendingEffects_140644F10()
{
    for (int i = 0; i < g_RequestCount_16432AAC0; ++i)
        Create_140646800(&g_Requests_16432AAC8[i], 0);

    for (int i = 0; i < g_UpdateCount_141F20910; ++i)
        if (auto entity = Resolve(g_Updates_141F20914[i]))
            Update_140643460(entity);
    g_UpdateCount_141F20910 = 0;
    Flush_1407FB960();
    Flush_1405F3700();
    Flush_1409FFE80();

    for (int i = 0; i < g_EventCount_1422CC570; ++i)
    {
        Event& event = g_Events_1422CC574[i];
        Dispatch_1406E8840(Resolve(event.handle), event.start, event.end, event.normal,
                           event.type, event.flags, event.scale, event.local, event.predicted);
    }
    g_EventCount_1422CC570 = 0;
    for (int i = 0; i < g_RefreshCount_14233FE70; ++i)
        if (auto entity = Resolve(g_Refresh_14233FE74[i]))
            Refresh_1409E66E0(entity, true);
    g_RefreshCount_14233FE70 = 0;
    g_RequestCount_16432AAC0 = 0;
}
}
} // namespace src_u8

// --- Merged from ce2_gibburst2_large.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SpawnGibs.
// ---------------------------------------------------------------------------

namespace GibBurst
{
struct Vector
{
    float x,y,z;
    Vector(float x,float y,float z) : x(x),y(y),z(z) {}
    FORCEINLINE Vector operator+(const Vector& b) const { return Vector(x+b.x,y+b.y,z+b.z); }
    FORCEINLINE Vector operator*(float f) const { return Vector(x*f,y*f,z*f); }
};
struct Random
{
    struct Table
    {
        void *pad[3];
        int (*Int)(Random*,int,int);
    } *vt;
};
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct BodyPart { int name,count; };
struct Header { byte pad[0xf0]; int offset; };
struct Studio { void *vt; Header *header; };
struct Gib
{
    byte pad[0x10];
    Renderable render;
    byte pad2[0x10e0-0x18];
    Studio *studio;
};
struct ConVar { byte pad[0x6c]; int enabled; };
extern "C"
{
    extern Random g_Random_141739BF8;
    extern ConVar *g_Gibs_141F2E498;
    Gib *Create_14063C0F0(const char*,const Vector&,const Vector&,const Vector&,const Vector&,float);
    void Update_1407CA870(Gib*);
    void SetBodygroup_1407CAC60(Gib*,int,int);
}
static FORCEINLINE int RandomInt(int low,int high)
{
    return g_Random_141739BF8.vt->Int(&g_Random_141739BF8,low,high);
}

// @decomp va=0x14063c2e0 symbol=SpawnGibs_14063C2E0 status=cleaned name=SpawnGibs subsys=client_entities
extern "C" void SpawnGibs_14063C2E0(const char *model,const Vector& origin,const Vector& angles,
                                    const Vector& direction,const Vector& rotation,float lifetime)
{
    Gib *first;
    {
        Vector position = origin + Vector(RandomInt(10,20),RandomInt(10,20),RandomInt(32,64));
        first = Create_14063C0F0(model,position,angles,direction * RandomInt(80,200),rotation,lifetime);
    }
    if (!first)
        return;
    if (!first->studio && first->render.vt->GetModel(&first->render))
        Update_1407CA870(first);
    auto header = first->studio->header;
    auto part = reinterpret_cast<BodyPart*>(reinterpret_cast<byte*>(header) + header->offset);
    int count = part->count;
    if (g_Gibs_141F2E498->enabled <= 0)
        count = count < 1 ? count : 1;
    for (int i = 0; i < count; ++i)
    {
        Vector next = origin + Vector(RandomInt(10,20),RandomInt(10,20),RandomInt(32,64));
        Vector velocity = direction * RandomInt(200,800);
        auto gib = Create_14063C0F0(model,next,angles,velocity,rotation,lifetime);
        if (gib)
            SetBodygroup_1407CAC60(gib,0,i);
    }
}
}
} // namespace src_u9

// --- Merged from ce2_glowtrace_large.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CTraceFilterGlow::vfunc_1 (ShouldHitGlow).
// ---------------------------------------------------------------------------

namespace GlowTrace
{
struct Collideable
{
    struct VTable
    {
        void *pad[18];
        int (*GetSolid)(Collideable*);
    } *vt;
};

struct Entity
{
    struct VTable
    {
        void *pad[2];
        Collideable *(*GetCollideable)(Entity*);
    } *vt;
};

struct Filter
{
    byte pad[16];
    Entity *skip[2];
    int group;
};

extern "C" bool TraceFilter_1408ADFF0(Entity*, Entity*, Entity*, int, int);

// @decomp va=0x140649d80 symbol=ShouldHitGlow_140649D80 status=cleaned name=CTraceFilterGlow::vfunc_1 subsys=client_entities
extern "C" bool ShouldHitGlow_140649D80(Filter *filter, Entity *entity, int contents)
{
    Collideable *collision = entity->vt->GetCollideable(entity);
    if (collision->vt->GetSolid(collision) != 6 && collision->vt->GetSolid(collision) != 1)
        return false;
    return TraceFilter_1408ADFF0(entity, filter->skip[0], filter->skip[1], contents, filter->group);
}
}
} // namespace src_u10

// --- Merged from ce2_insertlist_large.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: QueryList_InsertAfter.
// ---------------------------------------------------------------------------

namespace
{
constexpr u16 Invalid = 0xFFFF;

struct QueryHead
{
    u16 first, last, count;
    u16 prev, next;
};

template<class Node>
struct CompactList
{
    Node* data;
    int capacity;
    byte pad[12];
    u16 first, last, free, count;
    u16 allocated, lastIndex;

    FORCEINLINE bool IsValid(u16 index)
    {
        if (index >= (u16)capacity || index > lastIndex)
            return false;
        return data[index].prev != index;
    }

    FORCEINLINE void Unlink(u16 index)
    {
        if (!IsValid(index))
            return;
        auto& node = data[index];
        if (node.prev != Invalid)
            data[node.prev].next = node.next;
        else
            first = node.next;
        if (node.next != Invalid)
            data[node.next].prev = node.prev;
        else
            last = node.prev;
        node.prev = node.next = index;
        --count;
    }

    FORCEINLINE void LinkAfter(u16 previous, u16 index)
    {
        if (IsValid(index))
            Unlink(index);
        auto& node = data[index];
        node.prev = previous;
        if (previous == Invalid)
        {
            node.next = first;
            first = index;
        }
        else
        {
            auto& before = data[previous];
            node.next = before.next;
            before.next = index;
        }
        if (node.next == Invalid)
            last = index;
        else
            data[node.next].prev = index;
        ++count;
    }
};
using QueryList = CompactList<QueryHead>;
struct Record { byte data[96]; };
struct RecordNode
{
    Record record;
    u16 prev, next;
};
using RecordList = CompactList<RecordNode>;
extern "C" u16 Allocate_140910150(RecordList*);
extern "C" u16 Allocate_1406B3510(QueryList*);
}

// @decomp va=0x14090ffb0 symbol=RecordList_InsertAfter_14090FFB0 status=cleaned name=RecordList_InsertAfter subsys=client_entities
extern "C" DECOMP_NOINLINE u16 RecordList_InsertAfter_14090FFB0(RecordList* list, u16 previous, const Record& value)
{
    u16 index = Allocate_140910150(list);
    if (index == Invalid)
        return Invalid;
    list->LinkAfter(previous, index);
    list->data[index].record = value;
    return index;
}

// @decomp va=0x14069ad70 symbol=QueryList_InsertAfter status=cleaned name=QueryList_InsertAfter subsys=client_entities
extern "C" u16 QueryList_InsertAfter(QueryList* list, u16 previous)
{
    u16 index = Allocate_1406B3510(list);
    if (index == Invalid)
        return Invalid;
    list->LinkAfter(previous, index);
    return index;
}
} // namespace src_u11

// --- Merged from ce2_life_large.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities (3 functions): C_BaseEntity::SetAlive, and 2 more.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity;
struct EntityFunctions
{
    void* pad[34];
    ClientEntity* (*asModel)(ClientEntity*);
    void* pad1[103];
    const char* (*getClassName)(ClientEntity*);
    void* pad2[31];
    void (*updateRender)(ClientEntity*);
    void* pad3[77];
    bool (*isSafeForUI)(ClientEntity*);
};

struct ClientEntity
{
    EntityFunctions* vtable;
    byte pad[16];
    struct Networkable
    {
        struct Functions
        {
            void* pad[2];
            void (*release)(Networkable*);
        } *vtable;
    } networkable;
    byte pad1[0x38 - 0x20];
    int index;
    byte pad2[0x185 - 0x3C];
    bool removing;
    byte pad3[0x3E0 - 0x186];
    int health;
    byte pad4[8];
    unsigned flags;
    byte pad5[0x510 - 0x3F0];
    int maxHealth;
    byte pad6[12];
    bool clientOnly;
    byte pad7[0x741 - 0x521];
    bool hasRenderIndex;
    u16 renderIndex;
};
struct RenderSettings
{
    byte pad[0x6c];
    int enabled;
};
extern "C" RenderSettings* g_Settings_142302C88;
extern "C" u64 g_RenderAlways_164350358[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char* GetModelName_1407DBD40(ClientEntity*);

FORCEINLINE bool IsClientOnly(ClientEntity* entity)
{
    if (!entity)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return entity->clientOnly;
}
}

// @decomp va=0x1406253d0 symbol=ClientEntity_SetAlive status=cleaned name=C_BaseEntity::SetAlive subsys=client_entities
extern "C" void ClientEntity_SetAlive(ClientEntity* entity, bool alive)
{
    if (!IsClientOnly(entity))
        return ScriptError_1408DDB70("You can only call SetAlive() on client-side entities");
    if (alive)
    {
        if (entity->maxHealth < 1)
            entity->maxHealth = 1;
        entity->health = 1;
    }
    else
    {
        if (entity->maxHealth < 1)
            entity->maxHealth = 1;
        entity->health = 0;
    }
}

// @decomp va=0x140625460 symbol=ClientEntity_ScriptEnableRenderAlways status=cleaned name=ClientEntity_ScriptEnableRenderAlways subsys=client_entities
extern "C" void ClientEntity_ScriptEnableRenderAlways(ClientEntity* entity)
{
    if (!IsClientOnly(entity))
    {
        int index = entity->index;
        const char* model = GetModelName_1407DBD40(entity);
        return ScriptError_1408DDB70("Client trying to change server entity - C_BaseEntity::ScriptEnableRenderAlways() - %s (%d) model '%s'.\n",
                                  entity->vtable->getClassName(entity), index, model);
    }
    if (!(entity->flags & 0x4000) || !g_Settings_142302C88->enabled)
    {
        entity->flags |= 0x4000;
        entity->vtable->updateRender(entity);
    }
    if (entity->hasRenderIndex)
    {
        unsigned index = entity->renderIndex;
        unsigned shift = (unsigned)index & 63;
        u64 mask = 1ull << shift;
        u64& bits = g_RenderAlways_164350358[(size_t)index >> 6];
        bits = (bits & ~mask) | mask;
    }
}

// @decomp va=0x140625540 symbol=ClientEntity_ScriptDisableRenderAlways status=cleaned name=ClientEntity_ScriptDisableRenderAlways subsys=client_entities
extern "C" void ClientEntity_ScriptDisableRenderAlways(ClientEntity* entity)
{
    if (!IsClientOnly(entity))
    {
        int index = entity->index;
        const char* model = GetModelName_1407DBD40(entity);
        return ScriptError_1408DDB70("Client trying to change server entity - C_BaseEntity::ScriptDisableRenderAlways() - %s (%d) model '%s'.\n",
                                  entity->vtable->getClassName(entity), index, model);
    }
    entity->flags &= ~0x4000u;
    if (entity->hasRenderIndex)
    {
        unsigned index = entity->renderIndex;
        unsigned shift = (unsigned)index & 63;
        u64 mask = 1ull << shift;
        u64& bits = g_RenderAlways_164350358[(size_t)index >> 6];
        bits = (bits & ~mask);
    }
}
} // namespace src_u12

// --- Merged from ce2_lightbrush_large.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_FuncBrushLightweight::vfunc_7 (BrushChanged).
// ---------------------------------------------------------------------------

namespace LightweightBrush
{
struct Entity
{
    struct Functions
    {
        void *pad[4];
        void *(*GetHandle)(Entity*);
        void *pad2[111];
        void (*SetNextThink)(Entity*, float);
        void *pad3[106];
        void (*Refresh)(Entity*);
    } *vt;
    byte pad[0x750 - 8];
    int flags;
    byte pad2[0xa00 - 0x754];
    volatile int brushIndex;
};

struct BrushManager
{
    struct Functions
    {
        void *pad;
        void (*Register)(BrushManager*, int, void*);
        void *pad2[46];
        void (*SetHandle)(BrushManager*, int, void*);
    } *vt;
};

static FORCEINLINE Entity *Owner(byte *networkable)
{
    return reinterpret_cast<Entity*>(networkable - 0x18);
}

extern "C"
{
    void BaseChanged_14061DF10(byte*, int);
    const char *GetModelName_1407DBD40(Entity*);
    int Scan_1401DBD60(const char*, const char*, ...);
    extern BrushManager *g_Registry_14D412788;
    extern BrushManager *g_Models_14D415040;
    void Register_1406DABE0(int, void*);
    void Register_1406DB200(int, void*);
    void Register_1405E2510(int, Entity*);
    void Register_1406CA000(int, Entity*);
    void Register_140643E10(int, Entity*);
    void Invalidate_1407D7A20(Entity*);
    extern float *g_Globals_14171F448;
}

// @decomp va=0x14063bba0 symbol=BrushChanged_14063BBA0 status=cleaned name=C_FuncBrushLightweight::vfunc_7 subsys=client_entities
extern "C" void BrushChanged_14063BBA0(byte *networkable, int type)
{
    BaseChanged_14061DF10(networkable, type);
    if (type == 1)
    {

        int index = 0;
        const char *name = GetModelName_1407DBD40(Owner(networkable));
        Scan_1401DBD60(name, "*%d", &index);
        void *handle = Owner(networkable)->vt->GetHandle(Owner(networkable));
        g_Registry_14D412788->vt->Register(g_Registry_14D412788, index, handle);
        g_Models_14D415040->vt->SetHandle(g_Models_14D415040, index, handle);
        Register_1406DABE0(index, handle);
        Register_1406DB200(index, handle);
        Register_1405E2510(index, Owner(networkable));
        Register_1406CA000(index, Owner(networkable));
        Register_140643E10(index, Owner(networkable));
        Owner(networkable)->brushIndex = index;
        Owner(networkable)->flags |= 1;
        Invalidate_1407D7A20(Owner(networkable));
        Owner(networkable)->vt->SetNextThink(Owner(networkable), g_Globals_14171F448[4]);
        Owner(networkable)->vt->Refresh(Owner(networkable));
    }
}
}
} // namespace src_u13

// --- Merged from ce2_lights_large.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DynamicLight_SetColor, DynamicLight_SetExponent, DynamicLight_SetCockpitLight.
// ---------------------------------------------------------------------------

namespace
{
struct DynamicLight
{
    byte pad[0x50];
    byte color[3];
    byte pad1[0x520 - 0x53];
    bool clientOnly;
    byte pad2[0xA00 - 0x521];
    byte flags;
    byte pad3[7];
    int exponent;
};

extern "C" void ScriptError_1408DDB70(const char*, ...);

FORCEINLINE bool IsClientOnly(DynamicLight* light)
{
    if (!light)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return light->clientOnly;
}
}

// @decomp va=0x140630880 symbol=DynamicLight_SetColor status=cleaned name=DynamicLight_SetColor subsys=client_entities
extern "C" void DynamicLight_SetColor(DynamicLight* light, const float* color)
{
    if (!IsClientOnly(light))
        return ScriptError_1408DDB70("Tried to modify a server DynamicLight");
    byte red = (byte)(int)(color[0] * 255.0f);
    byte blue = (byte)(int)(color[2] * 255.0f);
    byte green = (byte)(int)(color[1] * 255.0f);
    light->color[0] = red;
    light->color[2] = blue;
    light->color[1] = green;

}

// @decomp va=0x140630960 symbol=DynamicLight_SetExponent status=cleaned name=DynamicLight_SetExponent subsys=client_entities
extern "C" void DynamicLight_SetExponent(DynamicLight* light, int exponent)
{
    if (!IsClientOnly(light))
        return ScriptError_1408DDB70("Tried to modify a server DynamicLight");
    light->exponent = exponent;
}

// @decomp va=0x1406309b0 symbol=DynamicLight_SetCockpitLight status=cleaned name=DynamicLight_SetCockpitLight subsys=client_entities
extern "C" void DynamicLight_SetCockpitLight(DynamicLight* light, bool enabled)
{
    if (!IsClientOnly(light))
        return ScriptError_1408DDB70("Tried to modify a server DynamicLight");
    if (enabled)
        light->flags |= 0x10;
    else
        light->flags &= ~0x10;
}
} // namespace src_u14

// --- Merged from ce2_lightspawn_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptCreateClientSideDynamicLight.
// ---------------------------------------------------------------------------

namespace DynamicLight
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual byte *Alloc(size_t) = 0;
};

extern "C"
{
    extern Allocator *g_Allocator_14D40B538;
    Allocator *CreateAllocator_140462930();
    void *Clear_14119FFD0(void*, int, size_t);
    void InitBase_1406161B0(byte*);
    bool InitLight_140630710(byte*, const float*, const float*, const float*, float);
    extern int g_CreationDepth_14D4138EC;
    void ScriptError_1408DDB70(const char*, ...);
    extern void *g_Light_1413E5A70[], *g_Renderable_1413EA2E8[], *g_Networkable_1413CC198[];
    extern void *g_Thinkable_1413C9F60[], *g_Other_1413D8D68[];
}

// @decomp va=0x140630a20 symbol=ScriptCreateClientSideDynamicLight status=cleaned name=ScriptCreateClientSideDynamicLight subsys=client_entities
extern "C" byte *ScriptCreateClientSideDynamicLight(const float *origin, const float *angles,
                                                  const float *color, float radius)
{
    ++g_CreationDepth_14D4138EC;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    byte *light = g_Allocator_14D40B538->Alloc(0xA40);
    Clear_14119FFD0(light, 0, 0xA40);
    if (light)
    {
        InitBase_1406161B0(light);
        auto slots = reinterpret_cast<void***>(light);
        slots[0] = g_Light_1413E5A70;
        slots[2] = g_Renderable_1413EA2E8;
        slots[3] = g_Networkable_1413CC198;
        slots[4] = g_Thinkable_1413C9F60;
        slots[5] = g_Other_1413D8D68;
    }
    --g_CreationDepth_14D4138EC;
    if (light && InitLight_140630710(light, origin, angles, color, radius))
        return light;
    ScriptError_1408DDB70("Failed to create DynamicLight");
    return nullptr;
}
}
} // namespace src_u15

// --- Merged from ce2_monitor_cancel_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_PointCamera::ScriptDequeueMonitorSnapshot.
// ---------------------------------------------------------------------------

namespace
{
struct PointCamera
{
    byte pad[0x520];
    bool clientOnly;
    byte pad1[0xA8C - 0x521];
    int monitorId;
    int snapshotId;
    int pad2;
    int snapshotFrame;
};

struct FrameInfo
{
    byte pad[0x6C];
    int frame;
};

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" byte g_Monitors_14D40B2A4[];
extern "C" byte g_Snapshots_14D413E58[];
extern "C" FrameInfo* g_Frame_141F119B8;

FORCEINLINE bool IsClientOnly(PointCamera* camera)
{
    if (!camera)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return camera->clientOnly;
}
}

// @decomp va=0x14068fa00 symbol=ScriptDequeueMonitorSnapshot status=cleaned name=C_PointCamera::ScriptDequeueMonitorSnapshot subsys=client_entities
extern "C" void ScriptDequeueMonitorSnapshot(PointCamera* camera)
{
    if (!IsClientOnly(camera))
        return ScriptError_1408DDB70("You cannot call DequeueMonitorSnapshot() on a server entity");
    if (camera->snapshotId != -1)
        g_Snapshots_14D413E58[camera->snapshotId] = false;
    camera->snapshotId = -1;
    camera->snapshotFrame = 0;
}
} // namespace src_u16

// --- Merged from ce2_monitor_large.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_PointCamera::ScriptSetMonitorId, C_PointCamera::ScriptQueueMonitorSnapshot.
// ---------------------------------------------------------------------------

namespace
{
struct PointCamera
{
    byte pad[0x520];
    bool clientOnly;
    byte pad1[0xA8C - 0x521];
    int monitorId;
    int snapshotId;
    int pad2;
    int snapshotFrame;
};

struct FrameInfo
{
    byte pad[0x6C];
    int frame;
};

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" byte g_Monitors_14D40B2A4[];
extern "C" byte g_Snapshots_14D413E58[];
extern "C" FrameInfo* g_Frame_141F119B8;

FORCEINLINE bool IsClientOnly(PointCamera* camera)
{
    if (!camera)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return camera->clientOnly;
}
}

// @decomp va=0x14068f7d0 symbol=ScriptSetMonitorId status=cleaned name=C_PointCamera::ScriptSetMonitorId subsys=client_entities
extern "C" void ScriptSetMonitorId(PointCamera* camera, int id)
{
    if (!IsClientOnly(camera))
        return ScriptError_1408DDB70("You cannot call SetMonitorId() on a server entity");
    if (id < -1 || id > 2)
        return ScriptError_1408DDB70("SetMonitorId: Invalid render texture id %d for point camera. Valid ids are %d through %d.", id, -1, 2);
    if (id > -1 && camera->monitorId != id && g_Monitors_14D40B2A4[id] == 1)
        return ScriptError_1408DDB70("SetMonitorId: Invalid render texture id %d for point camera. This id is already in use.", id);
    if (id == -1 && camera->snapshotId != -1)
        return ScriptError_1408DDB70("SetMonitorId: Cannot disable monitor while a snapshot is queued.");
    if (camera->monitorId == id)
        return;
    if (id == -1)
    {
        g_Monitors_14D40B2A4[camera->monitorId] = false;
        camera->monitorId = id;
    }
    else
    {
        camera->monitorId = id;
        g_Monitors_14D40B2A4[id] = true;
    }
}

// @decomp va=0x14068f8e0 symbol=ScriptQueueMonitorSnapshot status=cleaned name=C_PointCamera::ScriptQueueMonitorSnapshot subsys=client_entities
extern "C" void ScriptQueueMonitorSnapshot(PointCamera* camera, int id)
{
    if (!IsClientOnly(camera))
        return ScriptError_1408DDB70("You cannot call QueueMonitorSnapshot() on a server entity");
    if (camera->monitorId == -1)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot take snapshot of a camera without setting it's monitor ID first.");
    if (camera->snapshotId != -1)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot queue snapshot for monitor %i. Monitor already has snapshot queued.", camera->monitorId);
    if (id == camera->monitorId)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Snapshot target ID (%i) cannot be the same as the monitor ID.", id);
    if (id < 0 || id > 9)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Snapshot target ID (%i) must be in range 0 - %i.", id, 9);
    if (id < 3 && g_Monitors_14D40B2A4[id])
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot queue snapshot to target %i. Target is in use as a monitor.", id);
    if (g_Snapshots_14D413E58[id] == 1)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot queue to snapshot target ID (%i). Target already has a snapshot queued.", id);

    g_Snapshots_14D413E58[id] = true;
    camera->snapshotFrame = g_Frame_141F119B8->frame;
    camera->snapshotId = id;
}
} // namespace src_u17

// --- Merged from ce2_names2_large.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: UpdatePlayerName.
// ---------------------------------------------------------------------------

namespace PlayerNames
{
struct PlayerInfo
{
    char name[256], clan[16];
    byte pad[0x50];
};
struct Resource
{
    byte pad[0xa00];
    const char *names[129], *displayNames[129];
    byte pad2[0x2e44-0x1210];
    int connected[129];
};
struct Player
{
    byte pad[0x3bf8];
    const char *display;
};
struct Engine
{
    struct Table
    {
        void *pad[24];
        bool (*GetPlayerInfo)(Engine*,int,PlayerInfo*);
    } *vt;
};
struct ConVar { byte pad[0x6c]; int value; };

extern "C"
{
    extern Engine *g_Engine_14D415040;
    extern bool g_UseOverrides_167F507EC;
    extern int g_Connected_164201224[];
    extern ConVar *g_ShowClan_141F2EB38;
    extern byte g_Pool_1647CCF48[];
    const char *DefaultName_14068C2A0();
    const char *Intern_14047BDA0(void*,const char*);
    void Format_14047CBE0(char*,size_t,const char*,...);
    void Copy_1411BD6D0(char*,const char*,size_t);
    Player *GetPlayer_1408AF320(int);
}

static FORCEINLINE const char *Pool(const char *text)
{
    return *text ? Intern_14047BDA0(g_Pool_1647CCF48,text) : nullptr;
}

// @decomp va=0x14068d690 symbol=UpdatePlayerName_14068D690 status=cleaned name=UpdatePlayerName subsys=client_entities
extern "C" void UpdatePlayerName_14068D690(Resource *self,int index)
{
    bool update = false;
    char display[274];
    const char *defaultName = DefaultName_14068C2A0();
    Copy_1411BD6D0(display,defaultName,sizeof(display));
    display[sizeof(display)-1] = 0;
    PlayerInfo info;
    bool valid = g_Engine_14D415040->vt->GetPlayerInfo(g_Engine_14D415040,index,&info);
    bool connected = g_UseOverrides_167F507EC ? g_Connected_164201224[index] != 0 : self->connected[index] != 0;
    if (connected && valid)
    {
        if (g_ShowClan_141F2EB38->value && info.clan[0])
            Format_14047CBE0(display,sizeof(display),"[%s] %s",info.clan,info.name);
        else
        {
            Copy_1411BD6D0(display,info.name,sizeof(display));
            display[sizeof(display)-1] = 0;
        }
        update = true;
    }
    if (!self->names[index] || (valid && strcmp(self->names[index],info.name)))
        self->names[index] = Pool(info.name);
    if (!self->displayNames[index] || strcmp(self->displayNames[index],display))
        self->displayNames[index] = Pool(display);
    if (update)
        if (Player *player = GetPlayer_1408AF320(index))
            player->display = self->displayNames[index];
}
}
} // namespace src_u18

// --- Merged from ce2_offsets_large.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Player_AddOffsets.
// ---------------------------------------------------------------------------

struct PlayerOffsetVector
{
    float x, y, z;
    void operator+=(const PlayerOffsetVector& value)
    {
        x += value.x;
        y += value.y;
        z += value.z;
    }
};

struct PlayerOffsets
{
    char pad[0x2F7C];
    PlayerOffsetVector translation;
    PlayerOffsetVector rotation;
};

// @decomp va=0x14067c150 symbol=Player_AddOffsets status=cleaned name=Player_AddOffsets subsys=client_entities
extern "C" void Player_AddOffsets(PlayerOffsets* self, const PlayerOffsetVector& translation, const PlayerOffsetVector& rotation)
{
    self->translation += translation;
    self->rotation += rotation;
}
} // namespace src_u19

// --- Merged from ce2_paneledge_large.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateEdgeType.
// ---------------------------------------------------------------------------

namespace BreakablePanel
{
enum Side { Bottom, Right, Top, Left };
enum Edge { Missing = -1, Plain, Full, LeftEdge, RightEdge };

struct Surface
{
    byte pad[0xa08];
    int width, height;
    byte pad2[0xc88 - 0xa10];
    byte bits[16][16];

    FORCEINLINE bool Contains(int x, int y) const
    {
        return x < width && y < height && x >= 0 && y >= 0;
    }

    FORCEINLINE bool IsSolid(int x, int y) const
    {
        return (1 & bits[x][y]) != 0;
    }

    FORCEINLINE bool Solid(int x, int y) const
    {
        if (!Contains(x, y))
            return true;
        return IsSolid(x, y);
    }
};

extern "C" void AddToRenderList_14063A220(Surface*, int, int, Side, Edge, int);

// @decomp va=0x140639cc0 symbol=UpdateEdgeType_140639CC0 status=cleaned name=UpdateEdgeType subsys=client_entities
extern "C" void UpdateEdgeType_140639CC0(Surface *surface, int x, int y, int style)
{
    if (!surface->Contains(x, y))
        return;
    if (surface->IsSolid(x, y))
        return;
    surface->bits[x][y] &= ~2;

    bool up = surface->Solid(x, y + 1);
    bool down = surface->Solid(x, y - 1);
    bool left = surface->Solid(x - 1, y);
    bool right = surface->Solid(x + 1, y);
    bool ul = surface->Solid(x - 1, y + 1);
    bool ur = surface->Solid(x + 1, y + 1);
    bool dl = surface->Solid(x - 1, y - 1);
    bool dr = surface->Solid(x + 1, y - 1);

    if (up)
    {
        bool a = !left && ul;
        bool b = !right && ur;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Top, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Top, LeftEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Top, RightEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Top, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Top, Missing, style);
    if (down)
    {
        bool a = !left && dl;
        bool b = !right && dr;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Bottom, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Bottom, RightEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Bottom, LeftEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Bottom, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Bottom, Missing, style);
    if (left)
    {
        bool a = !up && ul;
        bool b = !down && dl;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Left, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Left, RightEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Left, LeftEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Left, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Left, Missing, style);
    if (right)
    {
        bool a = !up && ur;
        bool b = !down && dr;
        if (a && b)
            AddToRenderList_14063A220(surface, x, y, Right, Full, style);
        else if (a)
            AddToRenderList_14063A220(surface, x, y, Right, LeftEdge, style);
        else if (b)
            AddToRenderList_14063A220(surface, x, y, Right, RightEdge, style);
        else
            AddToRenderList_14063A220(surface, x, y, Right, Plain, style);
    }
    else
        AddToRenderList_14063A220(surface, x, y, Right, Missing, style);
}
}
} // namespace src_u20

// --- Merged from ce2_panelsync_large.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_BreakableSurface::vfunc_61 (BreakableSurface_Refresh).
// ---------------------------------------------------------------------------

namespace
{
struct Surface
{
    byte pad[0xA08];
    int width, height;
    byte pad1[0xC88 - 0xA10];
    byte panels[16][16];

    FORCEINLINE bool Valid(int x, int y) const
    {
        return x < width && y < height && x >= 0 && y >= 0;
    }

    FORCEINLINE void SetSolid(int x, int y, bool solid)
    {
        if (Valid(x, y))
        {
            if (solid)
                panels[x][y] |= 1;
            else
                panels[x][y] &= ~1;
        }
    }
};
extern "C" void BaseUpdate_140623780(Surface*);
extern "C" void UpdatePanel_140639CC0(Surface*, int, int, int);
}

// @decomp va=0x140638310 symbol=BreakableSurface_Refresh status=cleaned name=C_BreakableSurface::vfunc_61 subsys=client_entities
extern "C" void BreakableSurface_Refresh(Surface* self)
{
    BaseUpdate_140623780(self);
    for (int x = 0; x < self->width; ++x)
    {
        for (int y = 0; y < self->height; ++y)
        {
            self->SetSolid(x, y, (self->panels[x][y] & 1) != 0);
            if (self->Valid(x, y))
                self->panels[x][y] |= 2;
            UpdatePanel_140639CC0(self, x, y, (self->panels[x][y] >> 2) & 3);
        }
    }
}
} // namespace src_u21

// --- Merged from ce2_particle_large.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystem::vfunc_2, C_ParticleSystem::vfunc_9.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleEntry
{
    byte pad[32];
    void* effect;
};
struct ParticleSystem
{
    struct Functions
    {
        void* pad[116];
        void (*start)(ParticleSystem*, float);
    } *vtable;
    byte pad0[0x10];
    struct NetworkData
    {
        byte pad[0x830 - 0x18];
        ParticleEntry* entries;
        byte pad1[16];
        int count;
        byte pad2[0xA09 - 0x84C];
        bool active;
        bool wasActive;
        byte pad3[0xAB8 - 0xA0B];
        void* effect;
    } network;
};
struct ParticleSystems
{
    ParticleSystem** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(ParticleSystem* system)
    {
        int i = 0;
        if (i >= count)
            return -1;
        ParticleSystem** current = entries;
        for (; i < count; ++i, ++current)
            if (*current == system)
                return i;
        return -1;
    }
};
extern "C" ParticleSystems g_Systems_16434DC08;
extern "C" void ReleaseBase_1406179B0(byte*);
extern "C" void* Move_14119E100(void*, const void*, size_t);
extern "C" void BaseChanged_14061B960(byte*, int, float);
extern "C" void Stop_1406437E0(ParticleSystem*);
extern "C" void Update_140642CD0(ParticleSystem*);
}

// @decomp va=0x140642c10 symbol=ParticleSystem_Release status=cleaned name=C_ParticleSystem::vfunc_2 subsys=client_entities
extern "C" void ParticleSystem_Release(byte* networkable)
{
    auto self = reinterpret_cast<ParticleSystem*>(networkable - 0x18);
    auto& systems = g_Systems_16434DC08;
    int index = systems.Find(self);
    if (index != -1)
    {
        s64 remaining = systems.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&systems.entries[index], &systems.entries[index + 1], remaining * sizeof(ParticleSystem*));
        --systems.count;
    }
    ReleaseBase_1406179B0(networkable);
}

// @decomp va=0x140643290 symbol=ParticleSystem_OnDataChanged status=cleaned name=C_ParticleSystem::vfunc_9 subsys=client_entities
extern "C" void ParticleSystem_OnDataChanged(byte* networkable, int type, float time)
{
    BaseChanged_14061B960(networkable, type, time);
    auto& state = *reinterpret_cast<ParticleSystem::NetworkData*>(networkable);
    if (type == 1)
    {
        if (state.active)
        {
            auto entity = reinterpret_cast<ParticleSystem*>(networkable - 0x18);
            entity->vtable->start(entity, time);
        }
        return;
    }
    if (state.wasActive != state.active)
    {
        if (state.active)
        {
            auto entity = reinterpret_cast<ParticleSystem*>(networkable - 0x18);
            entity->vtable->start(entity, time);
        }
        else
            Stop_1406437E0(reinterpret_cast<ParticleSystem*>(networkable - 0x18));
    }
    if (state.active && state.effect)
    {
        for (int i = 0; i < state.count; ++i)
        {
            if (state.effect == state.entries[i].effect)
            {
                Update_140642CD0(reinterpret_cast<ParticleSystem*>(networkable - 0x18));
                break;
            }
        }
    }
}
} // namespace src_u22

// --- Merged from ce2_pixel_visibility_large.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CPixelVisibilitySystem::LevelShutdownPostEntity.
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
struct List
{
    void* data;
    s64 capacity, growSize;
    byte nodes[0x38];
    u64 head;
    void* elements;
};
struct VisibilitySystem
{
    List queries;
    List sets;
    int frame;
    u16 current;
    bool reserved[2];
    bool shuttingDown;
};

extern "C" VisibilitySystem g_Visibility_1422B7DC0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Create_140462930();
extern "C" void Finish_1406498C0(bool);
extern "C" void ClearQueries_1406B3790(List*);
extern "C" void ClearSets_1406B38B0(List*);
extern "C" void Reset_1406B3840(void*);

static FORCEINLINE void Purge(List& list)
{
    Reset_1406B3840(list.nodes);
    if (list.growSize >= 0)
    {
        if (list.data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = Create_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, list.data);
            list.data = nullptr;
        }
        list.capacity = 0;
    }
    Reset_1406B3840(list.nodes);
    list.elements = list.data;
    list.head = 0xffff;
}
}

// @decomp va=0x14064a550 symbol=LevelShutdownPostEntity_14064A550 status=cleaned name=CPixelVisibilitySystem::LevelShutdownPostEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void LevelShutdownPostEntity_14064A550()
{
    VisibilitySystem& system = g_Visibility_1422B7DC0;
    system.shuttingDown = true;
    Finish_1406498C0(true);
    ClearQueries_1406B3790(&system.queries);
    Purge(system.queries);
    ClearSets_1406B38B0(&system.sets);
    Purge(system.sets);
    system.frame = -1;
    system.current = 0xffff;
}
} // namespace src_u23
