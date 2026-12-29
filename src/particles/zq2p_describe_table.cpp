#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct String
{
    byte pad[0x40];
    char text[1];
};
struct Value
{
    u32 type;
    u32 flags;
    String* string;
};
struct Node
{
    Value value;
    Value key;
    int next;
    int reserved;
};
struct State;
struct Table
{
    byte pad[0x38];
    State* state;
    byte pad2[8];
    Node* nodes;
    int capacity, count;
};

extern "C" size_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int DescribeValue_140B2BEE0(State*, const Value*, char*, int, int, int);
}

// @decomp va=0x140b368b0 symbol=DescribeScriptTable_140B368B0 status=cleaned name=SQTable::Describe subsys=particles
extern "C" DECOMP_NOINLINE int DescribeScriptTable_140B368B0(Table* table, char* output, int length, int maxDepth, volatile int depth)
{
    char* end = output + length;
    char* cursor = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(output))));
    cursor += Format_14047CBE0(cursor, end - cursor, "{");
    int displayed = 0;
    const int nextDepth = depth + 1;
    depth = nextDepth;
    size_t formatted;
    if (nextDepth >= maxDepth && table->capacity)
    {
        formatted = Format_14047CBE0(cursor, end - cursor, " ... /*%i*/}", table->count);
        cursor += formatted;
        goto finish;
    }

    for (int i = 0; i < table->capacity; ++i)
    {
        if (table->nodes[i].key.type == 0x1000001)
            continue;
        if (displayed > 0)
            cursor += Format_14047CBE0(cursor, end - cursor, ", ");
        if (table->nodes[i].key.type == 0x8000010)
            cursor += Format_14047CBE0(cursor, end - cursor, "%s = ", table->nodes[i].key.string->text);
        else
        {
            cursor += Format_14047CBE0(cursor, end - cursor, "[");
            cursor += DescribeValue_140B2BEE0(table->state, &table->nodes[i].key, cursor, static_cast<int>(end - cursor), maxDepth, depth);
            cursor += Format_14047CBE0(cursor, end - cursor, "] = ");
        }
        cursor += DescribeValue_140B2BEE0(table->state, &table->nodes[i].value, cursor, static_cast<int>(end - cursor), maxDepth, depth);
        if (++displayed == 3)
            break;
    }
    {
        const auto count = table->count;
        const auto remaining = end - cursor;
        auto* dest = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(cursor))));
        if (count > 3)
        {
            formatted = Format_14047CBE0(dest, remaining, " ... /*%i more*/}", count - 3);
            cursor += formatted;
        }
        else
        {
            formatted = Format_14047CBE0(dest, remaining, "}");
            cursor += formatted;
        }
    }
finish:
    return int(u64(cursor) - _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(output))));
}
