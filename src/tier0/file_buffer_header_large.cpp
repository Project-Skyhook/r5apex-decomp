// Tier0 buffered log file header writer
#include "tier0/platform.h"

namespace FileBuffer
{
struct Record
{
    byte prefix[0x34];
    int mode;
    byte reserved[0x10];
    void* header;
    size_t length;
    void (*update)(void*, size_t, size_t, void*);
    void* context;
    byte padding[0x18];
    void* file;
    size_t position;
    byte storage[0x18];
    size_t pending;
    byte tail[0x108];
};
static_assert(sizeof(Record) == 0x1b8, "File buffer layout");
union FileOffset
{
    struct { unsigned low; int high; };
    s64 value;
};
extern "C" __declspec(dllimport) int SetFilePointerEx(void*, FileOffset, FileOffset*, unsigned);
extern "C" __declspec(dllimport) int WriteFile(void*, const void*, unsigned, unsigned*, void*);
}
using namespace FileBuffer;

// @decomp va=0x140468230 symbol=WriteHeader_140468230 status=cleaned name=WriteHeader subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteHeader_140468230(Record* record)
{
    if (!record->header)
        return;
    if (!record->update && record->position)
        return;
    if (record->update)
        record->update(record->header, record->length, record->position, record->context);
    FileOffset end = {};
    FileOffset start = {};
    SetFilePointerEx(record->file, start, nullptr, 0);
    unsigned written = 0;
    WriteFile(record->file, record->header, unsigned(record->length), &written, nullptr);
    SetFilePointerEx(record->file, start, &end, 2);
}
