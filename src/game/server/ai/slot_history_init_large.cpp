// Server AI slot history ring initialization.
#include <cstring>
#include "tier0/platform.h"

namespace AISlotHistory
{
struct Vector
{
    float x, y, z;

    void Copy(const Vector& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};
struct Sample
{
    Vector position;
    float expires;
    int type;
    int value;
};
struct Entry { int id, index; };
struct History
{
    const char* methods;
    void* owner;
    struct BitStorage
    {
        u16 offset, count;
        u32 reserved;
        void* volatile words;
        u64 capacity;
    } bits;
    byte maps[0x60];
    int widths[5];
    int last;
    int pad;
    int current;
    byte storage[0x1048 - 0xa8];
    void* first;
    void* second;
    int stride;
    int limit;
    const char* allocator;
    int size;
    void** slots;
    Entry indices[25];
    Vector start, end;
    Sample samples[32];
    int next;
};
extern const char table_141596E98[];
extern const char allocator_14171C180[];
extern Vector invalid_141F06DE0;
extern void* Clear_14119FFD0(void*, int, size_t);
}
using namespace AISlotHistory;

// @decomp va=0x140f1aea0 symbol=AI_InitSlotHistory_140F1AEA0 status=cleaned name=AI_InitSlotHistory subsys=ai_and_nav
extern "C" DECOMP_NOINLINE History* AI_InitSlotHistory_140F1AEA0(History* self)
{
    self->methods = table_141596E98;
    std::memset(&self->bits, 0, sizeof(self->bits));
    if (void* words = self->bits.words)
        Clear_14119FFD0(words, 0, self->bits.count * sizeof(u32));
    Clear_14119FFD0(self->maps, 0, sizeof(self->maps));
    self->stride = 4;
    self->first = nullptr;
    self->allocator = allocator_14171C180;
    self->second = nullptr;
    static_cast<volatile History*>(self)->limit = 1024;
    self->size = 0;
    self->slots = nullptr;
    self->current = 0;
    self->next = 31;
    for (int i = 0; i < 32; ++i)
    {
        auto& sample = self->samples[i];
        sample.value = 8;
        sample.expires = 0;
    }
    self->start.Copy(invalid_141F06DE0);
    self->end.Copy(invalid_141F06DE0);
    for (size_t i = 0; i < 25; ++i)
        self->indices[i].index = -1;
    for (int i = 0; i < 5; ++i)
        self->widths[i] = 0;
    self->last = -1;
    return self;
}
