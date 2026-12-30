#include <intrin.h>
#include "vscript/script_diagnostics.h"
#include "tier0/platform.h"

namespace
{
struct ClientEntity
{
    struct Methods
    {
        void* reserved[0x3C0 / 8];
        bool (*IsClientCreated)(ClientEntity*);
    }* methods;
    byte pad[0x98 - 8];
    unsigned flags;
    byte pad9C[0x754 - 0x9C];
    byte damageType;
};
}

// @decomp va=0x1407dac50 symbol=SetTakeDamageType_1407DAC50 status=cleaned name=SetTakeDamageType subsys=animation
extern "C" DECOMP_NOINLINE void SetTakeDamageType_1407DAC50(ClientEntity* self, int type)
{
    if (unsigned(type) <= 2)
    {
        if (!self->methods->IsClientCreated(self))
            DevWarning_8ddb70("SetTakeDamageType(): Should only be called on client on client-created entities.\n");
        self->damageType = byte(type);
        if (!self->damageType)
        {
            self->flags &= ~(1u << 11);
            return;
        }
        else
            self->flags |= 1u << 11;
    }
    else
    {
        DevWarning_8ddb70("SetTakeDamageType(): Invalid take damage type '%d'", type);
    }
}
