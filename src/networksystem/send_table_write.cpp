// @decomp-flags /d2SSAOptimizer-
#include "message_bit_writer.h"

namespace
{
using namespace NetMessageWriter;

struct Message
{
    byte pad00[0x20];
    byte flag;
    byte pad21[0x3];
    int size;
    byte pad28[0x40];
    byte* data;
    byte pad70[0x8];
    int length;
};
}

// @decomp va=0x14035b140 symbol=SVC_SendTable_WriteToBuffer status=cleaned subsys=network
extern "C" DECOMP_NOINLINE bool SVC_SendTable_WriteToBuffer(Message* msg, Writer* writer)
{
    msg->size = msg->length;
    WriteFlag(writer, msg->flag);
    WriteSigned_14046D090(writer, msg->size, 32);
    WriteBits_14046D130(writer, msg->data, size_t(msg->size));
    return !writer->overflow;
}
