#include "tier0/platform.h"

namespace SpawnHierarchy
{
struct Entity;
struct Animating
{
    struct Table
    {
        byte gap[0x1b0];
        int (*LookupAttachment)(Animating*, const char*);
    }* table;
};
struct Entity
{
    struct Table
    {
        byte gap[0xe8];
        void (*Activate)(Entity*);
        void* reserved;
        void (*SetParent)(Entity*, Entity*, int);
        byte gap2[0x188 - 0x100];
        Animating* (*GetAnimating)(Entity*);
    }* table;
    byte pad[0x230 - 8];
    byte flags;
};
struct Spawn
{
    Entity* entity;
    int depth;
    Entity* parent;
    const char* attachment;
};
static_assert(sizeof(Spawn) == 32, "spawn record");
struct Heap
{
    struct Table
    {
        void* reserved;
        void* (*Alloc)(Heap*, size_t);
    }* table;
};
struct Priorities { void* map; };
extern "C" Heap* heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" Priorities* priorities_14D4ECBC8;
extern "C" Priorities* Init_140C95FA0(void*);
extern "C" void Destroy_140C95F10(Priorities*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Insert_1401B4CB0(void*, const char*, const int&);
extern "C" void ComputeDepths_140D66F60(int, Spawn*);
extern "C" void ResolveParents_140D670C0(int, Spawn*);
extern "C" int Compare_140D66D50(const Spawn*, const Spawn*);
extern "C" void Sort_140907740(Spawn*, Spawn*, size_t, decltype(&Compare_140D66D50));
extern "C" int nesting_14D4ECC74;
extern "C" int DispatchSpawn_140E39180(Entity*);
extern "C" void Cleanup_140D36D50();

static FORCEINLINE void Add(Priorities* table, const char* name, int priority)
{
    int value = priority;
    Insert_1401B4CB0(table->map, name, value);
}

// @decomp va=0x140d680a0 symbol=SpawnHierarchicalList_140D680A0 status=cleaned name=SpawnHierarchicalList subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnHierarchicalList_140D680A0(int count, Spawn* list, bool activate)
{
    ComputeDepths_140D66F60(count, list);
    if (!heap_14D40B538)
        heap_14D40B538 = GetHeap_140462930();
    void* memory = heap_14D40B538->table->Alloc(heap_14D40B538, sizeof(Priorities));
    Priorities* created = memory ? Init_140C95FA0(memory) : nullptr;
    void* map = created->map;
    priorities_14D4ECBC8 = created;
    {
        int priority = 9;
        Insert_1401B4CB0(map, "scripted_sequence", priority);
    }
    Add(priorities_14D4ECBC8, "phys_hinge", 8);
    Add(priorities_14D4ECBC8, "phys_ballsocket", 8);
    Add(priorities_14D4ECBC8, "phys_slideconstraint", 8);
    Add(priorities_14D4ECBC8, "phys_constraint", 8);
    Add(priorities_14D4ECBC8, "phys_pulleyconstraint", 8);
    Add(priorities_14D4ECBC8, "phys_lengthconstraint", 8);
    Add(priorities_14D4ECBC8, "phys_ragdollconstraint", 8);
    Add(priorities_14D4ECBC8, "prop_physics", 7);
    size_t length = count;
    if (length >= 2)
        Sort_140907740(list, list + length, sizeof(Spawn), Compare_140D66D50);
    if (Priorities* table = priorities_14D4ECBC8)
    {
        Destroy_140C95F10(table);
        Delete_14117FCF0(table, sizeof(Priorities));
    }
    priorities_14D4ECBC8 = nullptr;
    ResolveParents_140D670C0(count, list);
    ++nesting_14D4ECC74;
    for (int i = 0; i < count; ++i)
    {
        Entity* parent = list[i].parent;
        Entity* entity = list[i].entity;
        if (parent)
        {
            int attachment = -1;
            if (Animating* anim = parent->table->GetAnimating(parent))
                attachment = anim->table->LookupAttachment(anim, list[i].attachment);
            entity->table->SetParent(entity, parent, attachment);
        }
        if (entity && DispatchSpawn_140E39180(entity) < 0)
        {
            for (int j = 0; j < count; ++j)
            {
                if (list[j].entity && (list[j].entity->flags & 1))
                    list[j].entity = nullptr;
            }
            Cleanup_140D36D50();
            list[i].entity = nullptr;
        }
    }
    --nesting_14D4ECC74;
    if (activate)
    {
        for (int i = 0; i < count; ++i)
        {
            Entity* entity = list[i].entity;
            if (entity)
                entity->table->Activate(entity);
        }
    }
}
}
