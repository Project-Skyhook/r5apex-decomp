// Source Engine particles: ResolveParticleParentDefinition implementation.
#include "tier0/platform.h"

namespace
{
struct DefinitionLink;
struct DefinitionList
{
    DefinitionLink* head;
};
struct DefinitionLink
{
    DefinitionLink* next;
    DefinitionLink* previous;
    DefinitionList* owner;
};
struct ParticleDefinition
{
    byte reserved[0xa0];
    DefinitionLink link;
    byte reservedB8[0x70];
    const char* parentName;
    byte reserved130[0x10];
    void* lookupState;
    int lookupCount;
};
struct ParticleDict;
struct ParticleManager
{
    byte reserved[0x100];
    ParticleDict* definitions;
};
extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" u16 ParticleDict_Find_140b1c900(ParticleDict*, const char*);
extern "C" void* ParticleDict_Get_140b1c8a0(ParticleDict*, u16);

FORCEINLINE void Relink(DefinitionLink* link, DefinitionList* list)
{
    DefinitionList* previous = link->owner;
    if (previous == list)
        return;

    if (previous)
    {
        if (link->previous)
        {
            link->previous->next = link->next;
            if (link->next)
                link->next->previous = link->previous;
        }
        else if (previous->head == link)
        {
            DefinitionLink* next = link->next;
            previous->head = next;
            if (next)
                next->previous = nullptr;
        }

        link->previous = nullptr;
        link->next = nullptr;
        link->owner = nullptr;
    }

    link->owner = list;
    if (list)
    {
        link->next = list->head;
        if (list->head)
            list->head->previous = link;
        link->previous = nullptr;
        list->head = link;
    }
}
}

// @decomp va=0x140b11f70 symbol=ResolveParticleParentDefinition_140B11F70 status=cleaned name=ResolveParticleParentDefinition subsys=particles
extern "C" DECOMP_NOINLINE DefinitionList* ResolveParticleParentDefinition_140B11F70(ParticleDefinition* definition)
{
    if (definition->lookupCount > 0)
    {
        if (!definition->link.owner)
        {
            if (!definition->lookupState)
                return nullptr;
            const char* parentName = definition->parentName;
            if (!*parentName)
                return nullptr;

            ParticleDict* definitions = g_ParticleManager_14D4E6D68->definitions;
            u16 index = ParticleDict_Find_140b1c900(definitions, parentName);
            auto* list = index == 0xffff ? nullptr : static_cast<DefinitionList*>(ParticleDict_Get_140b1c8a0(definitions, index));
            Relink(&definition->link, list);
        }
        return definition->link.owner;
    }
    return nullptr;
}
