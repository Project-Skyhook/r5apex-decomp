// Server: updates a networked byte field.
#include "tier0/platform.h"
namespace {
struct NetworkEntity
{
    struct Methods { void* pad[0x820 / 8]; void (*Changed)(NetworkEntity*, byte*); }* methods;
};
}

// @decomp va=0x140d072b0 symbol=SetNetByte_140D072B0 status=cleaned name=SetNetByte subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetByte_140D072B0(byte* self, byte value)
{
    byte* field = self + 0x4ac;
    if (*field != value)
    {
        auto* owner = reinterpret_cast<NetworkEntity*>(field - 0x4ac);
        owner->methods->Changed(owner, field);
        *field = value;
    }
}
