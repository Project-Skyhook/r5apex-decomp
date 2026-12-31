// Updates the enemy team name HUD label from the local player's opposing team entry.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
struct Image;
struct Label
{
    Methods* methods;
    u8 pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    u8 pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    u8 pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};

struct CachedName
{
    const char* text;
    u64 capacity, grow, length;
};

struct EnemyTeamHud
{
    u8 pad[32];
    Label* label;
    CachedName last;
};

struct Player
{
    u8 pad[0x3f0];
    int team;
};

struct EntityEntry
{
    Player* entity;
    u32 serial;
    u8 pad[20];
};

struct Team
{
    u8 pad[0xa14];
    int teamId;
    u8 pad2[0xa38 - 0xa18];
    char name[1];
};

struct TeamList
{
    Team** entries;
    s64 capacity, grow;
    int count;
};

struct BaseHandle
{
    u16 index;
    u16 serial;
};

extern "C" EntityEntry g_ClientEnts_141F33F58[];
extern "C" BaseHandle g_LocalPlayer_14172E9CC;
extern "C" TeamList g_Teams_16447CB18;
extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" void AssignName_14047FA30(CachedName*, const char*, u64);

static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    SetText_1404FEE10(label->text, token, args, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
}

// @decomp va=0x140970160 symbol=UpdateEnemyTeamName_140970160 status=cleaned name=UpdateEnemyTeamName subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEnemyTeamName_140970160(EnemyTeamHud* self)
{
    u32 handle = *reinterpret_cast<u32*>(&g_LocalPlayer_14172E9CC);
    if (handle == ~0u)
        return;
    EntityEntry& entry = g_ClientEnts_141F33F58[u16(handle)];
    if (entry.serial != static_cast<volatile BaseHandle&>(g_LocalPlayer_14172E9CC).serial || !entry.entity)
        return;

    int localTeam = entry.entity->team;
    int enemy;
    if (localTeam != 2)
    {
        if (localTeam != 3)
            return;
        enemy = localTeam - 1;
    }
    else
        enemy = 3;

    const char* name = "";
    const char* argument = name;
    for (int i = 0; i < g_Teams_16447CB18.count; ++i)
    {
        if (g_Teams_16447CB18.entries[i]->teamId == enemy)
        {
            Team* team = g_Teams_16447CB18.entries[i];
            if (team)
            {
                name = team->name;
                argument = name;
            }
            break;
        }
    }

    const char* previous = self->last.length ? self->last.text : "";
    if (!strcmp(previous, name))
        return;
    AssignName_14047FA30(&self->last, name, name ? strlen(name) + 1 : 0);
    Update(self->label, "#HudAutoText_EnemyTeamName", &argument, 1);
}
