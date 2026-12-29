// Source Engine networksystem: CNetChan stream trace helper (TraceStream).
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>

struct TraceRecord
{
    char description[64];
    int bits;
};

struct NetChannel
{
    byte pad[0x48750];
    int trace, reserved, lastBit;
    void* records[1];
};

struct BitStream
{
    byte pad[16];
    int position;
};

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void AppendTrace_1403167A0(void*, const TraceRecord*);

// @decomp va=0x140306c90 symbol=NetChannel_Trace_140306C90 status=cleaned name=CNetChan::TraceStream subsys=network
extern "C" DECOMP_NOINLINE void NetChannel_Trace_140306C90(NetChannel* channel, BitStream* stream, const char* format, ...)
{
    if (!channel->trace)
        return;

    char text[64];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (count < 0 || count >= 64)
        text[sizeof(text) - 1] = 0;

    TraceRecord record;
    record.bits = 0;
    record.description[0] = 0;
    Strncpy_1411BD6D0(record.description, text, sizeof(record.description));
    record.description[63] = 0;
    record.bits = stream->position - channel->lastBit;
    AppendTrace_1403167A0(channel->records, &record);
    channel->lastBit = stream->position;
}
