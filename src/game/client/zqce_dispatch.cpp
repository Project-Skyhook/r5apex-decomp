// Client entities: compact virtual dispatch and forwarding thunks.
#include "tier0/platform.h"

namespace
{
    using ClientMethod = void (*)(void*);

    template<unsigned Offset>
    inline void DispatchClientMethod(void* self)
    {
        auto methods = *static_cast<ClientMethod**>(self);
        methods[Offset / sizeof(ClientMethod)](self);
    }
}

// @decomp va=0x140693bf0 symbol=ClientDispatch_693BF0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_693BF0(void* self)
{
    static_cast<u8*>(self)[0x1300] = true;
    DispatchClientMethod<0x328>(self);
}

// @decomp va=0x140693c10 symbol=ClientDispatch_693C10 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_693C10(void* self)
{
    static_cast<u8*>(self)[0x1300] = false;
    DispatchClientMethod<0x328>(self);
}

extern "C" void* g_ClientInterface_0x14d4138f0;

// @decomp va=0x1405d3820 symbol=ClientDispatch_5D3820 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_5D3820()
{
    DispatchClientMethod<0x60>(g_ClientInterface_0x14d4138f0);
}

extern "C" void* g_ClientInterface_0x14d415040;

// @decomp va=0x140925220 symbol=ClientDispatch_925220 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_925220()
{
    DispatchClientMethod<0x1f0>(g_ClientInterface_0x14d415040);
}

// @decomp va=0x140925240 symbol=ClientDispatch_925240 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_925240()
{
    DispatchClientMethod<0x850>(g_ClientInterface_0x14d415040);
}

// @decomp va=0x1407287e0 symbol=ClientDispatch_7287E0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_7287E0(void* self)
{
    DispatchClientMethod<0x78>(static_cast<u8*>(self) - 0x2c8);
}

// @decomp va=0x14061b660 symbol=ClientDispatch_61B660 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_61B660(void* self)
{
    using Method = void (*)(void*, int);
    auto methods = *static_cast<Method**>(self);
    methods[0x20 / sizeof(Method)](self, 0);
}

// @decomp va=0x14090ba90 symbol=ClientDispatch_90BA90 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_90BA90(void* self)
{
    using Method = void (*)(void*, float);
    auto methods = *static_cast<Method**>(self);
    methods[0x60 / sizeof(Method)](self, 0.0f);
}

// @decomp va=0x140682630 symbol=ClientDispatch_682630 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_682630()
{
    void* self = g_ClientInterface_0x14d415040;
    using Method = void (*)(void*, int);
    auto methods = *static_cast<Method**>(self);
    methods[0x148 / sizeof(Method)](self, 0);
}


