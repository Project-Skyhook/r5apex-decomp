// Source Engine model sequence lookup and player movement offset helpers.
#include "tier0/platform.h"

namespace
{
struct AltHdr
{
    u8  pad_00[0xc0];
    s32 count;
};

struct VirtHdr
{
    u8  pad_00[0x20];
    s32 count;
};

struct StudioHdrWrap
{
    void*    p00;
    AltHdr*  p08;
    VirtHdr* p10;
};

struct SeqRec
{
    s32 pad_00;
    s32 off;
};

struct MoveWrap
{
    u8  pad_00[0x08];
    u8* pl;
};
} // namespace

extern "C"
{
extern u32 g_142388368;
extern u32 g_142387ecc;
extern u32 g_142387cac;

StudioHdrWrap* __fastcall sub_140b38a40(void* s);
SeqRec*        __fastcall sub_1401d1f80(StudioHdrWrap* h, s32 i);
}

// @decomp va=0x140b4ccf0 symbol=StudioHdr_GetSeqName_ag status=cleaned name=sub_140b4ccf0 subsys=particles
extern "C" DECOMP_NOINLINE const char* StudioHdr_GetSeqName_ag(void* self, s32 idx)
{
    if (idx == -1)
        return "Not found!";
    if (!sub_140b38a40(self))
        return "No model!";

    const char* out;
    StudioHdrWrap* h = sub_140b38a40(self);
    if (h && idx >= 0)
    {
        s32 c;
        if (!h->p10)
            c = h->p08->count;
        else
            c = h->p10->count;
        if (idx < c)
        {
            SeqRec* r = sub_1401d1f80(h, idx);
            out = reinterpret_cast<const char*>(r) + r->off;
        }
        else
        {
            out = "Unknown";
        }
    }
    else
    {
        out = "Unknown";
    }
    return out;
}

// @decomp va=0x140b8a320 symbol=CGameMovement_vfunc_7_ag status=cleaned name=CGameMovement::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE u8* CGameMovement_vfunc_7_ag(MoveWrap* self, bool bAlt)
{
    u8* data = *reinterpret_cast<u8**>(self->pl + 0x5f08);
    u64 off = bAlt
        ? (static_cast<u64>(g_142387ecc) + g_142388368)
        : (static_cast<u64>(g_142387cac) + g_142388368);
    return data + off;
}
