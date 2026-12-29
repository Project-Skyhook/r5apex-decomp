// Source Engine filesystem: dynamic buffer gap insertion helper.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Buf_bg
{
    u8* data;
    s64 cap;
    u8  pad10[8];
    s64 size;
};
} // namespace

extern "C" void __fastcall BufGrow_1401c8320(Buf_bg* buf, s64 needed);

// @decomp va=0x140397a90 symbol=BufInsertGap_140397A90 status=cleaned name=sub_140397a90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 BufInsertGap_140397A90(Buf_bg* self, s64 pos, s64 count)
{
    if (count == 0)
        return pos;
    s64 cur = self->size;
    s64 need = cur - self->cap + count;
    if (need > 0)
    {
        BufGrow_1401c8320(self, need);
        cur = self->size;
    }
    s64 newSize = cur + count;
    self->size = newSize;
    s64 moveCount = newSize - pos - count;
    if (moveCount > 0 && count > 0)
        memmove(self->data + pos + count, self->data + pos, static_cast<size_t>(moveCount));
    return pos;
}
