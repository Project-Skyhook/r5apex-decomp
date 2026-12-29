// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

struct Buffer
{
    ~Buffer();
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
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0 && data)
        Memory()->Free(data);
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

static FORCEINLINE bool CheckLine(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    ptrdiff_t pos = b->get;
    u64 end;
    _addcarry_u64(0, size, pos, &end);
    if (b->maxPut < (s64)end)
    {
        b->error |= 2;
        return false;
    }
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(pos - b->offset)) + size;
    if (pos < b->offset || b->capacity < (s64)offset)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, b->get, capacity, &base);
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos < b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

static FORCEINLINE void ReadLineBytes(Buffer* b, void* output, ptrdiff_t size)
{
    if (size > 0 && CheckLine(b, size))
    {
        memcpy(output, Cursor(b->data - b->offset) + b->get, size);
        b->get += size;
    }
}

static FORCEINLINE void GetLine(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
    {
        ReadLineBytes(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        ReadLineBytes(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

struct String
{
    char* data;
    ptrdiff_t capacity, grow, length;
};

struct StringList
{
    String* data;
    ptrdiff_t capacity, grow;
    int count;
};

extern "C" FileSystem* g_FS_14D40B390;
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Assign_14047FA30(String*, const char*, size_t);
extern "C" void Grow_1401E2C00(StringList*);
}

// @decomp va=0x14044e750 symbol=ReadMapList_14044E750 status=cleaned name=ReadMapList subsys=engine_core
extern "C" DECOMP_NOINLINE void ReadMapList_14044E750(void*, const char* directory, StringList* list, const char* file)
{
    char filename[512];
    Format_14047CBE0(filename, sizeof(filename), "%s/%s", directory, file);
    alignas(16) Buffer buffer;
    buffer.grow = 0;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    auto* methods = fs->table;
    char line[260];
    if (methods->Read(fs, filename, "GAME", &buffer, 0, 0, nullptr))
    {
        for (;;)
        {
            GetLine(&buffer, line, sizeof(line));
            if (!line[0])
                break;
            size_t len = strlen(line);
            for (;;)
            {
                char* last = (char*)Cursor(Cursor((byte*)line) - 1 + len);
                // The original length guard applies only to the LF test.
                if (!(len >= 1 && *last == '\n'))
                {
                    _ReadBarrier();
                    if (*last != '\r')
                        break;
                }
                *last = 0;
                len = strlen(line);
            }

            String name;
            name.data = nullptr;
            name.capacity = 0;
            name.grow = 0;
            name.length = 0;
            Assign_14047FA30(&name, line, strlen(line) + 1);
            int index = list->count;
            Grow_1401E2C00(list);
            String* slot = list->data + index;
            char* data = name.data;
            slot->data = nullptr;
            slot->capacity = 0;
            slot->grow = 0;
            slot->length = 0;
            const char* str;
            if (!name.length)
            {
                _ReadBarrier();
                str = "";
            }
            else
                str = data;
            Assign_14047FA30(slot, str, str ? strlen(str) + 1 : 0);
            if (name.grow >= 0 && data)
                Memory()->Free(data);
        }
    }
    else
    {
        Error_140464C60("Unable to maplist file %s\n", filename);
    }
}
