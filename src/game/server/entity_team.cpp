#include "vscript/script_variant.h"
#include <intrin.h>

namespace ServerTeam
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;

struct Globals
{
    byte pad[0x78];
    struct Table
    {
        byte pad[0x40];
        short dirty[0x8000];
    }* table;
};
extern "C" Globals* g_Globals_14D4EC368;

struct Entity
{
    struct Methods
    {
        void* pad[0x188 / 8];
        Entity* (*Animating)(Entity*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0x594 - 0x5a];
    int team;
    byte gap2[0xb2c - 0x598];
    int skin;

    FORCEINLINE void Set(int& field, int value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&g_Globals_14D4EC368->table->dirty[index], 0x200);
            field = value;
        }
    }
};
struct Header
{
    void* reserved;
    struct Model { byte pad[0x9c]; int flags; }* model;
};
extern "C" Header* GetStudioHeader_140B38A40(Entity*);
extern "C" void* g_TeamCallback_1417291C8;
extern "C" void* GetScriptInstance_140B5EB70(Entity*);

// @decomp va=0x140cfc820 size=354 symbol=SetEntityTeam_140CFC820 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SetEntityTeam_140CFC820(Entity* self, int team)
{
    if (self->team == team)
        return true;
    if (!self->team)
    {
        Entity* anim = self->methods->Animating(self);
        if (anim)
        {
            Header* header = GetStudioHeader_140B38A40(anim);
            if (header && (header->model->flags & 8))
            {
                if (team == 2)
                    anim->Set(anim->skin, 0);
                else
                    anim->Set(anim->skin, 1);
            }
        }
    }
    self->Set(self->team, team);
    if (void* callback = g_TeamCallback_1417291C8)
    {
        void* instance = GetScriptInstance_140B5EB70(self);
        Variant arg;
        arg.flags = 0;
        arg.kind = 35;
        arg.object = instance;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &arg, 1, nullptr, nullptr);
    }
    return true;
}
}
