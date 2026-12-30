#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace BaseEntityName
{
struct Ent
{
    byte pad00[0x238];
    const char* m_pName; // +0x238
};

extern "C" const char g_EmptyStr_141324120[];
extern "C" char g_BaseName_16981D0B0[];
extern "C" void StrNCpy_1411BD6D0(char* dst, const char* src, s64 maxLen);

static __forceinline const char* GetName(Ent* self)
{
    return self->m_pName ? self->m_pName : g_EmptyStr_141324120;
}
} // namespace BaseEntityName

static FORCEINLINE const char* FindSeparator(const char* p)
{
    size_t len = strlen(p);
    p += len;
    if (len)
    {
        do
        {
            --len;
            --p;
            if (*p == '&')
                return p;
        } while (len);
    }
    return nullptr;
}

// @decomp va=0x140c96220 size=204 symbol=GetBaseEntityName_140C96220 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* GetBaseEntityName_140C96220(BaseEntityName::Ent* self)
{
    using namespace BaseEntityName;
    const char* p = FindSeparator(GetName(self));
    if (!p)
        return GetName(self);

    s64 copyLen = (p - GetName(self) + 1 > 128) ? 128 : p - GetName(self) + 1;

    StrNCpy_1411BD6D0(g_BaseName_16981D0B0, GetName(self), copyLen);
    if (copyLen > 0)
        g_BaseName_16981D0B0[copyLen - 1] = '\0';
    return g_BaseName_16981D0B0;
}
