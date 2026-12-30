// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "message_checked_bits.h"

namespace
{
using namespace NetMessageWriter;

extern "C" bool WriteString_14046DE30(Writer*, const char*);

struct Definition
{
    byte header[8];
    int type;
};

struct Field
{
    Definition* definition;
    size_t offset;
    byte reserved[16];
};

extern "C" Field g_Fields_1635172E8[];
extern "C" size_t g_FieldCount_1635942E8;

struct Baseline
{
    byte header[32];
    const byte* data;
    int version;
};

}

// @decomp va=0x140355880 symbol=WriteBaseline_140355880 status=cleaned name=SVC_PersistenceBaseline::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool WriteBaseline_140355880(Baseline* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->version, 16);
    const byte* data = msg->data;
    for (size_t i = 0; i < g_FieldCount_1635942E8; ++i)
    {
        const Field& field = g_Fields_1635172E8[i];
        switch (field.definition->type)
        {
        case 0:
            WriteFlag(writer, data[field.offset]);
            break;
        case 1:
            WriteSigned_14046D090(writer, *reinterpret_cast<const int*>(data + field.offset), 32);
            break;
        case 2:
        {
            float number = *reinterpret_cast<const float*>(data + field.offset);
            WriteBits_14046D130(writer, &number, 32);
            break;
        }
        case 3:
            WriteString_14046DE30(writer, reinterpret_cast<const char*>(data + field.offset));
            break;
        case 4:
            WriteCheckedBits_1401F9620(writer, data[field.offset], 8);
            break;
        default:
            return false;
        }
    }
    return true;
}
