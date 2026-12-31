#include "networksystem/message_reader.h"

static FORCEINLINE void ReadBuffer(MessageReader* reader, byte* output, int bits)
{
    while ((reinterpret_cast<size_t>(output) & 3) && bits >= 8)
    {
        *output = byte(reader->Read(8));
        ++output;
        bits -= 8;
    }
    while (bits >= 32)
    {
        *reinterpret_cast<u32*>(output) = reader->Read(32);
        output += 4;
        bits -= 32;
    }
    while (bits >= 8)
    {
        *output = byte(reader->Read(8));
        ++output;
        bits -= 8;
    }
    if (bits)
        *output = byte(reader->Read<7>(bits));
}

// @decomp va=0x14047a470 symbol=ReadBits_14047A470 status=cleaned name=CBitRead::ReadBits subsys=engine_core
extern "C" DECOMP_NOINLINE void ReadBits_14047A470(MessageReader* reader, void* output, int bits)
{
    ReadBuffer(reader, static_cast<byte*>(output), bits);
}
