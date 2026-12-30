#include "game/shared/command_registry.h"

using namespace CommandRegistry;

// @decomp va=0x140c7bbf0 symbol=GetEntry_140C7BBF0 status=cleaned name=GetEntry subsys=server_and_world
extern "C" void* GetEntry_140C7BBF0(Store* self, u64 key)
{
    return Get<0x20, true>(self->table, key);
}
