// Source Engine networksystem: builds lookup indexes for persistence definitions.
#include "tier0/platform.h"

namespace PersistenceIndex
{
struct Field
{
    const char* name;
    int type;
    size_t offset;
    s64 count;
    size_t stride;
    size_t definition;
};

struct Definition
{
    byte reserved[24];
    Field* fields;
    size_t capacity;
    size_t count;
};

struct Enumeration
{
    size_t count;
    byte reserved[32];
};

struct Entry
{
    Field* field;
    size_t offset;
    size_t index;
    size_t flags;
};

struct Schema
{
    byte pad[0x20740];
    Enumeration enums[191];
    byte pad2[0x22530 - 0x20740 - 191 * 40];
    Definition definitions[40];
    byte pad3[0x22cb8 - 0x22530 - 40 * 48];
    Entry entries[16000];
    size_t count;
};

extern "C" void Error_140464C60(const char*, ...);
}
using namespace PersistenceIndex;

// @decomp va=0x14035e6b0 symbol=BuildIndexes_14035E6B0 status=cleaned name=BuildIndexes subsys=network
extern "C" DECOMP_NOINLINE bool BuildIndexes_14035E6B0(Schema* schema, Definition* definition, size_t base, Field** path, size_t depth, size_t limit)
{
    for (size_t i = 0; i < definition->count; ++i)
    {
        Field* field = &definition->fields[i];
        size_t offset = base + field->offset;
        size_t count = field->count > 0 ? field->count : schema->enums[-field->count].count;
        for (size_t j = 0; j < count; ++j)
        {
            size_t position = offset + j * field->stride;
            if (field->type == 5)
            {
                if (depth == limit)
                {
                    Error_140464C60("Items in '%s' are too deeply nested to build indexes (parse depth limit is '%d').\n", field->name, limit);
                    return false;
                }
                auto* nested = &schema->definitions[field->definition];
                path[depth] = field;
                if (!BuildIndexes_14035E6B0(schema, nested, position, path, depth + 1, limit))
                    return false;
            }
            else
            {
                if (schema->count >= 15999)
                {
                    Error_140464C60("Persistent dataDef already at max %d entries, can't add entry '%s'.\n", 16000, field->name);
                    return false;
                }
                size_t index = schema->count;
                Entry& entry = schema->entries[index];
                ++schema->count;
                entry.field = field;
                entry.offset = position;
                entry.index = index;
                entry.flags = 0;
            }
        }
    }
    return true;
}
