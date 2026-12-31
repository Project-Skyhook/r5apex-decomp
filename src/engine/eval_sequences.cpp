#include "tier0/platform.h"

namespace
{
struct StudioHdrData
{
    byte pad00[0x10];
    byte* virtualModel; // +0x10
};

struct VirtualModel
{
    byte pad00[0xc8];
    int* animIndices;   // +0xc8
    byte padD0[0x18];
    u16* seqIndices;    // +0xe8
    byte padF0[0x10];
    int numSeq;         // +0x100
};

struct RawHdr
{
    byte pad00[0xc0];
    int numLocalSeq;    // +0xc0
    int localSeqOffset; // +0xc4
    byte padC8[0x84];
    int boneOffset;     // +0x14c
    byte pad150[0x10];
    u16 seqGroup;       // +0x160
};

struct StudioHdr
{
    byte pad00[0x08];
    RawHdr* hdr;           // +0x08
    VirtualModel* vmodel;  // +0x10
};

struct SeqDesc
{
    byte pad00[0x0c];
    u32 flags; // +0x0c
};

struct CacheMgr
{
    struct Methods
    {
        void* pad[0xe0 / 8];
        int (*GetSequences)(CacheMgr*, u16, u16**);
    }* methods;
};

struct ModelCtx
{
    StudioHdr* hdr;     // +0x00
    byte pad08[0x610];
    void* animParams;   // +0x618
};

struct ExtraObj
{
    byte pad00[0x1508];
    StudioHdr* hdr;     // +0x1508
    byte pad1510[0x38];
    int boneCount;      // +0x1548
};

struct AnimState
{
    u64 v[4];
};

extern "C" CacheMgr* g_Cache_14D40B328;
extern "C" byte g_Pool_14D4F3B80[];

extern "C" void InitExtra_1401CDCE0(ExtraObj*);
extern "C" float GetWeight_1401D6000(StudioHdr*, SeqDesc*, int, void*);
extern "C" void EvalSeq_1401DA7C0(ModelCtx*, void*, void*, void*, void*, int, float, float, float, ExtraObj*);
extern "C" void* AllocTemp_1401D1930();
extern "C" RawHdr* GetGroupHdr_14033DAC0(StudioHdr*, int);
extern "C" void EvalBone_1401D1650(ExtraObj*, void*, int, void*, void*, void*, void*, void*);
extern "C" __declspec(dllimport) void FreeTemp_141296490(void*, void*);

static FORCEINLINE SeqDesc* GetSeqDesc(StudioHdr* hdr, int seq)
{
    if (!hdr->vmodel)
    {
        RawHdr* raw = hdr->hdr;
        int idx = (static_cast<u32>(seq) < static_cast<u32>(raw->numLocalSeq)) ? seq : 0;
        return reinterpret_cast<SeqDesc*>(reinterpret_cast<byte*>(raw) + raw->localSeqOffset + static_cast<s64>(idx) * 0xd0);
    }
    byte* ptr = reinterpret_cast<byte*>(hdr->vmodel) + 8;
    return *reinterpret_cast<SeqDesc**>(*reinterpret_cast<byte**>(ptr) + static_cast<s64>(seq) * 0x18 + 8);
}
}

// @decomp va=0x1401db2b0 symbol=EvalSequences_1401DB2B0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void EvalSequences_1401DB2B0(
    ModelCtx* ctx, void* outA, void* outB, void* outC,
    void* arg5, float weight, ExtraObj* extra)
{
    if (extra)
        InitExtra_1401CDCE0(extra);

    StudioHdr* hdr = ctx->hdr;
    u16* seqList = nullptr;
    int count = 0;
    if (hdr->vmodel)
    {
        seqList = hdr->vmodel->seqIndices;
        count = hdr->vmodel->numSeq;
    }
    else
    {
        u16 group = hdr->hdr->seqGroup;
        count = g_Cache_14D40B328->methods->GetSequences(g_Cache_14D40B328, group, &seqList);
    }

    for (int i = 0; i < count; ++i)
    {
        int seq = seqList[i];
        SeqDesc* desc = GetSeqDesc(ctx->hdr, seq);
        if (desc->flags & 8)
        {
            float w = GetWeight_1401D6000(ctx->hdr, desc, seq, ctx->animParams);
            float scaled = w * weight;
            float frac = scaled - static_cast<float>(static_cast<int>(scaled));
            EvalSeq_1401DA7C0(ctx, outA, outB, outC, arg5, seq, frac, 1.0f, weight, extra);
        }
    }

    if (extra)
    {
        void* tmp = AllocTemp_1401D1930();
        AnimState state = {};
        for (int i = 0; i < extra->boneCount; ++i)
        {
            StudioHdr* sh = extra->hdr;
            byte* bone;
            if (!sh->vmodel)
            {
                bone = reinterpret_cast<byte*>(sh->hdr) + sh->hdr->boneOffset + static_cast<s64>(i) * 0x10;
            }
            else
            {
                int* table = sh->vmodel->animIndices;
                RawHdr* group = GetGroupHdr_14033DAC0(sh, table[i * 2]);
                int subIdx = sh->vmodel->animIndices[i * 2 + 1];
                bone = reinterpret_cast<byte*>(group) + group->boneOffset + static_cast<s64>(subIdx) * 0x10;
            }
            EvalBone_1401D1650(extra, bone, i, outA, outB, outC, tmp, &state);
        }
        FreeTemp_141296490(g_Pool_14D4F3B80, tmp);
    }
}
