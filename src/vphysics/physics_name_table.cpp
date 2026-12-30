#include "tier0/platform.h"

namespace
{
struct NameService
{
    struct Methods
    {
        void* pad00[65];
        void (*Add)(NameService*, const char*, int);
        void* pad210[1];
        void (*Remove)(NameService*, const char*);
    }* methods;
};
extern "C" NameService* g_NameService_14D40B2F0;
struct Entry
{
    byte links[8];
    u16 page;
    u16 offset;
};

struct Names
{
    byte reserved[0x38];
    byte table[8];
    Entry* entries;
    byte reserved48[0x12];
    u16 count;
    byte reserved5c[0x1c];
    const char** pages;
};
extern "C" void Clear_140480600(void*);
}

// @decomp va=0x1405be080 symbol=Physics_ClearNames status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void Physics_ClearNames(Names* self)
{
    for (int i = 0; i < self->count; ++i)
    {
        const char* name;
        u16 id = u16(i);
        if (id == 0xffff)
            name = "";
        else
        {
            const Entry& entry = self->entries[id];
            name = self->pages[entry.page] + entry.offset + 0x12;
        }
        NameService* service = g_NameService_14D40B2F0;
        service->methods->Remove(service, name);
    }
    Clear_140480600(self->table);
}
