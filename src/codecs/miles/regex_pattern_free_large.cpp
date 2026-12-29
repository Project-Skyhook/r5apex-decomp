// Source Engine vscript (codecs/miles): Miles_FreePattern implementation.
#include "tier0/platform.h"


namespace
{
struct Pattern
{
    u8 reserved[0x20];
    void* atoms;
    unsigned capacity, count, groups;
    void* captures;
    u8 gap[8];
    void* scratch;
    u8 pad[8];
};
static_assert(sizeof(Pattern) == 0x58, "Pattern size");
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" u64 Usage_14D4F3900[], Total_14D4F38F8;
extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* Init_140462930();

static FORCEINLINE void Free(void* ptr, unsigned size, int category)
{
    if (ptr)
    {
        Usage_14D4F3900[category] -= size;
        Total_14D4F38F8 -= size;
        if (!Allocator_14D40B538)
            Allocator_14D40B538 = Init_140462930();
        Allocator_14D40B538->Free(ptr);
    }
}
}

// @decomp va=0x14105f660 symbol=Miles_FreePattern_14105F660 status=cleaned name=Miles_FreePattern subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_FreePattern_14105F660(Pattern* pattern, int category)
{
    if (pattern)
    {
        Free(pattern->atoms, pattern->capacity * 16, category);
        Free(pattern->scratch, 256, category);
        Free(pattern->captures, pattern->groups * 16, category);
        Free(pattern, sizeof(Pattern), category);
    }
}
