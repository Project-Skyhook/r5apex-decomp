// Tier0 XLog drain and state transition helper
#include "tier0/platform.h"

namespace XLogX
{
struct Record
{
    const char* name;
    byte* buffer;
    size_t capacity;
    size_t read, write;
    size_t reserved0;
    int state;
    int mode;
    byte reserved[0x10];
    void* header;
    size_t length;
    void (*update)(void*, size_t, size_t, void*);
    void* context;
    byte* external;
    const char* extension;
    size_t reserved1;
    void* file;
    size_t position;
    size_t sequence;
    byte storage[0x10];
    size_t pending;
    char path[260];
};
static_assert(sizeof(Record) == 0x1b8, "File buffer layout");
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
extern "C" void WriteBuffer_140468500(Record*, size_t, bool);
extern "C" void CloseFile_1404683E0(Record*);
}
using namespace XLogX;

// @decomp va=0x140468940 symbol=Drain_140468940 status=cleaned name=Drain subsys=engine_core
extern "C" DECOMP_NOINLINE void Drain_140468940(Record* record, int state)
{
    if (record->state == state)
        return;
    if (record->state == 0)
        WriteBuffer_140468500(record, record->capacity, true);
    else if (record->state == 2)
    {
        record->buffer = record->external;
        if (!record->buffer)
        {
            size_t bytes = record->capacity;
            record->buffer = static_cast<byte*>(MemAlloc()->Alloc(bytes));
        }
    }
    record->state = state;
    if (state == 0)
        WriteBuffer_140468500(record, record->capacity, true);
    else if (state == 2)
    {
        if (!record->external)
            MemAlloc()->Free(record->buffer);
        record->buffer = nullptr;
        record->read = 0;
        record->write = 0;
        if (record->file)
            CloseFile_1404683E0(record);
    }
}
