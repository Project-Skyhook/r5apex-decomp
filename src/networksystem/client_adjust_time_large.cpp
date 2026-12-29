// Source Engine networksystem: adjusts client clock/interpolation time during snapshot processing.
#include "tier0/platform.h"
#include <string.h>

namespace ClientTime
{
struct Property
{
    int type;
    int offset;
    int indirect;
    byte pad[8];
    int flags;
    byte reserved[32];
    Property* element;
    byte pad2[24];
    int stride;
    int count;
};

struct RecvTable;
struct Decoder
{
    byte pad[0x4080];
    Property** props;
    byte pad1[0x18];
    RecvTable** tables;
    byte pad2[0x18];
    int* timeFields;
    byte pad3[16];
    int count;
};

struct RecvTable
{
    int index;
    byte pad[0x4bc];
    Decoder* decoder;
    const char* name;
};

struct Binding
{
    bool active;
    byte* address;
    RecvTable* table;
};

struct ClientClass
{
    byte pad[24];
    RecvTable* table;
};

struct Entity;
struct EntityMethods
{
    void* pad[3];
    ClientClass* (*GetClass)(Entity*);
    void* pad1[12];
    byte** (*GetBuffers)(Entity*);
    void* pad2[2];
    byte* (*GetBase)(Entity*);
};

struct Entity
{
    EntityMethods* methods;
};

struct EntityList;
struct ListMethods
{
    void* reserved;
    Entity* (*Get)(EntityList*, unsigned);
    void* pad[6];
    unsigned (*HighestIndex)(EntityList*);
};

struct EntityList
{
    ListMethods* methods;
};

struct Setting
{
    byte pad[0x6c];
    unsigned value;
};

extern "C" EntityList* g_Entities_14B37BCA8;
extern "C" Setting* g_BatchSize_141840278;
extern "C" float g_TimeDelta_14BFCBA90;
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Warning_14022FAB0(const char*, ...);
extern "C" void BindChildTables_140214170(Binding*, int, RecvTable*, byte*);

static FORCEINLINE void Adjust(byte* address, float delta)
{
    auto& value = *reinterpret_cast<float*>(address);
    if (value > 0)
        value += delta;
}
}
using namespace ClientTime;

// @decomp va=0x1402d6d00 symbol=CL_AdjustTime_1402D6D00 status=cleaned name=CL_AdjustTime subsys=network
extern "C" DECOMP_NOINLINE void CL_AdjustTime_1402D6D00(size_t start)
{
    size_t limit = unsigned(start) + g_BatchSize_141840278->value;
    unsigned end = g_Entities_14B37BCA8->methods->HighestIndex(g_Entities_14B37BCA8) + 1;
    end = end < limit ? end : limit;
    for (unsigned i = start; i < end; ++i)
    {
        float delta = g_TimeDelta_14BFCBA90;
        auto* entity = g_Entities_14B37BCA8->methods->Get(g_Entities_14B37BCA8, i);
        if (!entity)
            continue;
        auto* networkable = g_Entities_14B37BCA8->methods->Get(g_Entities_14B37BCA8, i);
        RecvTable* table = networkable ? networkable->methods->GetClass(networkable)->table : nullptr;
        if (!table)
        {
            Warning_14022FAB0("CL_AdjustTime: invalid recv table for ent %d.\n", i);
            continue;
        }

        Decoder* decoder = table->decoder;
        if (!decoder)
            Error_140464C60("RecvTable_Decode: table '%s' missing a decoder.", table->name);
        byte* base = entity->methods->GetBase(entity);
        Binding bindings[318];
        memset(bindings, 0, sizeof(bindings));
        BindChildTables_140214170(bindings, i, table, base);
        s64 count = decoder->count;
        for (s64 j = 0; j < count; ++j)
        {
            int index = decoder->timeFields[j];
            Property* prop = decoder->props[index];
            RecvTable* owner = decoder->tables[index];
            if (prop->type == 5)
            {
                byte* data = bindings[owner->index].address + prop->element->offset + prop->offset;
                int stride = prop->stride;
                int length = prop->count;
                for (int n = 0; n < length; ++n)
                {
                    Adjust(data, delta);
                    data += stride;
                }
            }
            else if (prop->flags & 0x10)
            {
                for (int n = 0; n <= 1; ++n)
                {
                    byte** buffers = entity->methods->GetBuffers(entity);
                    byte* data;
                    switch (n)
                    {
                    case 0: data = buffers[1]; break;
                    case 1: data = buffers[2]; break;
                    case 2: data = buffers[0]; break;
                    default: data = nullptr; break;
                    }
                    if (prop->indirect)
                        data = *reinterpret_cast<byte**>(data + prop->indirect);
                    Adjust(data + prop->offset, delta);
                }
            }
            else
                Adjust(bindings[owner->index].address + prop->offset, delta);
        }
    }
}
