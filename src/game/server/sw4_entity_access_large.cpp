// Server auto crouch filter, get player flag, destroy by class, and related helpers.
#include "tier0/platform.h"

namespace ServerEntityAccess
{
struct Player
{
    struct Methods
    {
        void* reserved[93];
        bool (*isPlayer)(Player*);
    }* methods;
    byte pad[0x5ee5 - 8];
    bool flag;
};
struct Factory
{
    struct Methods
    {
        void* create;
        void (*destroy)(Factory*, void*);
    }* methods;
};
struct Dictionary
{
    struct Methods
    {
        void* reserved[3];
        Factory* (*find)(Dictionary*, const char*);
    }* methods;
};
struct Mask { u64 bits[2]; };
struct Server
{
    struct Methods
    {
        void* reserved[120];
        Mask* (*clients)(Server*);
    }* methods;
};
extern Server* server_14D4EC388;
struct TeamRoster
{
    Player** data;
    u64 capacity, growth;
    int count;
};
extern void Grow_1401EE690(TeamRoster*, int);
struct Page
{
    void* methods;
    int handle;
    byte pad[0xb10 - 12];
    int index;
};
struct World
{
    byte pad[0xb80];
    int pages[64];
    int count;
};
extern World* world_14D4ECEF8;
extern void InitPage_140CF9FD0(Page*);
struct Callback
{
    struct Vector { float x, y, z; };
    byte pad[32];
    void (*call)(byte*, const Vector&, const Vector&, const Vector&);
    int adjustment;
    byte* object;
    Vector a, b, c;
};
}
using namespace ServerEntityAccess;

// @decomp va=0x140e31800 symbol=AutoCrouchFilter_140E31800 status=cleaned name=CTriggerAutoCrouch::vfunc_281 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool AutoCrouchFilter_140E31800(void*, Player* other)
{
    if (other && other->methods->isPlayer(other))
        return true;
    return false;
}

// @decomp va=0x140e48340 symbol=GetPlayerFlag_140E48340 status=cleaned name=GetPlayerFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetPlayerFlag_140E48340(Player* player)
{
    if (!player || !player->methods->isPlayer(player))
        return false;
    return player->flag;
}

// @decomp va=0x140e36c60 symbol=DestroyByClass_140E36C60 status=cleaned name=CEntityFactoryDictionary::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyByClass_140E36C60(Dictionary* dict, const char* name, void* entity)
{
    Factory* factory = dict->methods->find(dict, name);
    if (factory)
        factory->methods->destroy(factory, entity);
}

// @decomp va=0x140e7da30 symbol=InvokeMember_140E7DA30 status=cleaned name=CMemberFunctor3::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void InvokeMember_140E7DA30(Callback* fn)
{
    fn->call(fn->object + fn->adjustment, fn->a, fn->b, fn->c);
}

// @decomp va=0x140e0afb0 symbol=GetSoundRecipients_140E0AFB0 status=cleaned name=CImportantOnEntSound::vfunc_22 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetSoundRecipients_140E0AFB0(byte* entity, Mask* out)
{
    Mask recipients = *reinterpret_cast<Mask*>(entity + 0xb20);
    auto server = server_14D4EC388;
    *out = recipients;
    Mask* clients = server->methods->clients(server);
    out->bits[0] &= clients->bits[0];
    out->bits[1] &= clients->bits[1];
}

// @decomp va=0x140e13880 symbol=AddTeamPlayer_140E13880 status=cleaned name=CTeam::vfunc_279 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddTeamPlayer_140E13880(byte* team, Player* player)
{
    auto roster = reinterpret_cast<TeamRoster*>(team + 0xb10);
    int index = roster->count;
    Grow_1401EE690(roster, 1);
    roster->data[index] = player;
}

// @decomp va=0x140e55df0 symbol=RegisterLinkPage_140E55DF0 status=cleaned name=CEntityLinkPage::vfunc_40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterLinkPage_140E55DF0(Page* page)
{
    InitPage_140CF9FD0(page);
    auto world = world_14D4ECEF8;
    world->pages[page->index] = page->handle;
    int count = page->index + 1;
    world->count = count > world->count ? count : world->count;
}
