#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct BitWriter
{
    void* data;
    int bytes;
    int bits;
    int position;
    bool overflow;
    bool assertOnOverflow;
    const char* debugName;
};

struct TraceChannel
{
    byte reserved[0x48750];
    int trace;
};

struct NetworkStringTable
{
    struct Methods
    {
        void* slot0;
        const char* (*GetName)(NetworkStringTable*);
        int (*GetID)(NetworkStringTable*);
        int (*GetNumStrings)(NetworkStringTable*);
        void* slots4[3];
        bool (*ChangedSince)(NetworkStringTable*, int);
        void* slots8[12];
        int (*WriteUpdate)(NetworkStringTable*, TraceChannel*, BitWriter*, int);
    }* methods;
};

struct StringTableContainer
{
    struct Methods
    {
        void* reserved[4];
        NetworkStringTable* (*GetTable)(StringTableContainer*, int);
    }* methods;
    byte reserved[0x28];
    int count;
};

struct UpdateMessage
{
    struct Methods
    {
        void* reserved0[5];
        bool (*WriteToBuffer)(UpdateMessage*, BitWriter*);
        void* reserved1[2];
        unsigned (*GetType)(UpdateMessage*);
        void (*Prepare)(UpdateMessage*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    void* reserved0;
    int tableID;
    int entries;
    void* reserved1;
    void* inputData;
    bool inputOverflow;
    volatile ptrdiff_t inputLimit;
    ptrdiff_t inputPosition;
    byte reserved2[0x20];
    BitWriter output;
};

static_assert(sizeof(UpdateMessage) == 0x90, "Update message layout");

extern "C" UpdateMessage::Methods g_UpdateMessageMethods_14132B868;
extern "C" void WriteCheckedBits_1401F9620(BitWriter*, unsigned, int);
extern "C" void NetChannel_Trace_140306C90(TraceChannel*, BitWriter*, const char*, ...);
}

// @decomp va=0x14025ec50 symbol=WriteStringTableUpdateMessage_14025EC50 status=cleaned name=CNetworkStringTableContainer__WriteUpdateMessage subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteStringTableUpdateMessage_14025EC50(
    StringTableContainer* container, TraceChannel* channel, int tick, BitWriter* writer)
{
    byte data[0x40000];
    struct
    {
        u64 reserved[2];
        UpdateMessage payload;
    } storage;
    for (int i = 0; i < container->count; ++i)
    {
        NetworkStringTable* table = container->methods->GetTable(container, i);
        if (table && table->methods->ChangedSince(table, tick) && table->methods->GetNumStrings(table))
        {
            UpdateMessage& message = storage.payload;
            message.methods = &g_UpdateMessageMethods_14132B868;
            message.reliable = true;
            _ReadWriteBarrier();
            auto* tableArg = reinterpret_cast<NetworkStringTable*>(
                _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(table))));
            _ReadBarrier();
            message.output.data = data;
            message.group = 0;
            _ReadBarrier();
            message.channel = nullptr;
            message.inputOverflow = false;
            message.inputData = nullptr;
            message.inputLimit = -1;
            message.inputPosition = 0;
            message.output.overflow = false;
            message.output.assertOnOverflow = true;
            message.output.debugName = nullptr;
            message.output.bytes = sizeof(data);
            message.output.bits = sizeof(data) * 8;
            message.output.position = 0;
            message.tableID = tableArg->methods->GetID(tableArg);
            message.entries = table->methods->WriteUpdate(table, channel, &message.output, tick);
            message.methods->Prepare(&message);
            unsigned type = message.methods->GetType(&message);
            WriteCheckedBits_1401F9620(writer, type, 7);
            if (!writer->overflow)
                message.methods->WriteToBuffer(&message, writer);
            if (channel && channel->trace)
                NetChannel_Trace_140306C90(channel, writer, "StringTable %s", table->methods->GetName(table));
        }
    }
}
