// Source Engine materialsystem: ExecutePacket implementation.
#include "tier0/platform.h"

namespace
{
struct Parameters
{
    float values[15];
};
struct Packet
{
    void (*apply)(void*, Parameters*);
    void* target;
    Parameters parameters;
};
}

// @decomp va=0x1403cbd30 symbol=ExecutePacket_1403CBD30 status=cleaned name=ExecutePacket subsys=rendering
extern "C" DECOMP_NOINLINE u8* ExecutePacket_1403CBD30(u8* input)
{
    auto* packet = reinterpret_cast<Packet*>(input + (-static_cast<u32>(reinterpret_cast<uintptr_t>(input)) & 7));
    alignas(16) Parameters parameters = packet->parameters;
    packet->apply(packet->target, &parameters);
    return reinterpret_cast<u8*>(packet + 1);
}
