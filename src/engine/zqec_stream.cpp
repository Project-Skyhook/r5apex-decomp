// Engine movie playback: initializes stream metadata fields.
#include "tier0/platform.h"

struct StreamInfo
{
    void *vtable;
    u64 values[4];
    byte flags, enabled;
    u64 data;
    int size, type;
    u64 reserved[3];
    int count;
};

// @decomp va=0x1402b34d0 symbol=InitStreamInfo_1402B34D0 status=cleaned name=InitStreamInfo subsys=engine_core
extern "C" NOINLINE StreamInfo *InitStreamInfo_1402B34D0(StreamInfo *info)
{
    info->reserved[0] = 0;
    info->reserved[1] = 0;
    info->reserved[2] = 0;
    info->count = 0;
    info->values[0] = 0;
    info->values[1] = 0;
    info->values[2] = 0;
    info->values[3] = 0;
    info->data = 0;
    info->size = 0;
    info->flags = 1;
    info->enabled = 0;
    info->type = 0x21;
    return info;
}
