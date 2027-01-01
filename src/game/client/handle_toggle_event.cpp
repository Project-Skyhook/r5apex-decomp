#include "tier0/platform.h"

namespace
{
struct ClientEntity
{
    byte reserved[0x19e9];
    bool enabled;
};
extern "C" void BaseEvent_140602850(ClientEntity*, void*, void*, int, const char*, void*, void*);
}

// @decomp va=0x1405dd940 size=28 status=cleaned name=HandleToggleEvent symbol=HandleToggleEvent_1405DD940 subsys=client_entities
extern "C" DECOMP_NOINLINE void HandleToggleEvent_1405DD940(ClientEntity* self, void* origin, void* angles, int event,
    const char* options, void* context, void* data)
{
    if (event != 55)
        return BaseEvent_140602850(self, origin, angles, event, options, context, data);
    self->enabled = *options == '1';
}
