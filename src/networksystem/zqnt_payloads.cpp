// Network: WriteToBuffer serializers for voice, move, persistence def, and convar messages.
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


struct Voice
{
    byte header[32];
    int length;
    byte reserved[68];
    const void* data;
    int capacity, bits, position;
    byte padding[12];
    union
    {
        u64 id;
        struct
        {
            byte flagA, flagB;
            u16 reserved;
            unsigned channel;
        } options;
    };
    unsigned mode;
};

struct Move
{
    byte header[32];
    int backupCommands, newCommands, length;
    byte reserved[68];
    const void* data;
    int capacity, bits, position;
};

struct Definition
{
    byte header[32];
    u64 id;
    const void* data;
    size_t size;
};

struct ConVarPair
{
    char name[260], value[260];
};

struct ConVars
{
    byte header[32];
    ConVarPair* entries;
    byte reserved[16];
    int count;
};

static FORCEINLINE void WriteId(Writer* writer, u64 id)
{
    const volatile u32* words = reinterpret_cast<const u32*>(&id);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(id), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
}
}

// @decomp va=0x140351120 symbol=ClientVoice_Write_140351120 status=cleaned name=CLC_VoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClientVoice_Write_140351120(Voice* msg, Writer* writer)
{
    msg->length = msg->position;
    size_t bytes = msg->length / 8;
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(bytes), 16);
    WriteId(writer, msg->id);
    return WriteBits_14046D130(writer, msg->data, bytes * 8);
}

// @decomp va=0x140351360 symbol=ClientDurangoVoice_Write_140351360 status=cleaned name=CLC_DurangoVoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClientDurangoVoice_Write_140351360(Voice* msg, Writer* writer)
{
    msg->length = msg->position;
    size_t bytes = msg->length / 8;
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(bytes), 16);
    WriteBits_14046D130(writer, &msg->mode, 2);
    WriteBits_14046D130(writer, &msg->options.flagA, 1);
    WriteBits_14046D130(writer, &msg->options.flagB, 1);
    WriteBits_14046D130(writer, &msg->options.channel, 7);
    return WriteBits_14046D130(writer, msg->data, bytes * 8);
}

// @decomp va=0x1403519d0 symbol=ClientMove_Write_1403519D0 status=cleaned name=CLC_Move::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClientMove_Write_1403519D0(Move* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteCheckedBits_1401F9620(writer, msg->newCommands, 4);
    WriteCheckedBits_1401F9620(writer, msg->backupCommands, 3);
    WriteCheckedBits_1401F9620(writer, msg->length, 16);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}

// @decomp va=0x140354f00 symbol=PersistenceDef_Write_140354F00 status=cleaned name=SVC_PersistenceDefFile::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool PersistenceDef_Write_140354F00(Definition* msg, Writer* writer)
{
    WriteId(writer, msg->id);
    WriteSigned_14046D090(writer, static_cast<int>(msg->size), 16);
    WriteBits_14046D130(writer, msg->data, msg->size * 8);
    return true;
}

// @decomp va=0x140358fc0 symbol=ConVars_Write_140358FC0 status=cleaned name=NET_SetConVar::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ConVars_Write_140358FC0(ConVars* msg, Writer* writer)
{
    int count = msg->count;
    WriteCheckedBits_1401F9620(writer, count, 8);
    for (int i = 0; i < count; ++i)
    {
        const auto& pair = msg->entries[i];
        WriteString_14046DE30(writer, pair.name);
        WriteString_14046DE30(writer, pair.value);
    }
    return !writer->overflow;
}
