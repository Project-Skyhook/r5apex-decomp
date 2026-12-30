#include "networksystem/message_reader.h"

extern "C" byte ReadBaseline_140361300(MessageReader*, void*);
struct SVC_PersistenceBaseline
{
    byte pad[32];
    byte reserved[8];
    u32 version;
    byte data[1];
};

// @decomp va=0x1403559c0 symbol=SVC_PersistenceBaseline_Read status=cleaned name=SVC_PersistenceBaseline::Read subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PersistenceBaseline_Read(SVC_PersistenceBaseline* msg, MessageReader* reader)
{
    msg->version = reader->Read(16);
    return ReadBaseline_140361300(reader, msg->data) != 0;
}
