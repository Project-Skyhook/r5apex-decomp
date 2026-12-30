// @decomp-ltcg
#include "tier0/platform.h"
#include <stddef.h>
#include <string.h>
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
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, value, static_cast<int>(end - value));
}

extern "C" int g_ProcessID_14B3776FC;
extern "C" bool JsonWriter_Int64(Writer*, s64);
extern "C" void JsonString_1401F5CC0(Writer*, const char*, int);
extern "C" void Grow_1401F33A0(Stack*);

struct Activity
{
    const char* state;
    const char* details;
    s64 start, end;
    const char* largeImage;
    const char* largeText;
    const char* smallImage;
    const char* smallText;
    const char* partyId;
    int partySize, partyMax;
    const char* match;
    const char* join;
    const char* spectate;
    bool instance;
};

static FORCEINLINE bool Present(const char* text)
{
    return text && *text;
}

static FORCEINLINE void Key(Writer& writer, const char* key, int size)
{
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, key, size);
}

static FORCEINLINE void StringField(Writer& writer, const char* name, int length, const char* value)
{
    if (Present(value))
    {
        Key(writer, name, length);
        WriteStringValue(writer, value);
    }
}

static FORCEINLINE void SimpleString(Writer& writer, const char* value)
{
    const char* end = value;
    while (*end)
        ++end;
    JsonString_1401F5CC0(&writer, value, int(end - value));
}

static FORCEINLINE void EndObject(Writer& writer)
{
    --writer.stack.top;
    writer.out->put('}');
}
}

// @decomp va=0x1401f3d90 symbol=WriteJsonActivity_1401F3D90 status=cleaned name=WriteJsonActivity subsys=engine_core linkage=internal
static DECOMP_NOINLINE ptrdiff_t WriteJsonActivity_1401F3D90(char* buffer, size_t, int nonce, int, const Activity* activity)
{
    int pid = g_ProcessID_14B3776FC;
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
    } frame{{&frame.stream, {&frame.arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
            {buffer, buffer + 0x4000, buffer}, {}};
    auto& writer = frame.writer;
    JsonWriter_StartObject(&writer);
    WriteRequestNonce_1401F3C30(&writer, nonce);
    Key(writer, "cmd", 3);
    const char* command = "SET_ACTIVITY";
    const char* end = command;
    do
    {
        ++end;
    } while (*end);
    Key(writer, command, int(end - command));
    JsonString_1401F5CC0(&writer, "args", 4);
    JsonWriter_StartObject(&writer);
    Key(writer, "pid", 3);
    JsonWriter_Int32(&writer, pid);
    if (activity)
    {
        JsonString_1401F5CC0(&writer, "activity", 8);
        JsonWriter_StartObject(&writer);
        StringField(writer, "state", 5, activity->state);
        StringField(writer, "details", 7, activity->details);
        if (activity->start || activity->end)
        {
            JsonString_1401F5CC0(&writer, "timestamps", 10);
            JsonWriter_StartObject(&writer);
            if (activity->start)
            {
                Key(writer, "start", 5);
                JsonWriter_Int64(&writer, activity->start);
            }
            if (activity->end)
            {
                Key(writer, "end", 3);
                JsonWriter_Int64(&writer, activity->end);
            }
            EndObject(writer);
        }
        if (Present(activity->largeImage) || Present(activity->largeText) ||
            Present(activity->smallImage) || Present(activity->smallText))
        {
            JsonString_1401F5CC0(&writer, "assets", 6);
            JsonWriter_StartObject(&writer);
            StringField(writer, "large_image", 11, activity->largeImage);
            StringField(writer, "large_text", 10, activity->largeText);
            StringField(writer, "small_image", 11, activity->smallImage);
            StringField(writer, "small_text", 10, activity->smallText);
            EndObject(writer);
        }
        if (Present(activity->partyId) || activity->partySize || activity->partyMax)
        {
            JsonString_1401F5CC0(&writer, "party", 5);
            JsonWriter_StartObject(&writer);
            StringField(writer, "id", 2, activity->partyId);
            if (activity->partySize && activity->partyMax)
            {
                JsonString_1401F5CC0(&writer, "size", 4);
                writer.prefix();
                Stack& stack = writer.stack;
                if (stack.top + 1 > stack.end)
                    Grow_1401F33A0(&stack);
                Level* level = stack.top++;
                level->count = 0;
                level->array = true;
                writer.out->put('[');
                JsonWriter_Int32(&writer, activity->partySize);
                JsonWriter_Int32(&writer, activity->partyMax);
                --stack.top;
                writer.out->put(']');
            }
            EndObject(writer);
        }
        if (Present(activity->match) || Present(activity->join) || Present(activity->spectate))
        {
            JsonString_1401F5CC0(&writer, "secrets", 7);
            JsonWriter_StartObject(&writer);
            const char* match = activity->match;
            if (Present(match))
            {
                Key(writer, "match", 5);
                SimpleString(writer, match);
            }
            const char* join = activity->join;
            if (Present(join))
            {
                JsonString_1401F5CC0(&writer, "join", 4);
                SimpleString(writer, join);
            }
            const char* spectate = activity->spectate;
            if (Present(spectate))
            {
                JsonString_1401F5CC0(&writer, "spectate", 8);
                SimpleString(writer, spectate);
            }
            EndObject(writer);
        }
        const char* key = "instance";
        const char* last = key;
        do
        {
            ++last;
        } while (*last);
        JsonString_1401F5CC0(&writer, key, int(last - key));
        bool instance = activity->instance;
        writer.prefix<true>();
        if (instance)
        {
            writer.out->put('t');
            writer.out->put('r');
            writer.out->put('u');
            writer.out->put('e');
        }
        else
        {
            writer.out->put('f');
            writer.out->put('a');
            writer.out->put('l');
            writer.out->put('s');
            writer.out->put('e');
        }
        EndObject(writer);
    }
    EndObject(writer);
    EndObject(writer);
    const ptrdiff_t length = frame.stream.cursor - frame.stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}

extern "C"
{
    extern u8 g_ActivityMutex_15FA45C80[];
    extern int g_EventNonce_141716E18;
    extern char g_ActivityPayload_14B377748[0x4000];
    extern ptrdiff_t g_ActivityLength_14B377740;
    int Mtx_Lock_141159080(void*);
    int Mtx_Unlock_1411590E0(void*);
    void Mtx_Throw_141158BA8(int);
}

// @decomp va=0x1401f0b20 symbol=QueueActivity_1401F0B20 status=cleaned name=QueueActivity subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueActivity_1401F0B20(const Activity* activity)
{
    int error = Mtx_Lock_141159080(g_ActivityMutex_15FA45C80);
    if (error)
        Mtx_Throw_141158BA8(error);

    int nonce = g_EventNonce_141716E18++;
    g_ActivityLength_14B377740 = WriteJsonActivity_1401F3D90(
        g_ActivityPayload_14B377748, sizeof(g_ActivityPayload_14B377748), nonce, 0, activity);

    error = Mtx_Unlock_1411590E0(g_ActivityMutex_15FA45C80);
    if (error)
        Mtx_Throw_141158BA8(error);
}

// Format an activity into a caller-provided 16 KiB buffer.
extern "C" __declspec(dllexport) ptrdiff_t FormatActivity(char* buffer, int nonce, const Activity* activity)
{
    return WriteJsonActivity_1401F3D90(buffer, 0x4000, nonce, 0, activity);
}
