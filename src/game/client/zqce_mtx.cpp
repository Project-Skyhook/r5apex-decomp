// @decomp-ltcg
// Squirrel bindings writing MTX open-pack and craft-item user messages into reliable buffers.
#include <intrin.h>
#include "tier0/platform.h"
namespace ClientMtx
{
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
struct Message
{
    struct Methods
    {
        void* slots[5];
        bool (*Write)(Message*, Writer*);
        bool (*Reliable)(Message*);
        void* unused;
        int (*Type)(Message*);
        int (*Group)(Message*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    byte pad[16];
    void* buffer;
    bool overflow;
    s64 limit;
    s64 length;
    byte reserved[32];
    Writer writer;
};
struct Channel
{
    byte pad[32];
    void* lock;
    Writer reliable;
    byte other[24];
    Writer unreliable;
    byte reserved[0x1a30];
    int type;
};
extern "C" Channel* g_Channel_14180A0F0;
extern "C" Message::Methods g_MessageMethods_14133C5A0;
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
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
    writer->pos += bits;
}
extern "C" void WriteBits_14046D130(Writer*, const void*, s64);
extern "C" void Error_140464C60(const char*, ...);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

struct ScriptValue
{
    int type;
    int reserved;
    union { float number; int integer; };
    int unused;
};
struct VM
{
    byte pad[0x58];
    ScriptValue* stack;
};
extern "C" byte g_State_1607351B0;
extern "C" void Report_140787BF0(int, int, int);
extern "C" bool GetItem_1408CACE0(VM*, int, u16*);
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140788490 symbol=MTX_OpenPack_140788490 status=cleaned name=MTX_OpenPack subsys=client_entities
extern "C" DECOMP_NOINLINE int MTX_OpenPack_140788490(VM* vm)
{
    VM** slot = &vm;
    ScriptValue& value = vm->stack[1];
    if (value.type & 0x4000000)
    {
        int query = value.type == 0x5000004 ? static_cast<int>(value.number) : value.integer;
        if (g_State_1607351B0 != 3)
        {
            Report_140787BF0(query, 17, 4);
            return 0;
        }
        g_State_1607351B0 = 2;
        u16 item = 0;
        if (!GetItem_1408CACE0(*slot, 3, &item))
            return -1;
        item = *static_cast<volatile u16*>(&item);
        int id = query;
        Message msg;
        byte storage[8];
        msg.group = 0;
        msg.channel = nullptr;
        msg.methods = &g_MessageMethods_14133C5A0;
        msg.overflow = false;
        msg.buffer = nullptr;
        msg.limit = -1;
        msg.length = 0;
        Writer& out = msg.writer;
        out.overflow = false;
        out.assertOverflow = true;
        out.name = nullptr;
        msg.reliable = true;
        out.data = (unsigned*)storage;
        out.bytes = sizeof(storage);
        out.bits = sizeof(storage) * 8;
        out.pos = 0;
        WriteCheckedBits_1401F9620(&out, 4, 8);
        WriteBits_14046D130(&out, &id, 32);
        WriteBits_14046D130(&out, &item, 16);
        if (out.overflow)
            Error_140464C60("%s() overflowed on buf[%d].\n", "MTX_SendUserMsg_OpenPack", out.bytes);
        Channel* channel = g_Channel_14180A0F0;
        if (channel->type)
        {
            msg.methods->Reliable(&msg);
            Writer* writer = &channel->reliable;
            if (writer == &channel->unreliable && ((writer->bits - writer->pos) & ~7) < 2048)
                return 0;
            AcquireSRWLockExclusive(&channel->lock);
            msg.methods->Group(&msg);
            writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)writer)));
            WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
            if (!writer->overflow)
                msg.methods->Write(&msg, writer);
            channel = reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)channel)));
            ReleaseSRWLockExclusive(&channel->lock);
        }
        return 0;
    }
    ScriptError_1408DDB70("%s parameter #%d is invalid", "MTX_GetQueryScriptId", 1);
    return -1;
}

// @decomp va=0x140787c70 symbol=MTX_CraftItem_140787C70 status=cleaned name=MTX_CraftItem subsys=client_entities
extern "C" DECOMP_NOINLINE int MTX_CraftItem_140787C70(VM* vm)
{
    VM** slot = &vm;
    ScriptValue& value = vm->stack[1];
    if (value.type & 0x4000000)
    {
        int query = value.type == 0x5000004 ? static_cast<int>(value.number) : value.integer;
        if (g_State_1607351B0 != 3)
        {
            Report_140787BF0(query, 1, 4);
            return 0;
        }
        g_State_1607351B0 = 2;
        u16 item = 0;
        if (!GetItem_1408CACE0(*slot, 3, &item))
            return -1;
        item = *static_cast<volatile u16*>(&item);
        int id = query;
        Message msg;
        byte storage[8];
        msg.group = 0;
        msg.channel = nullptr;
        msg.methods = &g_MessageMethods_14133C5A0;
        msg.overflow = false;
        msg.buffer = nullptr;
        msg.limit = -1;
        msg.length = 0;
        Writer& out = msg.writer;
        out.overflow = false;
        out.assertOverflow = true;
        out.name = nullptr;
        msg.reliable = true;
        out.data = (unsigned*)storage;
        out.bytes = sizeof(storage);
        out.bits = sizeof(storage) * 8;
        out.pos = 0;
        WriteCheckedBits_1401F9620(&out, 1, 8);
        WriteBits_14046D130(&out, &id, 32);
        WriteBits_14046D130(&out, &item, 16);
        if (out.overflow)
            Error_140464C60("%s() overflowed on buf[%d].\n", "MTX_SendUserMsg_CraftItem", out.bytes);
        Channel* channel = g_Channel_14180A0F0;
        if (channel->type)
        {
            msg.methods->Reliable(&msg);
            Writer* writer = &channel->reliable;
            if (writer == &channel->unreliable && ((writer->bits - writer->pos) & ~7) < 2048)
                return 0;
            AcquireSRWLockExclusive(&channel->lock);
            msg.methods->Group(&msg);
            writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)writer)));
            WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
            if (!writer->overflow)
                msg.methods->Write(&msg, writer);
            channel = reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)channel)));
            ReleaseSRWLockExclusive(&channel->lock);
        }
        return 0;
    }
    ScriptError_1408DDB70("%s parameter #%d is invalid", "MTX_GetQueryScriptId", 1);
    return -1;
}

}
