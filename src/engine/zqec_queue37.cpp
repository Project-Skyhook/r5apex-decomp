// @decomp-ltcg
// Compacts if needed and appends a command text entry under 511 bytes to the command buffer.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Command
{
    int tick;
    s64 offset, size;
    int source;
    Command *prev, *next;
};
struct Block
{
    Block* next;
    s64 count;
    Command commands[1];
};
struct Cursor
{
    Block* block;
    s64 index;
};
struct List
{
    byte memory[24];
    Command *head, *tail, *free;
    s64 count;
    void* reserved;
    Cursor last;
    s64 pad;
};
struct Buffer
{
    char data[8192];
    s64 used;
    List list;
    int tick;
    byte pad[12];
    Command* current;
    s64 limit;
    bool processing;
};
}

extern "C" void Compact_14046F1D0(Buffer*);
extern "C" Command* Allocate_140481430(List*);
extern "C" void DLList_InsertAfter(List*, Command*, Command*);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static DECOMP_NOINLINE bool PastCursor_140482070(List*, Command* node, Cursor* cursor)
{
    Block* block = cursor->block;
    if (!block || cursor->index < 0 || cursor->index >= block->count)
        return false;
    if (node >= block->commands && node < block->commands + block->count)
        return (s64)node > (s64)&block->commands[cursor->index];
    while ((block = block->next) != nullptr)
        if (node >= block->commands && node < block->commands + block->count)
            return true;
    return false;
}

// @decomp va=0x14046ec30 symbol=QueueCommand_14046EC30 status=cleaned name=CCommandBuffer::AddText subsys=engine_core
extern "C" bool QueueCommand_14046EC30(Buffer* buffer, const char* text, s64 length, int tick, int source)
{
    if (length >= 511)
        return false;
    if (buffer->used + length + 1 > buffer->limit)
    {
        Compact_14046F1D0(buffer);
        if (buffer->used + length + 1 > buffer->limit)
            return false;
    }
    Copy_14119E100(buffer->data + buffer->used, text, length);
    u64 end;
    end = _mm_cvtsi128_si64(_mm_cvtsi64_si128(buffer->used + length));
    _WriteBarrier();
    buffer->data[end] = 0;
    ++length;
    Command* node = reinterpret_cast<Command*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)Allocate_140481430(&buffer->list))));
    node->tick = tick;
    _ReadBarrier();
    node->offset = buffer->used;
    node->size = length;
    node->source = source;
    buffer->used += length;
    if (buffer->processing && tick <= buffer->tick)
        DLList_InsertAfter(&buffer->list, buffer->current, node);
    else
    {
        Command* before = buffer->list.head;
        while (before && before->tick <= node->tick)
            before = before->next;

        if (!PastCursor_140482070(&buffer->list, node, &buffer->list.last) && node->prev != node)
        {
            Command* next = node->next;
            if (node->prev)
                node->prev->next = next;
            else
                buffer->list.head = next;
            if (node->next)
                node->next->prev = node->prev;
            else
                buffer->list.tail = node->prev;
            node->prev = node->next = node;
            --buffer->list.count;
        }
        Command* prev;
        node->next = before;
        if (!before)
        {
            prev = node->prev = buffer->list.tail;
            buffer->list.tail = node;
        }
        else
        {
            prev = node->prev = before->prev;
            before->prev = node;
        }
        if (!prev)
            buffer->list.head = node;
        else
            prev->next = node;
        ++buffer->list.count;
    }
    return true;
}
