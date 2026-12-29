// Source Engine networksystem: FormatLocalizedText implementation.
#include "tier0/platform.h"

namespace LocalizedText
{
struct Storage
{
    byte pad[0x1598];
    unsigned used;
    char text[0x2008];
};
struct Localizer
{
    void* reserved[3];
    Storage* storage;
};
extern "C" bool Format_1402FB4E0(const char*, const char**, int, char*, unsigned, unsigned*);
}
using namespace LocalizedText;

// @decomp va=0x1402fb6e0 symbol=FormatLocalizedText_1402FB6E0 status=cleaned name=FormatLocalizedText subsys=network
extern "C" DECOMP_NOINLINE const char* FormatLocalizedText_1402FB6E0(Localizer* self, const char* format,
    const char* a, const char* b, const char* c, const char* d, const char* e)
{
    const char* args[5] = {a, b, c, d, e};
    if (!*format)
        return format;
    Storage* storage = self->storage;
    char* result = storage->text + storage->used;
    unsigned length;
    if (!Format_1402FB4E0(format, args, 5, result, sizeof(storage->text) - storage->used, &length))
        return "***";
    storage->used += length;
    return result;
}
