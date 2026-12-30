// @decomp-ltcg
#include <string.h>
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct HybridButton
{
    u8 pad_00[0x460];
    u32 flags;
    u8 pad_464[0x44];
    s32 m_nSelected;     // 0x4a8
    u8 pad_4ac[0xb4];
    s32 m_nCount;        // 0x560
};

extern "C" void HybridBtn_Move_140948D70(HybridButton*, int);
extern "C" void BaseOnCommand_1404C9400(HybridButton*, const char*);
extern "C" int atoi_1411ADD80(const char*);

static FORCEINLINE int LocalStrnicmp(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        s32 ca = *a++;
        s32 cb = *b++;
        if (ca != cb)
        {
            if ((u32)(ca - 'a') <= 25) ca -= 32;
            if ((u32)(cb - 'a') <= 25) cb -= 32;
            if (ca != cb) return ca > cb ? 1 : -1;
        }
        if (ca == 0) return 0;
    }
    return 0;
}

// @decomp va=0x140948300 symbol=HybridButton_OnCommand_140948300 status=cleaned name=BaseModUI::BaseModHybridButton::OnCommand subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HybridButton_OnCommand_140948300(HybridButton* self, const char* cmd)
{
    if (!Compare_140466D30(cmd, "DialogListNext"))
    {
        if (!(static_cast<u8>(self->flags >> 5) & 1))
        {
            HybridBtn_Move_140948D70(self, 2);
        }
        return;
    }
    if (!Compare_140466D30(cmd, "DialogListPrev"))
    {
        if (!(static_cast<u8>(self->flags >> 5) & 1))
        {
            HybridBtn_Move_140948D70(self, 1);
        }
        return;
    }
    if (!LocalStrnicmp(cmd, "DialogListSelect", 16))
    {
        if (!(static_cast<u8>(self->flags >> 5) & 1))
        {
            s64 len = static_cast<s64>(strlen(cmd));
            if (len > 16)
            {
                s32 idx = atoi_1411ADD80(cmd + 16);
                if (idx >= 0 && idx < self->m_nCount)
                {
                    self->m_nSelected = idx;
                    HybridBtn_Move_140948D70(self, 0);
                }
            }
        }
        return;
    }
    BaseOnCommand_1404C9400(self, cmd);
}
}
