// Network: WriteToBuffer serializers for fixed-width CLC_ and SVC_ message blocks.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}

extern "C" void WriteSigned_14046D090(Writer*, int, int);

extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);

struct Block
{
    byte header[32];
    int type, length;
    byte reserved[64];
    void* data;
    int capacity, bits, position;
};

struct Sounds
{
    byte header[36];
    int length, count;
    byte reserved[68];
    void* data;
    int capacity, bits, position;
};

struct Token
{
    byte header[32];
    void* data;
    byte storage[1024];
    u32 size;
};

struct Checksum
{
    byte header[32];
    u64 value;
    char name[1];
};

template<typename T>
struct Value
{
    byte header[32];
    T value;
};
}

// @decomp va=0x1403522f0 symbol=CLC_LoadingProgress_Write_3522F0 status=cleaned name=CLC_LoadingProgress::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_LoadingProgress_Write_3522F0(Value<int>* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->value, 8);
    return !writer->overflow;
}

// @decomp va=0x140353c00 symbol=CLC_GamepadMsg_Write_353C00 status=cleaned name=CLC_GamepadMsg::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_GamepadMsg_Write_353C00(Value<byte>* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->value, 8);
    return !writer->overflow;
}

// @decomp va=0x1403562d0 symbol=SVC_PersistenceNotifySaved_Write_3562D0 status=cleaned name=SVC_PersistenceNotifySaved::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PersistenceNotifySaved_Write_3562D0(Value<int>* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->value, 16);
    return true;
}

// @decomp va=0x140353910 symbol=SVC_DatatableChecksum_Write_353910 status=cleaned name=SVC_DatatableChecksum::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_DatatableChecksum_Write_353910(Checksum* msg, Writer* writer)
{
    u64 value = msg->value;
    const volatile u32* words = reinterpret_cast<const u32*>(&value);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(value), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
    return WriteString_14046DE30(writer, msg->name);
}

// @decomp va=0x1403551c0 symbol=SVC_UseCachedPersistenceDefFile_Write_3551C0 status=cleaned name=SVC_UseCachedPersistenceDefFile::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_UseCachedPersistenceDefFile_Write_3551C0(Value<u64>* msg, Writer* writer)
{
    u64 value = msg->value;
    const volatile u32* words = reinterpret_cast<const u32*>(&value);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(value), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
    return true;
}

// @decomp va=0x1403524e0 symbol=CLC_PersistenceClientToken_Write_3524E0 status=cleaned name=CLC_PersistenceClientToken::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_PersistenceClientToken_Write_3524E0(Token* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->size, 16);
    WriteBits_14046D130(writer, msg->data, size_t(msg->size) * 8);
    return !writer->overflow;
}

// @decomp va=0x140358810 symbol=SVC_UserMessage_Write_358810 status=cleaned name=SVC_UserMessage::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_UserMessage_Write_358810(Block* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteCheckedBits_1401F9620(writer, msg->type, 8);
    WriteCheckedBits_1401F9620(writer, msg->length, 12);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}

// @decomp va=0x14035a280 symbol=SVC_Sounds_Write_35A280 status=cleaned name=SVC_Sounds::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_Sounds_Write_35A280(Sounds* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteSigned_14046D090(writer, msg->count, 32);
    WriteCheckedBits_1401F9620(writer, msg->length, 8);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}
