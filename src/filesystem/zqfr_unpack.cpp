#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct Archive
{
    struct Methods
    {
        void* pad[3];
        bool (*Read)(Archive*, void*, const char*, int, Buffer*);
        void* reserved[2];
        int (*Next)(Archive*, int, char*, int, int*);
        void* others[7];
        void* (*Open)(Archive*, const char*);
    }* methods;

    FORCEINLINE int Next(int index, char* name, int* size)
    {
        *name = 0;
        *size = 0;
        return methods->Next(this, index, name, 260, size);
    }
};
struct Base
{
    struct Methods
    {
        void* slots[22];
        void (*CreateDir)(Base*, const char*, const char*);
    }* methods;
};
struct Files
{
    struct Methods
    {
        void* slots[15];
        void (*WriteFile)(Files*, const char*, const char*, Buffer*);
    }* methods;
};
extern "C" Archive* CreateArchive_140391C20(Files*, bool);
extern "C" void DestroyArchive_140391DF0(Archive*);
extern "C" int FormatPath_14047CBE0(char*, size_t, const char*, ...);
extern "C" __declspec(dllimport) int CloseHandle(void*);
}

// @decomp va=0x140385d60 symbol=UnzipFile_140385D60 status=cleaned name=UnzipFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool UnzipFile_140385D60(Files* fs, const char* filename, const char* pathID, const char* target)
{
    Archive* zip = CreateArchive_140391C20(fs, true);
    void* file = zip->methods->Open(zip, filename);
    if (!file)
        return false;
    Base* base = reinterpret_cast<Base*>(fs) - 1;
    base->methods->CreateDir(base, target, pathID);
    char name[260], path[260];
    int size;
    int index = -1;
    while ((index = zip->Next(index, name, &size)) != -1)
    {
        size_t end = strlen(name);
        if (name[end - 1] == '/')
        {
            name[end - 1] = 0;
            FormatPath_14047CBE0(path, sizeof(path), "%s\\%s", target, name);
            base->methods->CreateDir(base, path, pathID);
        }
    }
    while ((index = zip->Next(index, name, &size)) != -1)
    {
        if (name[strlen(name) - 1] == '/')
            continue;
        Buffer buffer;
        buffer.data = nullptr;
        buffer.grow = 0;
        buffer.tabs = 0;
        buffer.error = buffer.flags = 0;
        buffer.get = 0;
        buffer.put = 0;
        buffer.maxPut = buffer.offset = 0;
        buffer.capacity = 0;
        buffer.getOverflow = GetOverflow_1401F9930;
        buffer.putOverflow = PutOverflow_14047F000;
        buffer.swap = buffer.bigEndian = false;
        if (zip->methods->Read(zip, file, name, 0, &buffer))
        {
            FormatPath_14047CBE0(path, sizeof(path), "%s\\%s", target, name);
            fs->methods->WriteFile(fs, path, pathID, &buffer);
        }
        if (buffer.grow >= 0 && buffer.data)
            Memory()->Free(buffer.data);
    }
    CloseHandle(file);
    DestroyArchive_140391DF0(zip);
    return true;
}
