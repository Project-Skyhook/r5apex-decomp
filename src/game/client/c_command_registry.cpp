#include "game/shared/command_registry.h"

using namespace CommandRegistry;

// @decomp va=0x1408eac20 symbol=RemoveEntry_1408EAC20 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" void RemoveEntry_1408EAC20(Registry* self, u64 key)
{
    Remove<0xf4>(self, key);
}

// @decomp va=0x1408eaeb0 symbol=RemoveEntry_1408EAEB0 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" void RemoveEntry_1408EAEB0(Registry* self, u64 key)
{
    Remove<0x18>(self, key);
}

// @decomp va=0x1408eb0f0 symbol=RemoveEntry_1408EB0F0 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" void RemoveEntry_1408EB0F0(Registry* self, u64 key)
{
    Remove<0x20>(self, key);
}

// @decomp va=0x1408eacd0 symbol=GetEntry_1408EACD0 status=cleaned name=GetEntry subsys=client_entities
extern "C" void* GetEntry_1408EACD0(Store* self, u64 key)
{
    return Get<0xf4>(self->table, key);
}

// @decomp va=0x1408eaf60 symbol=GetEntry_1408EAF60 status=cleaned name=GetEntry subsys=client_entities
extern "C" void* GetEntry_1408EAF60(Store* self, u64 key)
{
    return Get<0x18, true>(self->table, key);
}

// @decomp va=0x1408eb1a0 symbol=GetEntry_1408EB1A0 status=cleaned name=GetEntry subsys=client_entities
extern "C" void* GetEntry_1408EB1A0(Store* self, u64 key)
{
    return Get<0x20>(self->table, key);
}
