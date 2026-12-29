// Client entities: per-frame C_Player update helper.
// @decomp-ltcg
#include "tier0/platform.h"

namespace PlayerUpdate
{
struct Vector { float x,y,z; };
struct Player
{
    struct Table
    {
        void *pad[151];
        bool (*IsPlayer)(Player*);
    } *vt;
    unsigned handle;
    byte pad[0x2188-12];
    Vector angles;
    byte pad2[0x3a93-0x2194];
    bool view;
};
struct Networkable
{
    byte pad[0xf0];
    Vector origin;
    byte pad2[0x1b6c-0xfc];
    unsigned target;
    int sequence, previous;
    byte pad3[0x2080-0x1b78];
    Vector offset;
    byte pad4[0x2f28-0x208c];
    unsigned cockpit;
    byte pad5[0x2fac-0x2f2c];
    bool titan,wasTitan;
    byte pad6[0x3a7a-0x2fae];
    bool local;
};
struct Engine
{
    struct Table
    {
        void *pad[58];
        void (*GetViewAngles)(Engine*,Vector&);
    } *vt;
};
struct View
{
    struct Table
    {
        void *pad[18];
        void (*Set)(View*,const Vector&,const Vector&,float,float);
    } *vt;
};
struct Entry { void *entity; unsigned serial; byte pad[20]; };
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern byte g_Manager_1422C1330[];
    extern Engine *g_Engine_14D415040;
    extern View *g_View_14D4138F0;
    void SetThink_1405D6990(void*,unsigned*,float);
    void BaseUpdate_1405F81D0(Networkable*,int);
    void CalcViewAngles_14086B1F0(Player*,Vector&,const Vector&);
    float GetFov_140861560(Player*);
    void Release_1406207F0(void*);
    void UpdateCockpit_140670990(Player*);
    void UpdateView_14067E7E0(Player*);
    __declspec(noalias) void Finish_14089E300(Player*,bool,int);
}
static FORCEINLINE void *Resolve(const unsigned &handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[(u16)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x140670770 symbol=UpdatePlayer_140670770 status=cleaned name=C_Player::UpdatePlayer subsys=client_entities
extern "C" void UpdatePlayer_140670770(Networkable *self,int type)
{
    Player *player = reinterpret_cast<Player*>(reinterpret_cast<byte*>(self) - 24);
    bool view = player && player->vt->IsPlayer(player) ? player->view : false;
    if (type == 1)
    {
        unsigned handle = *reinterpret_cast<unsigned*>(reinterpret_cast<byte*>(self) - 16);
        SetThink_1405D6990(g_Manager_1422C1330,&handle,-1293.0f);
    }
    BaseUpdate_1405F81D0(self,type);
    if (type == 1 && view)
    {
        Vector angles, adjusted;
        g_Engine_14D415040->vt->GetViewAngles(g_Engine_14D415040,angles);
        CalcViewAngles_14086B1F0(player,adjusted,angles);
        player->angles.x = adjusted.x;
        auto table = g_View_14D4138F0->vt;
        player->angles.z = adjusted.z;
        player->angles.y = adjusted.y;
        self->offset.x = 0;
        self->offset.y = 0;
        self->offset.z = 0;
        table->Set(g_View_14D4138F0,self->origin,angles,GetFov_140861560(player),0.5625f);
    }
    if (player)
        player->vt->IsPlayer(player);
    if (self->local)
    {
        if (self->wasTitan != self->titan && Resolve(self->cockpit))
        {
            Release_1406207F0(Resolve(self->cockpit));
            self->cockpit = ~0u;
        }
        UpdateCockpit_140670990(player);
    }
    if (type == 2)
    {
        void *target = Resolve(self->target);
        if (self->sequence != self->previous && target)
            self->previous = self->sequence;
    }
    volatile bool &titan = self->titan;
    bool current = titan;
    if ((type == 1 && self->local) || self->wasTitan != current)
        UpdateView_14067E7E0(player);
    Finish_14089E300(player,true,0);
}
}

