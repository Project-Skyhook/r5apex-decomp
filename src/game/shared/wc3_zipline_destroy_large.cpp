// Source Engine game/shared: CZipline::DestroyZipline implementation.
#include "tier0/platform.h"

namespace ZiplineDelete
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Zipline
{
    void* methods;
    byte data[0x1160 - 8];
};

struct ZiplineList
{
    Zipline** entries;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;

    int Find(Zipline* soul)
    {
        for (int i = 0; i < count; ++i)
            if (entries[i] == soul)
                return i;
        return -1;
    }

    void Remove(Zipline* soul)
    {
        int i = Find(soul);
        if (i != -1 && count > 0)
        {
            if (i != count - 1)
                entries[i] = entries[count - 1];
            --count;
        }
    }
};

static Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern byte methods_1415A19D0[];
extern ZiplineList ziplines_165E4B878;
extern void DestroyBase_140CE49C0(Zipline*);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    return allocator_14D40B538;
}
}
using namespace ZiplineDelete;

namespace ZiplineDelete
{
struct Data
{
    void* memory;
    ptrdiff_t capacity;
    ptrdiff_t grow;
};

extern void Unregister_140DE34A0(int, Zipline*);
extern void ClearData_140FDFB60(Data*);
extern void SizedDelete_1401B3280(void*, size_t);
}

// @decomp va=0x140fd1e00 symbol=DestroyZipline_140FD1E00 status=cleaned name=CZipline::DestroyZipline subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Zipline* DestroyZipline_140FD1E00(Zipline* self, unsigned flags)
{
    self->methods = methods_1415A19D0;
    ziplines_165E4B878.Remove(self);
    Unregister_140DE34A0(ziplines_165E4B878.count, self);

    Data* data = reinterpret_cast<Data*>(reinterpret_cast<byte*>(self) + 0x1058);
    ClearData_140FDFB60(data);
    if (data->grow >= 0)
    {
        if (data->memory)
        {
            GetAllocator()->Free(data->memory);
            data->memory = nullptr;
        }
        data->capacity = 0;
    }
    DestroyBase_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetAllocator()->Free(self);
        else
            SizedDelete_1401B3280(self, sizeof(Zipline));
    }
    return self;
}
