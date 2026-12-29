// @decomp-flags /EHsc /fp:precise
// Origin SDK element range destroy helper

#include "tier0/platform.h"

namespace OriginVec
{
    void Free(void* p);

    struct String
    {
        union
        {
            char* _ptr;
            char _buf[16];
        };
        u64 _size;
        u64 _cap;

        ~String() noexcept
        {
            if (_cap >= 16)
                Free(_ptr);
            _size = 0;
            _cap = 15;
            _buf[0] = '\0';
        }
    };

    struct SixStrRecord
    {
        String s0;
        String s1;
        String s2;
        String s3;
        String s4;
        String s5;
        u8 _tail[0x38];
    };
    static_assert(sizeof(SixStrRecord) == 0xF8, "SixStrRecord size");
}

using namespace OriginVec;

// @decomp va=0x1410b3cb0 symbol=Origin_DestroySixStrRange status=cleaned name=Origin::DestroySixStrRange subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroySixStrRange(SixStrRecord* first, SixStrRecord* last)
{
    for (; first != last; ++first)
        first->~SixStrRecord();
}
