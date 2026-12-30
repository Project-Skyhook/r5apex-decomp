#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Header;
struct Methods
{
    void* reserved;
    void (*Free)(Methods*, Header*);
};
struct Header { Methods* methods; long refs; int length; };
struct String { char* text; };
}

// @decomp va=0x140270520 symbol=String_AssignReference status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE String* String_AssignReference(String* self, const String* source)
{
    char* old = self->text;
    self->text = source->text;
    if (source->text)
        _InterlockedExchangeAdd(&(reinterpret_cast<Header*>(source->text) - 1)->refs, 1);
    if (old)
    {
        auto* header = reinterpret_cast<Header*>(old) - 1;
        if (_InterlockedExchangeAdd(&header->refs, -1) == 1)
        {
            Methods* methods = header->methods;
            methods->Free(methods, header);
        }
    }
    return self;
}
