// Source Engine networksystem: reassembles incoming reliable datablock fragments.
#include "tier0/platform.h"

#include <string.h>
namespace
{
struct Receiver
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Finish();
    void* owner;
    bool active, complete, field12;
    u16 block, sequence;
    bool receiving;
    int size, fragments, received;
    double start;
    bool flags[768];
    byte* data;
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
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void* Copy_14119E100(void*, const void*, size_t);
extern "C" int Decompress_1402EDBB0(byte*, byte*, int);
extern "C" void Warning_140210590(int, const char*, ...);
extern "C" void Disconnect_14023CCA0(bool);
}

// @decomp va=0x140263bc0 symbol=ProcessFragment_140263BC0 status=cleaned name=NetDataBlockReceiver__ProcessFragment subsys=network
extern "C" DECOMP_NOINLINE bool ProcessFragment_140263BC0(Receiver* r, double time, u16 block, int size, u16 sequence, u16 index, const void* data, int length)
{
    if (sequence != r->sequence)
    {
        r->sequence = sequence;
        r->active = r->complete = false;
        r->block = 0;
        r->fragments = r->received = 0;
        r->start = 0;
        memset(r->flags, 0, sizeof(r->flags));
    }
    r->receiving = true;
    if (block != r->block)
        return false;
    if (r->complete)
        return false;
    if (!r->active)
    {
        r->active = true;
        r->size = size;
        r->fragments = (r->size % 1024 ? 1 : 0) + r->size / 1024;
        r->received = 0;
        memset(r->flags, 0, sizeof(r->flags));
        r->start = time;
    }

    if (index >= r->fragments)
        return false;
    if (!r->flags[index])
    {
        int offset = index * 1024;
        if (offset + length <= r->size)
            Copy_14119E100(r->data + 3 + offset, data, length);
        ++r->received;
        r->flags[index] = true;
    }
    if (r->received == r->fragments)
    {
        r->Finish();
        r->complete = true;
        if (r->data[3] == 1)
        {
            byte* input = static_cast<byte*>(Memory()->Alloc(0xC0000));
            Copy_14119E100(input, r->data + 4, r->size - 1);
            int result = Decompress_1402EDBB0(input, r->data + 4, r->size - 1);
            if (result < 0)
            {
                Warning_140210590(1, "LZ4 error decompressing data block from server.\n");
                Disconnect_14023CCA0(true);
                return false;
            }
            r->size = result;
            Memory()->Free(input);
        }
        else
            --r->size;
    }
    return true;
}
