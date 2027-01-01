#include "tier0/pointer_bits.h"
#include "tier1/stricmp.h"
#include <intrin.h>
#include <stddef.h>
#include <string.h>
namespace
{
struct Value
{
    const char* key;
    unsigned type;
    union { s64 number; double real; const Value* children; const char* text; };
    const Value* next;
};
extern "C" int Compare_1411BE9F4(const char*, const char*);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE const Value* Find(const Value* entry, const char* key)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
            return (const Value*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)entry));
        entry = entry->next;
    }
    return nullptr;
}

static FORCEINLINE bool ReadInt(const Value* values, const char* key, int* out)
{
    const Value* v = values;
    while (v)
    {
        if (!Compare_1411BE9F4(v->key, key))
        {
            v = PointerOps::ThroughCarry(v);
            break;
        }
        v = v->next;
    }
    if (v && (v->type == 32 || v->type == 64))
    {
        *out = static_cast<int>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

template<typename Result = bool, size_t N>
static FORCEINLINE Result ReadText(const Value* values, const char* key, char (&out)[N])
{
    const Value* v = Find(values, key);
    if (v && v->type == 2)
    {
        Strncpy_1411BD6D0(out, v->text, N);
        out[N - 1] = 0;
        return true;
    }
    memset(out, 0, N);
    return false;
}

extern "C" const char* g_Names_1412FF740[8];
extern "C" const char* g_MessageTypes_141301180[3];
extern "C" u64 ParseNumber_14047C4B0(const char*);

struct InboxMessage
{
    u64 id;
    int type;
    char date[32];
    byte hardware;
    bool deletable, reportable;
    u64 senderId;
    char sender[36], senderName[24];
    int communityId;
    char communityName[64], text[2048], actionLabel[64], actionURL[1024];
};
static_assert(offsetof(InboxMessage, actionURL) == 0x8f8, "Message action layout");

static FORCEINLINE bool ReadFlag(const Value* values, const char* name, bool& flag)
{
    const Value* x = values;
    while (x)
    {
        if (!Compare_1411BE9F4(x->key, name))
        {
            x = PointerOps::ThroughCarry(x);
            if (!x || x->type != 32)
                return false;
            flag = x->number > 0;
            return true;
        }
        x = x->next;
    }
    return false;
}

// @decomp va=0x14031dbf0 symbol=ReadInboxMessage_14031DBF0 status=cleaned name=ReadInboxMessage subsys=network
extern "C" bool ReadInboxMessage_14031DBF0(InboxMessage* msg, const Value* values)
{
    char type[16], hardware[16];
    const Value* entries = PointerOps::ThroughCarry(values);
    values = PointerOps::ThroughCarry(values);
    u8 valid = ReadText(entries, "type", type);
    valid &= ReadText<int>(values, "date", msg->date);
    valid &= ReadText(values, "senderHardware", hardware);
    valid &= ReadText(values, "sender", msg->sender);
    valid &= ReadText(values, "senderName", msg->senderName);
    valid &= ReadText<int>(values, "communityName", msg->communityName);
    valid &= ReadText(values, "text", msg->text);
    valid &= ReadText<int>(values, "actionLabel", msg->actionLabel);
    valid &= ReadText(values, "actionURL", msg->actionURL);
    const auto hasId = ReadInt(values, "communityId", &msg->communityId);
    valid = hasId & valid;

    msg->senderId = ParseNumber_14047C4B0(msg->sender);
    byte platform;
    for (unsigned index = 0; index < 8; ++index)
    {
        if (!V_stricmp_Unrolled(g_Names_1412FF740[index], hardware))
        {
            platform = static_cast<byte>(index);
            goto found;
        }
    }
    _ReadWriteBarrier();
    platform = 8;
found:
    msg->hardware = platform;
    valid = platform == 8 ? false : valid;
    int index = 0;
    for (const char** it = g_MessageTypes_141301180; s64(it) < s64(g_MessageTypes_141301180 + 3); ++index, ++it)
        if (!V_stricmp_Unrolled(*it, type))
            goto tagged;
    _ReadWriteBarrier();
    index = 3;
tagged:
    msg->type = index;
    valid = index == 3 ? false : valid;
    valid &= ReadFlag(values, "deletable", msg->deletable);
    return ReadFlag(values, "reportable", msg->reportable) && valid;
}
}
