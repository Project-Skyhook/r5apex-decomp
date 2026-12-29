// @decomp-flags /fp:precise
// Source Engine: Populates the 256-entry symmetric normalized byte lookup table in [-1, 1].
#include "tier0/platform.h"

extern "C" float g_normalizedBytes_1660AB330[256];

// @decomp va=0x1401b8200 symbol=BuildNormalizedByteTable_1401B8200 status=cleaned name=BuildNormalizedByteTable_1401B8200 subsys=engine_core
extern "C" DECOMP_NOINLINE void BuildNormalizedByteTable_1401B8200()
{
    float value = -127.0f;
    for (u32 i = 0; i < 128; ++i)
    {
        const float normalized = value / 127.0f;
        g_normalizedBytes_1660AB330[i] = normalized;
        g_normalizedBytes_1660AB330[255 - i] = -normalized;
        value += 1.0f;
    }
}
