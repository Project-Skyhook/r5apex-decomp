#include "tier0/platform.h"

namespace
{
struct Data { u32 values[4]; };
struct Record
{
    char first[64], second[64];
    u8 active, reserved81, enabled, reserved83;
    u32 flags, firstId;
    Data firstData;
    u32 secondId;
    Data secondData;
};
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
}

static FORCEINLINE void CopyField(char* dst, const char* src)
{
    CopyText_1411BD6D0(dst, src, 64);
    dst[63] = 0;
}

// @decomp va=0x1406e1270 symbol=CopyClientRecord_1406E1270 status=cleaned name=CopyClientRecord subsys=client_entities
extern "C" DECOMP_NOINLINE Record* CopyClientRecord_1406E1270(Record* self, const Record* source)
{
    if (self != source)
    {
        CopyField(self->first, source->first);
        CopyField(self->second, source->second);
        self->firstData = source->firstData;
        self->firstId = source->firstId;
        self->secondData = source->secondData;
        self->active = source->active;
        self->enabled = source->enabled;
        self->flags = source->flags;
        self->secondId = source->secondId;
    }
    return self;
}
