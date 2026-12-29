#include <intrin.h>
#include "tier0/platform.h"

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

    template<bool dynamicValue = false>
    FORCEINLINE void prefix()
    {
        if (stack.top != stack.begin)
        {
            Level* level = stack.top - 1;
            if (level->count)
            {
                if (dynamicValue)
                {
                    auto stream = reinterpret_cast<Stream*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(out))));
                    if (level->array)
                        stream->put(',');
                    else
                        stream->put((level->count & 1) == 0 ? ',' : ':');
                }
                else if (level->array)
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
    while (*reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(end)))))
        ++end;
    writer.prefix<true>();
    WriteJsonString_1401F5D50(&writer, value, static_cast<int>(end - value));
}
}

// @decomp va=0x1401f4e40 symbol=WriteJsonClientVersion_1401F4E40 status=cleaned name=WriteJsonClientVersion subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteJsonClientVersion_1401F4E40(char* buffer, size_t, int, const char* client)
{
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
        Context(char* data)
            : writer{&stream, {&arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
              stream{data, data + 0xfff8, data}
        {}
    } frame(buffer);
    auto& writer = frame.writer;
    auto& stream = frame.stream;
    JsonWriter_StartObject(&writer);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "v", 1);
    JsonWriter_Int32(&writer, 1);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "client_id", 9);
    WriteStringValue(writer, client);

    --writer.stack.top;
    writer.out->put('}');
    const ptrdiff_t length = stream.cursor - stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}

namespace
{
template<bool Subscribe>
static FORCEINLINE ptrdiff_t WriteSubscription(char* buffer, int nonce, const char* event)
{
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
    } frame{{&frame.stream, {&frame.arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
            {buffer, buffer + 0x4000, buffer}, {}};
    auto& writer = frame.writer;
    auto& stream = frame.stream;
    JsonWriter_StartObject(&writer);
    WriteRequestNonce_1401F3C30(&writer, nonce);

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "cmd", 3);
    const char* command = Subscribe ? "SUBSCRIBE" : "UNSUBSCRIBE";
    const char* commandEnd = command;
    do
    {
        ++commandEnd;
    } while (*commandEnd);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, command, int(commandEnd - command));

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "evt", 3);
    WriteStringValue(writer, event);

    --writer.stack.top;
    writer.out->put('}');
    const ptrdiff_t length = stream.cursor - stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}
}

// @decomp va=0x1401f50b0 symbol=WriteEventSubscription_1401F50B0 status=cleaned name=WriteEventSubscription subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteEventSubscription_1401F50B0(char* buffer, size_t, int nonce, const char* event)
{
    return WriteSubscription<true>(buffer, nonce, event);
}

// @decomp va=0x1401f53a0 symbol=WriteEventUnsubscription_1401F53A0 status=cleaned name=WriteEventUnsubscription subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteEventUnsubscription_1401F53A0(char* buffer, size_t, int nonce, const char* event)
{
    return WriteSubscription<false>(buffer, nonce, event);
}

// @decomp va=0x1401f5690 symbol=WriteJsonJoinReply_1401F5690 status=cleaned name=WriteJsonJoinReply subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteJsonJoinReply_1401F5690(char* buffer, size_t, const char* user, bool, int nonce)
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
