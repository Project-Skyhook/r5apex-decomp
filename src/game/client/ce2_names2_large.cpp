#include "tier0/platform.h"
#include <string.h>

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
