// Server world: precaches model and asset fields referenced by settings.
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptPrecache
{
struct Field
{
    u8 pad[17];
    u8 flags;
    u16 unknown;
    u16 offset;
    u8 tail[10];
};
struct Table;
struct TableMethods
{
    void* pad[8];
    int (*AddString)(Table*, bool, const char*, int, const void*);
};
struct Table { TableMethods* methods; };
struct Resource { u8 data[8]; };
struct OptionalResource { Resource value; bool active; u8 pad; };
struct Settings
{
    u32 id;
    bool cached;
    char pad[0x6f3];
    char strings[0xc08];
    u8 fields[0x1150];
    Resource resources[1056];
    u32 count;
    int reserved;
    OptionalResource first, second, third;
};
extern "C" Field g_fields_165C41D60[];
extern "C" Table* g_table_14D4EC398;
extern "C" Table* g_table_14D4EC378;
extern "C" void Precache_140CFDCC0(const char*);
extern "C" void PrecacheResource_140C79D00(Settings*, Resource*);
extern "C" void RegisterResource_140C79C60(Settings*, Resource*);
}
using namespace ScriptPrecache;

// @decomp va=0x140c79df0 symbol=PrecacheSettings_140C79DF0 status=cleaned name=PrecacheSettings subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheSettings_140C79DF0(Settings* self)
{
    if (self->cached)
        return;

    const u32 zero = 0;
    u64 i = 934 * sizeof(Field);
    do
    {
        Field& field = (*reinterpret_cast<Field*>(reinterpret_cast<u8*>(g_fields_165C41D60) + i));
        const char* value = *reinterpret_cast<const char**>(self->fields + field.offset);
        if (*value == zero)
        {
            i += sizeof(Field);
            continue;
        }
        Table* table;
        if (field.flags & 4)
            table = g_table_14D4EC398;
        else if (field.flags & 8)
            table = g_table_14D4EC378;
        else
        {
            if (field.flags & 16)
                Precache_140CFDCC0(value);
            i += sizeof(Field);
            continue;
        }
        table->methods->AddString(table, true, value, -1, nullptr);
        i += sizeof(Field);
    } while (i < 984 * sizeof(Field));

    if (self->first.active)
        PrecacheResource_140C79D00(self, &self->first.value);
    if (self->second.active)
        PrecacheResource_140C79D00(self, &self->second.value);
    if (self->third.active)
        PrecacheResource_140C79D00(self, &self->third.value);
    for (u32 i = zero; i < self->count; ++i)
        PrecacheResource_140C79D00(self, &self->resources[i]);

    for (u64 i = 931 * sizeof(Field); i <= 933 * sizeof(Field); i += sizeof(Field))
    {
        u16 offset = *reinterpret_cast<u16*>(self->fields + (*reinterpret_cast<Field*>(reinterpret_cast<u8*>(g_fields_165C41D60) + i)).offset);
        if (offset)
            Precache_140CFDCC0(self->strings + offset);
    }

    if (self->first.active)
        RegisterResource_140C79C60(self, &self->first.value);
    if (self->second.active)
        RegisterResource_140C79C60(self, &self->second.value);
    if (self->third.active)
        RegisterResource_140C79C60(self, &self->third.value);
    for (u32 i = zero; i < self->count; ++i)
        RegisterResource_140C79C60(self, &self->resources[i]);
    self->cached = true;
}
