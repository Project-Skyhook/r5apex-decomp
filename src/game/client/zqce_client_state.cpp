// Client entities: initializes client entity state fields and links the owner entity.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct ClientEntity
{
    byte pad[0x138];
    int revision;
    byte pad1[0xa28 - 0x13c];
    unsigned flags;
    byte pad2[0x1c30 - 0xa2c];
    bool updated;
    int updateCount;
    bool changed, dirty;
    byte pad3[6];
    bool touched, repeated;
    int count;
    bool pending;
};

struct ClientState
{
    bool ready;
    byte mode[2];
    byte pad0[5];
    bool started;
    byte pad1[15];
    bool enabled;
    u64 storage[3];
    int size;
    u64 cache[3];
    byte pad2[9];
    bool visible;
    float position[2];
    float scale;
    int current;
    byte pad3[4];
    int previous, revision;
    byte pad4[0x24];
    int sequence;
    u64 timestamp;
    bool valid;
    int duration;
    bool running;
    int counter;
    bool active;
    byte pad5[15];
    bool stale;
    byte pad6[11];
    float lastUpdate;
    u16 index;
    u16 handles[37];
    int total;
    int indices[3];
    bool paused;
    int selected;
    bool selectedActive, flag, hidden;
    byte pad7[5];
    bool locked;
    byte pad8[0x1c0 - 0x14d];
    ClientEntity* entity;
};
extern "C" void UpdateClientEntity_14061F810(ClientEntity*);
extern "C" void SetEntryCount_140600780(ClientEntity*, int);
extern "C" void ResetClientEntry_14091E100(ClientState*, int);
}

// @decomp va=0x14091d680 symbol=ClientState_Init_14091D680 status=cleaned name=ClientState_Init subsys=client_entities
extern "C" DECOMP_NOINLINE ClientState* ClientState_Init_14091D680(ClientState* state, ClientEntity* entity)
{
    memset(state->handles, -1, sizeof(state->handles) - 2);
    state->handles[36] = 0xffff;
    state->entity = entity;
    state->ready = false;
    state->enabled = false;
    state->storage[2] = state->storage[1] = state->storage[0] = 0;
    state->size = 0;
    state->cache[2] = state->cache[1] = state->cache[0] = 0;
    state->current = 0;
    state->sequence = 0;
    state->previous = 0;
    UpdateClientEntity_14061F810(entity);
    state->revision = entity->revision;
    state->timestamp = 0;
    state->entity->updated = false;
    state->entity->dirty = false;
    state->entity->updateCount = 0;
    state->entity->changed = false;
    state->valid = true;
    state->duration = 864;
    state->running = false;
    state->counter = 0;
    state->active = false;
    state->stale = false;
    state->index = 0;
    state->lastUpdate = -10.0f;
    state->total = 0;
    state->indices[2] = state->indices[1] = state->indices[0] = -1;
    state->paused = false;
    state->selected = -1;
    state->selectedActive = false;
    state->mode[0] = state->mode[1] = 0;
    state->started = false;
    state->position[0] = state->position[1] = 0;
    state->visible = true;
    state->entity->pending = false;
    state->entity->touched = false;
    state->entity->repeated = false;
    state->entity->count = 0;
    state->scale = 1.0f;
    state->flag = (entity->flags >> 7) & 1;
    state->hidden = false;
    state->locked = false;
    SetEntryCount_140600780(state->entity, 9);
    for (int i = 0; i < 9; ++i)
        ResetClientEntry_14091E100(state, i);
    state->ready = true;
    return state;
}
