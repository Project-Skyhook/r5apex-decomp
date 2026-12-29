#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_GameMovement::ProcessMovement.
// ---------------------------------------------------------------------------

namespace ClientMovement
{
struct Vector
{
    float x, y, z;
    FORCEINLINE void Set(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct MoveData
{
    byte pad[0xc];
    Vector viewAngles;
    byte pad2[0x24-0x18];
    int buttons, oldButtons;
    byte pad3[0xd4-0x2c];
    float maxSpeed;
    byte pad4[0x118-0xd8];
    Vector origin, velocity;
};
struct Player
{
    byte pad[0x140];
    Vector velocity, origin;
    byte pad2[0x1a4c-0x158];
    bool processing;
    byte pad3[0x358c-0x1a4d];
    float laggedMovement;
};
struct GameMovement
{
    void* methods;
    Player* player;
    MoveData* mv;
    byte reserved[0x484-0x18];
    Vector oldOrigin;
    byte pad[0x620-0x490];
    bool speedCropped;
};
struct Engine;
struct Methods { void* pad[0x6a0/8]; bool (*skipMovement)(Engine*); };
struct Engine { Methods* methods; };
struct Globals { byte pad[0x30]; float frametime; };

extern "C" Engine* g_Engine_14D415040;
extern "C" Globals* g_Globals_14171F448;
extern "C" void AngleVectors_14042C3A0(Vector*, Vector*, Vector*, Vector*);
extern "C" void CalcAbsoluteVelocity_140620060(Player*);
extern "C" void CalcAbsolutePosition_14061F810(Player*);
extern "C" float GetMaxSpeed_140804AF0(Player*);
extern "C" void PlayerMove_1408221B0(GameMovement*);

// @decomp va=0x140805ee0 symbol=ProcessMovement_140805EE0 status=cleaned name=C_GameMovement::ProcessMovement subsys=client_entities
extern "C" DECOMP_NOINLINE void ProcessMovement_140805EE0(GameMovement* self, Player* player, MoveData* mv)
{
    if (g_Engine_14D415040->methods->skipMovement(g_Engine_14D415040))
        return;
    Globals* globals = g_Globals_14171F448;
    float saved = globals->frametime;
    self->player = player;
    self->mv = mv;
    self->speedCropped = false;
    self->oldOrigin.Set(mv->origin);
    globals->frametime *= self->player->laggedMovement;
    Vector forward, right;
    AngleVectors_14042C3A0(&self->mv->viewAngles, &forward, &right, nullptr);
    Player* current = self->player;
    CalcAbsoluteVelocity_140620060(current);
    self->mv->velocity.Set(current->velocity);
    current = self->player;
    CalcAbsolutePosition_14061F810(current);
    self->mv->origin.Set(current->origin);
    self->mv->maxSpeed = GetMaxSpeed_140804AF0(player);
    PlayerMove_1408221B0(self);
    self->mv->oldButtons = self->mv->buttons;
    if (self->player)
        self->player->processing = false;
    g_Globals_14171F448->frametime = saved;
}
}
