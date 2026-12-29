#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct SendProp
{
    int type;
    byte pad[20];
    SendProp* element;
    byte reserved[8];
    int count;
};
struct RecvProp { int type; };
struct Decoder
{
    byte pad[24];
    SendProp** send;
    byte reserved[0x4060];
    RecvProp** props;
    byte unused[16];
    int count;
};
struct RecvTable
{
    byte pad[0x4c0];
    Decoder* decoder;
    const char* name;
};
struct ClientClass
{
    byte pad[24];
    RecvTable* table;
};
struct Entry { ClientClass* type; byte pad[24]; };
struct IndexMap
{
    u16 offsets[0x445c0 / 2];
    int used;
    int pad;
    u16* classes[512];
};
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Error_140464C60(const char*, ...);
extern "C" Entry* g_Classes_14180A3C0;
extern "C" int g_Count_14180A3C8;
extern "C" IndexMap g_IndexMap_1670AE790;
static_assert(sizeof(IndexMap) == 0x455c8, "Index map size");

static FORCEINLINE int FieldSize(int type)
{
    switch (type)
    {
    case 0: case 1: case 5: case 8: case 9: return 4;
    case 3: case 7: return 8;
    case 2: return 12;
    case 6: return 16;
    case 4: return 62;
    case 10: return 0;
    default: return 0;
    }
}
}

// @decomp va=0x1402da1c0 symbol=BuildFieldOffsets_1402DA1C0 status=cleaned name=BuildFieldOffsets subsys=network
extern "C" DECOMP_NOINLINE void BuildFieldOffsets_1402DA1C0()
{
    Clear_14119FFD0(&g_IndexMap_1670AE790, 0, sizeof(g_IndexMap_1670AE790));
    for (int i = 0; i < g_Count_14180A3C8; ++i)
    {
        ClientClass* cls = g_Classes_14180A3C0 ? g_Classes_14180A3C0[i].type : nullptr;
        RecvTable* table = cls->table;
        Decoder* decoder = table->decoder;
        if (!decoder)
            Error_140464C60("RecvTable_Decode: table '%s' missing a decoder.", table->name);
        int count = decoder->count;
        int offset = 0;
        u16* fields = g_IndexMap_1670AE790.offsets + g_IndexMap_1670AE790.used;
        g_IndexMap_1670AE790.classes[i] = fields;
        for (int j = 0; j < count; ++j)
        {
            int type = decoder->props[j]->type;
            int size = FieldSize(type);
            fields[j] = u16(offset / 4);
            offset += size + (4 - size % 4) % 4;
            if (type == 5)
            {
                SendProp* prop = decoder->send[j];
                int elements = prop->count;
                _ReadWriteBarrier();
                int elementType = prop->element->type;
                for (int k = 0; k < elements; ++k)
                    offset += FieldSize(elementType);
            }
        }
        g_IndexMap_1670AE790.used += offset;
    }
}
