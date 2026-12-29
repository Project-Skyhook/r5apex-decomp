// Server forward input.
#include "tier0/platform.h"

namespace ServerInputs
{
struct Input
{
    void* activator;
    void* caller;
};
struct Entity
{
    struct Methods
    {
        void* pad[129];
        void (*first)(Entity*, void*);
        void* reserved;
        void (*second)(Entity*, void*);
    }* methods;
};
}
using namespace ServerInputs;

// @decomp va=0x140e27530 symbol=ForwardInput_140E27530 status=cleaned name=ForwardInput subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardInput_140E27530(Entity* entity, const Input* input)
{
    entity->methods->first(entity, input->caller);
}

// @decomp va=0x140e27540 symbol=ForwardInput_140E27540 status=cleaned name=ForwardInput subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardInput_140E27540(Entity* entity, const Input* input)
{
    entity->methods->second(entity, input->caller);
}
