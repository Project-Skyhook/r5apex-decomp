#include "tier0/platform.h"

namespace
{
struct IdList
{
    byte reserved[0xe2];
    u16 ids[37];
    u32 count;
};
extern "C" u16 g_Ids_142371A50[];
}

// @decomp va=0x1409208d0 symbol=AppendUniqueId_1409208D0 status=cleaned name=AppendUniqueId subsys=client_entities
extern "C" DECOMP_NOINLINE void AppendUniqueId_1409208D0(IdList* self, int index)
{
    const u16& id = g_Ids_142371A50[index];
    u16* end = self->ids + self->count;
    u16* current = self->ids;
    while (current != end && *current != id)
        ++current;
    if (current == end)
        self->ids[self->count++] = id;
}
