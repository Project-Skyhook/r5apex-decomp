// Weapons and combat: trace filter callback that rejects entities by team affiliation.
#include "tier0/platform.h"

namespace
{
struct Filter
{
    byte reserved[0x10];
    void* context;
    byte* owner;
    int group;
    byte gap[4];
    byte* skip1;
    byte* skip2;
};
struct TeamList
{
    byte** teams;
    byte gap[16];
    int count;
};
struct EntityList
{
    struct Methods { void* pad[5]; byte* (*Get)(EntityList*, const u32&); }* methods;
};
struct Definition { byte pad[0xf90]; int type; byte tail[0x1ac8 - 0xf94]; };
using Test = bool(*)(byte*);
using ToEntity = byte*(*)(byte*);
}
extern "C" TeamList g_Teams_16447CB18;
extern "C" EntityList g_Entities_1421B3FA8;
extern "C" Definition* g_Definitions_16570C5C0;
extern "C" bool StandardFilter_1408ADFF0(byte*, void*, byte*, int, int);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE byte* Team(byte* entity)
{
    for (int i = 0; i < g_Teams_16447CB18.count; ++i)
        if (Field<int>(g_Teams_16447CB18.teams[i], 0xa14) == Field<int>(entity, 0x3f0))
            return g_Teams_16447CB18.teams[i];
    return nullptr;
}

static FORCEINLINE bool Check(byte* entity, int offset)
{
    return Field<Test*>(entity, 0)[offset / 8](entity);
}

// @decomp va=0x1409d0f40 symbol=TeamTraceFilter_1409D0F40 status=cleaned name=TeamTraceFilter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TeamTraceFilter_1409D0F40(Filter* self, byte* handle, int mask)
{
    if (!StandardFilter_1408ADFF0(handle, self->context, self->owner, mask, self->group))
        return false;
    if (handle == self->skip1 || handle == self->skip2)
        return false;
    u32 id = Field<u32>(handle, 8);
    byte* instance = g_Entities_1421B3FA8.methods->Get(&g_Entities_1421B3FA8, id);
    byte* entity = instance ? Field<ToEntity*>(instance, 0)[0x30 / 8](instance) : nullptr;
    byte* targetTeam = Team(entity);
    byte* ownerTeam = Team(self->owner);
    if (targetTeam != ownerTeam)
        return true;
    if (Field<int>(entity, 0x4dc) & 0x800)
        return false;
    if (Check(entity, 0x598))
    {
        int type = g_Definitions_16570C5C0[Field<int>(entity, 0x1a34)].type;
        if (type == 11 || type == 19)
            return true;
    }
    else if (!Check(entity, 0x4b8))
        return true;
    return Check(entity, 0x4c0) && !Check(self->owner, 0x4c0);
}
