#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Field { u8 type, flags; u16 offset; u32 reserved; };
struct Record { u16 first, count; u16 pad[3]; u16 stride; u16 tail[3]; };
struct Definition { byte pad[0x30]; Record* records; Field* fields; };
struct Object { Definition* definition; byte pad[0x58]; byte data[]; };
struct Path { Object* object; u32 base; u16 record, flags; };
using Callback = void (*)(Object*, u32);
}

// @decomp va=0x14071c840 symbol=VisitNestedFields_14071C840 status=cleaned name=VisitNestedFields subsys=client_entities
extern "C" DECOMP_NOINLINE void VisitNestedFields_14071C840(Path* path, unsigned count, Callback callback)
{
    Object* object = path->object;
    Definition* definition = object->definition;
    Record& record = definition->records[path->record];
    for (u32 i = 0; i < record.count; ++i)
    {
        Field& field = definition->fields[record.first + i];
        if (field.type == 11)
        {
            byte* data = object->data + path->base + field.offset;
            for (u32 j = 0; j < count; ++j)
            {
                u32 value;
                memcpy(&value, data + record.stride * j, sizeof(value));
                callback(object, value);
            }
        }
        else if (field.type == 15)
        {
            u32 base = path->base + field.offset;
            Path child;
            child.object = object;
            child.flags = 0;
            for (u32 j = 0; j < count; ++j)
            {
                unsigned offset = base + j * record.stride;
                const byte* childData = object->data + offset;
                child.base = offset + 4;
                memcpy(&child.record, childData, sizeof(child.record));
                u16 childCount;
                memcpy(&childCount, childData + sizeof(u16), sizeof(childCount));
                VisitNestedFields_14071C840(&child, childCount, callback);
            }
        }
    }
}

// @decomp va=0x14071c6d0 symbol=VisitFieldAddresses_14071C6D0 status=cleaned name=VisitFieldAddresses subsys=client_entities
extern "C" DECOMP_NOINLINE void VisitFieldAddresses_14071C6D0(Path* path, unsigned count, void (*callback)(byte*))
{
    Object* object = path->object;
    Definition* definition = object->definition;
    Record& record = definition->records[path->record];
    for (u32 i = 0; i < record.count; ++i)
    {
        Field& field = definition->fields[record.first + i];
        if (field.type == 1 || field.type == 2 || field.type == 12 || field.type == 13)
        {
            byte* data = object->data + path->base + field.offset;
            for (u32 j = 0; j < count; ++j)
                callback(data + record.stride * j);
        }
        else if (field.type == 15)
        {
            u32 base = path->base + field.offset;
            Path child;
            child.object = object;
            child.flags = 0;
            for (u32 j = 0; j < count; ++j)
            {
                unsigned offset = base + j * record.stride;
                const byte* childData = object->data + offset;
                child.base = offset + 4;
                memcpy(&child.record, childData, sizeof(child.record));
                u16 childCount;
                memcpy(&childCount, childData + sizeof(u16), sizeof(childCount));
                VisitFieldAddresses_14071C6D0(&child, childCount, callback);
            }
        }
    }
}
