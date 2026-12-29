// @decomp-flags /GA
// Server and world thread-safe local static initializer.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW2iTlsStat
{
struct InvalidId
{
    u16 val;
    InvalidId()
    {
        val = static_cast<u16>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(0xffff)));
    }
};
} // namespace AgW2iTlsStat

extern "C" {

// @decomp va=0x140c73030 size=91 status=cleaned symbol=Server_GetInvalidId_140C73030
DECOMP_NOINLINE u16 Server_GetInvalidId_140C73030()
{
    static AgW2iTlsStat::InvalidId s_val;
    return s_val.val;
}

} // extern "C"
