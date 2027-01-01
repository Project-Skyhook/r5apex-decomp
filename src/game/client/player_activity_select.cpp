// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
static FORCEINLINE float Root(float a) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(a))); }
namespace
{
struct Variable { byte pad[0x68]; float number; int value; };
struct Clock { byte pad[0x10]; float time; };
struct Player
{
    byte pad[0xc4];
    float rate;
    byte gap[0x730 - 0xc8];
    byte blocked;
    byte pad2[0x1c30 - 0x731];
    byte queued;
    byte pad3[8];
    byte special;
    byte pad4[6];
    byte active, pending;
    float start;
    byte waiting;
    byte pad5[0x2240 - 0x1c49];
    byte* settings;
    byte pad6[0x25c0 - 0x2248];
    float speed;
};
struct State
{
    byte pad[0x60];
    byte moving;
    byte gap[7];
    int offset;
    byte gap2[0xc0 - 0x6c];
    byte disabled;
    byte gap3[0x1c0 - 0xc1];
    Player* player;
};
extern "C" Clock* g_Clock_14171F448;
extern "C" Variable *g_Enabled_142319E28, *g_Allow_142318588, *g_Scale_14231ED78;
extern "C" unsigned g_Mode_1423880E0, g_High_1423868D8, g_Medium_142386F00, g_Low_142387398;
extern "C" bool CanPlay_14091E8A0(State*);
extern "C" void Changed_1407D7E40(Player*, int);
extern "C" bool Complete_14091E810(State*, int, int, float);

static FORCEINLINE int Select(Player* player)
{
    if (g_Enabled_142319E28->value)
    {
        union { byte* settings; u64 addressBits; };
        settings = player->settings;
        int mode = *reinterpret_cast<int*>(settings + g_Mode_1423880E0);
        if ((mode != 1 && mode != 3) || g_Allow_142318588->value)
        {
            float scale = 2.0f * g_Scale_14231ED78->number * 12.0f;
            if (player->speed >= Root(scale * *reinterpret_cast<float*>(settings + g_High_1423868D8)))
                return 0x2c6;
            if (player->speed >= Root(scale * *reinterpret_cast<float*>(settings + g_Medium_142386F00)))
                return 0x2c1;
            return player->speed >= Root(scale * *reinterpret_cast<float*>(settings + g_Low_142387398)) ? 0x2bc : 0x2b7;
        }
    }
    return 0x2b7;
}
}

// @decomp va=0x14091e960 symbol=SelectActivity_14091E960 status=cleaned name=SelectPlayerActivity subsys=client_entities
extern "C" DECOMP_NOINLINE bool SelectActivity_14091E960(State* self, int& activity)
{
    if ((!self->player->active && !self->player->pending) || !CanPlay_14091E8A0(self) || self->player->blocked)
        return false;
    if (self->disabled)
    {
        self->player->queued = 0;
        self->player->waiting = 0;
        return false;
    }
    if (self->player->pending)
    {
        self->player->start = g_Clock_14171F448->time;
        Player* player = self->player;
        if (player->rate != 0)
        {
            player->rate = 0;
            Changed_1407D7E40(player, 8);
        }
        self->player->pending = 0;
        self->player->active = 1;
    }
    self->player->queued = 0;
    self->player->waiting = 0;
    int value = Select(self->player);
    if (self->player->special)
        value = 0x2dd;
    if (Complete_14091E810(self, value, value + 4, self->player->start))
    {
        self->player->active = 0;
        self->player->special = 0;
        self->player->start = 0;
        return false;
    }
    if (!self->moving)
    {
        activity = value;
        return true;
    }
    activity = value + self->offset;
    return true;
}
