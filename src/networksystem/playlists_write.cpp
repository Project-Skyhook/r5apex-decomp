#include "message_bit_writer.h"

namespace
{
using namespace NetMessageWriter;

struct Message
{
    byte header[32];
    byte flag;
    byte data[512000];
    int size;
};
}

// @decomp va=0x140358cf0 symbol=SVC_Playlists_WriteToBuffer status=cleaned subsys=network
extern "C" DECOMP_NOINLINE bool SVC_Playlists_WriteToBuffer(Message* msg, Writer* writer)
{
    WriteFlag(writer, msg->flag);
    WriteSigned_14046D090(writer, msg->size, 32);
    WriteBits_14046D130(writer, msg->data, size_t(msg->size) * 8);
    return !writer->overflow;
}
