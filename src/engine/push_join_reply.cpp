// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Stream
{
    char* begin;
    char* end;
    char* cursor;

    FORCEINLINE void put(char c)
    {
        if (cursor < end)
        {
            *cursor = c;
            ++cursor;
        }
    }
};
struct Level
{
    u64 count;
    bool array;
};
struct Stack
{
    void* allocator;
    void* owner;
    Level* begin;
    Level* top;
    Level* end;
};
struct Writer
{
    Stream* out;
    Stack stack;
    u64 reserved;
    int precision;
    bool root;

    FORCEINLINE void prefix()
    {
        if (stack.top != stack.begin)
        {
            Level* level = stack.top - 1;
            if (level->count)
            {
                if (level->array)
                    out->put(',');
                else
                    out->put((level->count & 1) == 0 ? ',' : ':');
            }
            ++level->count;
        }
        else
            root = true;
    }
};

struct Arena
{
    byte* begin;
    byte* end;
    byte memory[2048];
    Arena() : begin(memory), end(memory + sizeof(memory)) {}
};

extern "C" bool JsonWriter_StartObject(Writer*);
extern "C" void WriteRequestNonce_1401F3C30(Writer*, int);
extern "C" bool JsonWriter_Int32(Writer*, int);
extern "C" void WriteJsonString_1401F5D50(Writer*, const char*, int);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

static FORCEINLINE void WriteStringValue(Writer& writer, const char* value)
{
    const char* end = value;
    while (*end)
        ++end;
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, value, static_cast<int>(end - value));
}
}

static DECOMP_NOINLINE ptrdiff_t WriteJsonJoinReply_1401F5690(char* buffer, size_t, const char* user, bool, int nonce)
{
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
        Context(char* data)
            : writer{&stream, {&arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
              stream{data, data + 0x4000, data}
        {}
    } frame(buffer);
    auto& writer = frame.writer;
    auto& stream = frame.stream;
    JsonWriter_StartObject(&writer);

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "cmd", 3);
    const char* command = "CLOSE_ACTIVITY_JOIN_REQUEST";
    const char* commandEnd = command;
    do
    {
        ++commandEnd;
    } while (*commandEnd);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, command, int(commandEnd - command));

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "args", 4);
    JsonWriter_StartObject(&writer);

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "user_id", 7);
    WriteStringValue(writer, user);

    --writer.stack.top;
    writer.out->put('}');
    WriteRequestNonce_1401F3C30(&writer, nonce);
    --writer.stack.top;
    writer.out->put('}');

    const ptrdiff_t length = stream.cursor - stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}

struct LogState18
{
    u8 pad00[0x08];
    s32 mode; // +0x08
};

struct LogRingEntry18
{
    ptrdiff_t length;     // +0x00
    char data[0x4000]; // +0x08
}; // size 0x4008

extern "C" LogState18* g_pLogState_14B377700;        // 0x14b377700
extern "C" volatile long g_LogRingCount_15FA65D48;   // 0x15fa65d48
extern "C" volatile long g_LogRingHead_15FA65D40;    // 0x15fa65d40
extern "C" LogRingEntry18 g_LogRing_15FA45D00[8];    // 0x15fa45d00
extern "C" u32 g_LogNextId_141716E18;                // 0x141716e18
// @decomp va=0x1402da0c0 symbol=LogRing_Push status=cleaned name=LogRing_Push subsys=network
extern "C" DECOMP_NOINLINE void LogRing_Push(const char* const* pArg)
{
    LogState18* st = g_pLogState_14B377700;
    const char* arg = *pArg;
    if (!st || st->mode != 3)
        return;
    if ((u32)g_LogRingCount_15FA65D48 >= 8)
        return;

    long idx = _InterlockedExchangeAdd(&g_LogRingHead_15FA65D40, 1);
    LogRingEntry18* slot = &g_LogRing_15FA45D00[idx & 7];
    if (slot)
    {
        u32 id = g_LogNextId_141716E18;
        g_LogNextId_141716E18 = id + 1;
        slot->length = WriteJsonJoinReply_1401F5690(slot->data, sizeof(slot->data), arg, false, id);
        _InterlockedExchangeAdd(&g_LogRingCount_15FA65D48, 1);
    }
}
