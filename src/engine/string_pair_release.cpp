#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Header;
struct Owner
{
    void* reserved;
    void (*Free)(Owner*, Header*);
};
struct Header
{
    Owner* owner;
    volatile long references;
    int length;
};
struct StringPair { char* first; char* second; };
static FORCEINLINE void Release(char* data)
{
    if (data)
    {
        Header* header = reinterpret_cast<Header*>(data) - 1;
        if (_InterlockedExchangeAdd(&header->references, -1) == 1)
            header->owner->Free(header->owner, header);
    }
}
}

// @decomp va=0x140272fc0 symbol=ReleaseStringPair status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseStringPair(StringPair* self)
{
    Release(self->second);
    Release(self->first);
}
