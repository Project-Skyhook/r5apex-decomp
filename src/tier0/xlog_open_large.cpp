// Tier0 XLog file open routine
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
extern "C" unsigned g_Stamp_14D40BB10;
extern "C" s64 Time_1411BBD44(s64*);
extern "C" const char* GetDirectory_140436340();
extern "C" int FormatPath_140362950(char*, const char*, ...);
extern "C" void CopyPath_1404370F0(char*, const char*, size_t);
extern "C" void Warning_1401EAF50(int, const char*, ...);
extern "C" void WriteHeader_140468230(Record*);
extern "C" __declspec(dllimport) void* CreateFileA(const char*, unsigned, unsigned, void*, unsigned, unsigned, void*);
}
using namespace XLogX;

// @decomp va=0x1404682e0 symbol=Open_1404682E0 status=cleaned name=Open subsys=engine_core
extern "C" DECOMP_NOINLINE void Open_1404682E0(Record* record)
{
    if (!g_Stamp_14D40BB10)
        g_Stamp_14D40BB10 = unsigned(Time_1411BBD44(nullptr));
    char path[260];
    FormatPath_140362950(path, "%s%s_%08x_%02d.%s", GetDirectory_140436340(), record->name,
        g_Stamp_14D40BB10, record->sequence, record->extension);
    CopyPath_1404370F0(record->path, path, sizeof(path));
    ++record->sequence;
    record->file = CreateFileA(path, 0x40000000, 1, nullptr, 2, 0x80, nullptr);
    if (record->file == reinterpret_cast<void*>(-1))
        record->file = nullptr;
    if (!record->file)
        Warning_1401EAF50(5, "XLogX_OpenFile: COULDNT OPEN '%s' FOR WRITE\n", path);
    WriteHeader_140468230(record);
}
