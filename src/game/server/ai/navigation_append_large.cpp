// Server AI navigation record append helper.
#include "tier0/platform.h"

namespace AIAppend
{
struct Allocator
{
    virtual void Unknown0();
    virtual void* Alloc(size_t);
    virtual void Unknown2();
    virtual void* Realloc(void*, size_t);
    virtual void Unknown4();
    virtual void Free(void*);
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();

extern void Error_140464C60(const char*, ...);
struct Record
{
    float a, b;
    struct Pair { float x, y; } value;
    float c, d;

    Record& operator=(const Record& other)
    {
        a = other.a;
        b = other.b;
        value = other.value;
        c = other.c;
        d = other.d;
        return *this;
    }
};

struct Records
{
    Record* data;
    s64 capacity, growth;
    int count;

    void EnsureCapacity(s64 size)
    {
        if (capacity >= size)
            return;
        if (growth < 0)
            Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", size, capacity);
        auto allocator = allocator_14D40B538;
        capacity = size;
        if (data)
        {
            auto old = data;
            if (!allocator)
            {
                allocator = Create_140462930();
                old = data;
                size = capacity;
                allocator_14D40B538 = allocator;
            }
            data = static_cast<Record*>(allocator->Realloc(old, size * sizeof(Record)));
        }
        else
        {
            auto bytes = size * sizeof(Record);
            if (!allocator)
                allocator_14D40B538 = allocator = Create_140462930();
            data = static_cast<Record*>(allocator->Alloc(bytes));
        }
    }
};
}
using namespace AIAppend;

// @decomp va=0x140f37350 symbol=AI_AppendRecords_140F37350 status=cleaned name=AI_AppendRecords subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_AppendRecords_140F37350(Records* self, const Records* source)
{
    int start = self->count;
    int count = source->count;
    self->EnsureCapacity(start + count);
    self->count += count;
    for (int i = 0; i < count; ++i)
        self->data[start + i] = source->data[i];
    return start;
}
