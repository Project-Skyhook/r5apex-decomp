// Client entities: small state setter, flag, copy, and release helpers.
#include "tier0/platform.h"

struct ClientColor { float r,g,b; };

// @decomp va=0x140715c50 symbol=ClientSetWhite status=cleaned subsys=client_entities
extern "C" void ClientSetWhite(void*, ClientColor* out)
{
    out->r = out->g = out->b = 1.0f;
}

// @decomp va=0x1406e43b0 symbol=ClientGetFlagMode status=cleaned subsys=client_entities
extern "C" int ClientGetFlagMode(const u32* entity)
{
    return (entity[0xa34 / sizeof(u32)] & 8) ? 2 : 1;
}

// @decomp va=0x1406e4610 symbol=ClientSetFlag8 status=cleaned subsys=client_entities
extern "C" void ClientSetFlag8(u32* entity, bool value)
{
    auto& flags = entity[0xa34 / sizeof(u32)];
    flags &= ~0x100u;
    flags |= unsigned(value) << 8;
}

// @decomp va=0x1406bda40 symbol=ClientCopyTriplet status=cleaned subsys=client_entities
extern "C" void ClientCopyTriplet(void*, const u32* src, u32* dst)
{
    dst[0] = src[6];
    dst[1] = src[7];
    dst[2] = src[8];
}

// @decomp va=0x14086e790 symbol=ClientDownVector status=cleaned subsys=client_entities
extern "C" float* ClientDownVector(void*, float* dst)
{
    dst[2] = -1.f;
    dst[1] = dst[0] = 0.f;
    return dst;
}

// @decomp va=0x140736b20 symbol=ClientReleaseIfOwned status=cleaned subsys=client_entities
extern "C" void ClientReleaseIfOwned(u8* self)
{
    if (self[0x14c] & 2)
    {
        using Method = void (*)(u8*, int);
        (*reinterpret_cast<Method**>(self))[0](self, 1);
    }
}




