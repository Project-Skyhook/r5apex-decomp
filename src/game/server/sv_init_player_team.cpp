// Source Engine server_and_world: Initializes player team, name, state, and squad metadata.
// @decomp-ltcg
#include "tier0/pointer_bits.h"
#include <intrin.h>
namespace TeamInitialize
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Engine
{
    struct Methods
    {
        void* pad[0x388/8];
        bool (*Enabled)(Engine*);
        void* gap[(0x468-0x390)/8];
        int (*Team)(Engine*, unsigned short);
    };
    Methods* methods;
};
struct Player
{
    void* methods;
    unsigned handle;
    char gap[0x58 - 12];
    short index;
    char gap2[0x78 - 0x5a];
    const char* type;
    char gap3[0x238 - 0x80];
    const char* name;
    char gap4[0x594 - 0x240];
    int team;
    char gap5[0x6300 - 0x598];
    int state;
    char gap6[0x634c - 0x6304];
    int color, group, role, reserved;
    bool leader;
    template<class T>
    __forceinline void Set(T& field, const T& value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};


struct Entry
{
    Player* entity;
    unsigned serial;
    char gap[20];
    const char* name;
    const char* type;
};
extern Entry g_Entries_14241F1A8[];
static __declspec(noinline) void UpdateNames_140D36CF0(void*, Player* player)
{
    unsigned handle = player->handle;
    if (handle == ~0u)
        return;
    Entry& entry = g_Entries_14241F1A8[handle & 65535];
    if (entry.serial != handle >> 16 || !entry.entity)
        return;
    const char* type = entry.entity->type;
    entry.type = type && *type ? type : nullptr;
    entry.name = entry.entity->name;
}

struct Argument { void* object; unsigned unused, type; };
extern Engine* engine_14D4EC388;
extern void Think_140DD86E0(Player*);
extern void SetNextThink_140B5CEC0(Player*, float, const char*);
extern int Format_14047CBE0(char*, int, const char*, ...);
extern void Activate_140E43750(Globals*, Player*);
extern void* g_Single_141729788;
extern void* g_Multi_1417294C8;
extern void* g_VM_14D4EA680;
extern void* GetInstance_140B5EB70(Player*);
extern void Run_141055BF0(void*, void*, Argument*, int, void*, void*);
extern void Finish_140D640E0();

extern void* g_TeamScript_141729488;
extern void Warning_1408DDB70(const char*, ...);
extern void ChangeTeam_140DC88E0(Player*, int);
extern void Reset_140DBBAF0(Player*);
extern void GetColor_140C61490(int, int*);
extern int GetGroup_140C61570(int);
extern int GetRole_140C61620(int);
extern bool IsLeader_140C616D0(int);
inline void Run(void* script, Player* self)
{
    if (script)
    {
        Argument arg;
        void* instance = GetInstance_140B5EB70(self);
        arg.type = 0x230000;
        arg.object = instance;
        Run_141055BF0(g_VM_14D4EA680, script, &arg, 1, nullptr, nullptr);
    }
}
}
using namespace TeamInitialize;


// @decomp va=0x140dc0080 symbol=InitializePlayerTeam status=cleaned name=sub_140dc0080 subsys=server_and_world
extern "C" void InitializePlayerTeam(Player* self)
{
    int team = PointerOps::ThroughSimd(engine_14D4EC388->methods)->Team(engine_14D4EC388, self->index);
    if (static_cast<unsigned>(team - 1) > 126u)
        Warning_1408DDB70("Unsupported team %d for player", team);
    else
    {
        if (team != self->team)
            ChangeTeam_140DC88E0(self, team);
        Run(g_TeamScript_141729488, self);
        const char* name = "player";
        self->Set(self->name, name);
        UpdateNames_140D36CF0(nullptr, self);
        Reset_140DBBAF0(self);
    }
    self->state = 0;
    if (engine_14D4EC388->methods->Enabled(engine_14D4EC388))
    {
        int color = 0x1000000;
        GetColor_140C61490(self->index - 1, &color);
        self->Set(self->color, color);
        self->Set(self->group, GetGroup_140C61570(self->index - 1));
        self->Set(self->role, GetRole_140C61620(self->index - 1));
        self->Set(self->leader, IsLeader_140C616D0(self->index - 1));
    }
    else
    {
        self->Set(self->color, 0);
        self->Set(self->group, 0);
        self->Set(self->role, 0);
        self->Set(self->leader, false);
    }
}
