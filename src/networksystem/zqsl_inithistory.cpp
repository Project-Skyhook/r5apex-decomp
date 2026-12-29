#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
extern "C" Allocator* g_Memory_14D40B538;
extern "C" Allocator* GetMemory_140462930();
struct Storage
{
    static FORCEINLINE void* operator new[](size_t size)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = GetMemory_140462930();
        return g_Memory_14D40B538->Allocate(size);
    }
};
struct Index : Storage { int value; };
struct Mask { u64 words[2]; };
struct Word : Storage { u64 value; };
struct Record : Storage { int values[9]; };
struct Buffer
{
    int capacity, count, cursor;
    void* data;
    Buffer() : capacity(0), count(0), cursor(0), data(nullptr) {}
    ~Buffer();
};
struct Row : Storage
{
    int* indices;
    void* slots;
    Buffer parts[3];
    Row() { indices = nullptr; slots = nullptr; }
};
struct List { int count; byte pad[0x13c]; };
struct Cache
{
    u64 first, second;
    byte pad[48];
    struct Line { u64 value; byte pad[56]; } lines[4];

    FORCEINLINE void Reset()
    {
        first = 0;
        second = 0;
        for (int i = 0; i < 4; ++i)
            lines[i].value = 0;
    }
};
struct History
{
    bool enabled, active;
    int rows, length, size, bits, count;
    Index* indices;
    Record* records;
    Row* entries;
    bool filter[128][257];
    byte pad[16];
    byte scratch[0x100500];
    List primary;
    List first;
    Cache caches[2];
    byte gap[0x110b00 - 0x108ac0];
    List second;
    Word (*masks)[2];
};
static_assert(offsetof(History, masks) == 0x110c40, "");
extern "C" void InitList_14030A7B0(List*, int, int, int);
extern "C" void InitRow_140337EF0(Row*, int);
extern "C" void ResetHistory_14033A620(History*);
}

// @decomp va=0x1403397c0 symbol=InitHistory_1403397C0 status=cleaned name=InitHistory subsys=network
extern "C" DECOMP_NOINLINE void InitHistory_1403397C0(History* __restrict self, bool enabled, bool active,
    int rows, int length, int size, int bits)
{
    self->enabled = enabled;
    self->rows = rows;
    self->active = active;
    self->length = length;
    self->size = size;
    self->bits = bits;
    self->indices = new Index[length];
    InitList_14030A7B0(&self->first, length, size, bits);
    InitList_14030A7B0(&self->primary, 1, 0x4000, 0x4000);
    self->caches[0].Reset();
    self->caches[1].Reset();
    InitList_14030A7B0(&self->second, length + 1, 0x1000, 0x1000);
    self->masks = new Word[self->second.count * 128][2];
    memset(self->masks, 0, size_t(self->second.count) * 128 * sizeof(Mask));
    if (enabled)
    {
        self->records = new Record[rows * length];
        self->entries = new Row[rows];
        for (int i = 0; i < rows; ++i)
            InitRow_140337EF0(&self->entries[i], length);
    }
    ResetHistory_14033A620(self);
    memset(self->scratch, 0, sizeof(self->scratch));
    for (int i = 0; i < 128; ++i)
    {
        for (int j = 0; j < 257; ++j)
        {
            Mask masks[2];
            Mask& mask = masks[1];
            if (j >= 129)
            {
                unsigned bit = j - 129;
                mask.words[0] = ~0ull;
                mask.words[1] = ~0ull;
                mask.words[bit / 64] &= ~(1ull << (bit % 64));
            }
            else if (j >= 1)
            {
                unsigned bit = j - 1;
                memset(&mask, 0, sizeof(mask));
                mask.words[bit / 64] |= 1ull << (bit % 64);
            }
            else
            {
                mask.words[0] = ~0ull;
                mask.words[1] = ~0ull;
            }
            self->filter[i][j] = (mask.words[unsigned(i) >> 6] & _rotl64(1, _mm_cvtsi128_si64(_mm_cvtsi64_si128(i)))) == 0;
        }
    }
}
