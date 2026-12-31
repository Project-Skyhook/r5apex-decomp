#include "tier0/pointer_bits.h"

namespace
{
struct ClientState
{
    byte pad[0x18a90];
    bool pending;
    char text[512];
};

extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x1402d4c50 symbol=ClientState_SetPendingText_1402D4C50 status=cleaned name=CClientState::SetPendingText subsys=network
extern "C" DECOMP_NOINLINE void ClientState_SetPendingText_1402D4C50(ClientState* self, const char* text)
{
    auto* state = PointerOps::ThroughCarry(self);
    Copy_1411BD6D0(self->text, text, sizeof(self->text));
    self->text[sizeof(self->text) - 1] = 0;
    state->pending = true;
}
