#include "tier0/platform.h"

namespace
{
struct ParticleDictionary;
struct Definition;
struct IndexList
{
    int* entries;
    s64 capacity;
    s64 growSize;
    int count;
};
struct Manager
{
    byte pad[0x100];
    ParticleDictionary* definitions;
    byte pad108[0x150];
    IndexList lists[2];
};

extern "C"
{
    extern Manager* g_ParticleManager_14D4E6D68;
    extern bool g_ParticleListDirty_14D413924;
    u16 ParticleDict_Find_140b1c900(ParticleDictionary*, const char*);
    bool ParticleDict_IsValid_140b1c830(ParticleDictionary*, u16);
    Definition* ParticleDict_Get_140b1c8a0(ParticleDictionary*, u16);
    void UtlMem4_Grow(void*, s64);
    void PrecacheDefinition_140B10CB0(Definition*);
}
}

// @decomp va=0x1405bd560 symbol=RegisterParticleIndex_1405BD560 status=cleaned name=RegisterParticleIndex subsys=physics
extern "C" DECOMP_NOINLINE void RegisterParticleIndex_1405BD560(void*, void*, int index, const char* name)
{
    Manager* manager = g_ParticleManager_14D4E6D68;
    if (name && name[0])
    {
        int id = ParticleDict_Find_140b1c900(manager->definitions, name);
        if (id == 0xffff)
            id = ParticleDict_Find_140b1c900(manager->definitions, "error");

        ParticleDictionary* dict = manager->definitions;
        Definition* definition;
        if (!ParticleDict_IsValid_140b1c830(dict, id))
            definition = nullptr;
        else
            definition = ParticleDict_Get_140b1c8a0(dict, id);
        IndexList* list = index < 0 ? &manager->lists[1] : &manager->lists[0];
        int slot = index < 0 ? ~index : index;
        int needed = slot - list->count + 1;
        for (int i = 0; i < needed; ++i)
        {
            int old = list->count;
            s64 extra = s64(old + 1) - list->capacity;
            if (extra > 0)
                UtlMem4_Grow(list, extra);
            ++list->count;
            list->entries[old] = 0xffff;
        }
        list->entries[slot] = id;
        if (definition)
            PrecacheDefinition_140B10CB0(definition);
    }
    g_ParticleListDirty_14D413924 = true;
}
