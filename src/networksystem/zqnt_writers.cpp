// Network: WriteToBuffer serializers for pickup, signon state, and set-team messages.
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

struct Claim
{
    byte header[32];
    int item, slot, tick, command;
};

struct Grant
{
    byte header[32];
    int item, handle, slot, tick, command;
    float position[3];
};

struct Signon
{
    byte header[32];
    int state, count;
    char name[64], mode[32];
    u64 id;
    char level[1];
};

struct SetTeam
{
    byte header[32];
    int team;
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
extern "C" void WritePosition_14046D870(Writer*, const float*);
extern "C" void WriteString_14046DE30(Writer*, const char*);
}

// @decomp va=0x140352690 symbol=ClaimPickup_Write status=cleaned name=CLC_ClaimClientSidePickup::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClaimPickup_Write(const Claim* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->item, 10);
    WriteCheckedBits_1401F9620(writer, msg->slot, 8);
    WriteSigned_14046D090(writer, msg->tick, 32);
    WriteSigned_14046D090(writer, msg->command, 32);
    return !writer->overflow;
}

// @decomp va=0x1403570d0 symbol=GrantPickup_Write status=cleaned name=SVC_GrantClientSidePickup::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool GrantPickup_Write(const Grant* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->item, 10);
    WriteSigned_14046D090(writer, msg->handle, 32);
    WriteCheckedBits_1401F9620(writer, msg->slot, 8);
    WriteSigned_14046D090(writer, msg->tick, 32);
    WriteSigned_14046D090(writer, msg->command, 32);
    WritePosition_14046D870(writer, msg->position);
    return !writer->overflow;
}

// @decomp va=0x140356770 symbol=SignonState_Write status=cleaned name=NET_SignonState::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SignonState_Write(const Signon* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->state, 8);
    WriteSigned_14046D090(writer, msg->count, 32);
    WriteString_14046DE30(writer, msg->name);
    WriteString_14046DE30(writer, msg->mode);
    u64 id = msg->id;
    const volatile u32* words = reinterpret_cast<const u32*>(&id);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(id), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
    WriteString_14046DE30(writer, msg->level);
    return !writer->overflow;
}

// @decomp va=0x1403556c0 symbol=SetTeam_Write status=cleaned name=SVC_SetTeam::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SetTeam_Write(const SetTeam* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->team, 7);
    return true;
}

