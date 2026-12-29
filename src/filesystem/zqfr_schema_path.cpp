// Persistence: formats the current persistence schema iterator path as a string.
#include "tier0/platform.h"

namespace
{
struct Field
{
    const char* name;
    int type;
    int reserved;
    int offset;
    int pad2;
    long long count;
    int stride;
    int reserved2;
    u64 structure;
};
struct Definition
{
    byte pad[24];
    Field* fields;
    byte reserved[8];
    int count;
};
struct Frame
{
    int offset;
    int field;
    int item;
    Definition* definition;

    Frame() : offset(0), field(0), item(0), definition(nullptr) {}
};
struct Iterator
{
    byte* schema;
    byte pad[8];
    bool active;
    int current;
    int total;
    int depth;
    char name[256];
    char path[256];
    byte reserved[256];
    Frame stack[32];
};

struct Enumeration
{
    const char** names;
    byte reserved[32];
};
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" char* Copy_1411BD6D0(char*, const char*, u64);
extern "C" char* Append_1411C1A80(char*, const char*, u64);
extern "C" u64 strlen(const char*);

__forceinline const char* FieldName(Iterator* self, const Frame& frame, const Field& field)
{
    if (!self->active)
        return "invalid";
    char* name = self->name;
    if (field.count <= 0)
    {
        const auto* enums = reinterpret_cast<const Enumeration*>(self->schema);
        const char* key = enums[0xcfb - static_cast<long long>(int(field.count))].names[frame.item];
        if (*key)
            Format_14047CBE0(name, 256, "%s[%s]", field.name, key);
        else
            Format_14047CBE0(name, 256, "%s[null]", field.name);
    }
    else if (field.count > 1)
        Format_14047CBE0(name, 256, "%s[%d]", field.name, frame.item);
    else
    {
        Copy_1411BD6D0(name, field.name, 256);
        name[255] = 0;
    }
    return name;
}

__forceinline void AppendPath(char* path, const char* name)
{
    u64 used = strlen(path);
    u64 count = strlen(name);
    if (used + count >= 256)
        count = 255 - used;
    if (count)
        Append_1411C1A80(path, name, count)[255] = 0;
}
}

// @decomp va=0x140361f10 symbol=SchemaIteratorPath status=cleaned name=SchemaIteratorPath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* SchemaIteratorPath(Iterator* self)
{
    if (!self->active)
        return "invalid";
    char* path = self->path;
    path[0] = 0;
    for (int i = 0; i <= self->depth; ++i)
    {
        const auto& frame = self->stack[i];
        const auto& field = frame.definition->fields[frame.field];
        AppendPath(path, FieldName(self, frame, field));
        if (i != self->depth)
            AppendPath(path, ".");
    }
    return path;
}
