// Server activate player.
#include <intrin.h>
namespace PlayerActivation
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x5c]; int mode; int unused; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Engine
{
    struct Methods
    {
        void* pad[26];
        void (*Command)(Engine*, int, const char*);
        void* gap[35];
        bool (*Check)(Engine*, int);
    };
    Methods* methods;
};
struct Player
{
    char pad[0x38];
    void (*think)(Player*);
    char gap[0x18];
    short index;
    char gap2[0x6bdc - 0x5a];
    float start, last;
    char gap3[0x6c20 - 0x6be4];
    __int64 state;
    bool pending;
    float time;
    char gap4[0x6e39 - 0x6c30];
    bool active;
    char gap5[0x7224 - 0x6e3a];
    float activation;
    char gap6[0x7a78 - 0x7228];
    __int64 extra;
};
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
inline bool Check(Player* self)
{
    return engine_14D4EC388->methods->Check(engine_14D4EC388, self->index - 1);
}
inline void Run(void*& script, Player* self)
{
    if (script)
    {
        Argument arg;
        arg.object = GetInstance_140B5EB70(self);
        arg.type = 0x230000;
        Run_141055BF0(g_VM_14D4EA680, script, &arg, 1, nullptr, nullptr);
    }
}
}
using namespace PlayerActivation;

// @decomp va=0x140dd81c0 symbol=ActivatePlayer status=cleaned name=ActivatePlayer subsys=server_and_world
extern "C" void ActivatePlayer(Player* self, bool stopVideos)
{
    if (self->state)
    {
        if (self->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
        self->state = 0;
    }
    Engine* engine = engine_14D4EC388;
    self->pending = false;
    engine->methods->Check(engine, self->index - 1);
    if (!stopVideos)
    {
        if (!Check(self))
        {
            self->think = Think_140DD86E0;
            SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 1, nullptr);
        }
    }
    else
    {
        char cmd[256];
        Format_14047CBE0(cmd, sizeof(cmd), "%s %f\n", "stopvideos_fadeout", 1.5);
        engine_14D4EC388->methods->Command(engine_14D4EC388, self->index, cmd);
    }
    Globals* globals = gpGlobals_14D4EC368;
    self->active = true;
    self->time = globals->time;
    self->extra = 0;
    self->last = self->start = globals->time;
    Activate_140E43750(globals, self);
    globals = gpGlobals_14D4EC368;
    self->activation = globals->time;
    if (globals->mode == 1)
        Run(g_Single_141729788, self);
    else
        Run(g_Multi_1417294C8, self);
    Finish_140D640E0();
    Check(self);
}
