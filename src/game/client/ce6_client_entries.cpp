#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientState_ResetEntries.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte pad[0x138];
    int revision;
    byte reserved[0x1af4];
    bool updated;
    byte pad2[8];
    bool dirty;
    byte pad3[6];
    bool touched, repeated;
    byte pad4[6];
    bool pending;
};

struct ClientState
{
    byte pad[0x7c];
    int revision;
    byte reserved[0xc0];
    int selected;
    bool active;
    byte pad2[0x7b];
    ClientEntity* entity;
};
extern "C" void UpdateClientEntity_14061F810(ClientEntity*);
extern "C" void ResetClientEntry_14091E100(ClientState*, int);
}

// @decomp va=0x14091d8a0 symbol=ClientState_ResetEntries status=cleaned name=ClientState_ResetEntries subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientState_ResetEntries(ClientState* state)
{
    state->entity->updated = false;
    state->entity->dirty = false;
    state->selected = -1;
    state->active = false;
    state->entity->pending = false;
    state->entity->touched = false;
    state->entity->repeated = false;

    ClientEntity* entity = state->entity;
    UpdateClientEntity_14061F810(entity);
    state->revision = entity->revision;
    for (int slot = 0; slot < 9; ++slot)
        ResetClientEntry_14091E100(state, slot);
}
