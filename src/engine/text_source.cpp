#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct TextSource
{
    const char* text;
    size_t length;
    u64 fields[3];
    int flags;
};
}

// @decomp va=0x1405a8190 size=49 symbol=InitTextSource status=cleaned
extern "C" DECOMP_NOINLINE TextSource* InitTextSource(TextSource* self, const char* text)
{
    self->text = text;
    self->fields[0] = 0;
    self->fields[1] = 0;
    self->fields[2] = 0;
    self->flags = 0;
    size_t i = size_t(-1);
    _ReadBarrier();
    const char* start = self->text;
    do
    {
        ++i;
    } while (start[i]);
    self->length = i;
    return self;
}
