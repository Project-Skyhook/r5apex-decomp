// Source Engine: LZHAM Huffman code length generator and 1080p-relative display scaling.
#include "tier0/platform.h"
#include <intrin.h>

struct HuffSymFreq
{
    u32 freq;   // +0x00
    u16 sym;    // +0x04
    u16 parent; // +0x06
}; // size 8

extern "C" HuffSymFreq* __fastcall LZHAM_SortSyms(u32 numSyms, HuffSymFreq* syms, HuffSymFreq* scratch); // 0x140368da0
extern "C" void __fastcall LZHAM_ComputeCodeLens(u32* lens, u32 numSyms);                                // 0x1403692e0

// @decomp va=0x140369420 symbol=lzham_generate_huffman_codes status=cleaned name=sub_140369420 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool lzham_generate_huffman_codes(
    HuffSymFreq* syms,
    u32 numSyms,
    const u16* freqs,
    u8* codeLens,
    u32* outMaxCodeLen,
    u32* outTotalFreq)
{
    if (numSyms > 1024)
        return false;

    u32 totalFreq = 0;
    u32 numUsed = 0;
    for (u32 i = 0; i < numSyms; ++i)
    {
        u32 f = freqs[i];
        if (!f)
        {
            codeLens[i] = 0;
        }
        else
        {
            totalFreq += f;
            syms[numUsed].sym = static_cast<u16>(i);
            syms[numUsed].parent = 0xffff;
            syms[numUsed].freq = f;
            ++numUsed;
        }
    }

    *outTotalFreq = totalFreq;
    if (numUsed == 1)
    {
        codeLens[syms[0].sym] = 1;
        return true;
    }

    HuffSymFreq* sorted = LZHAM_SortSyms(numUsed, syms, syms + 2049);
    u32 lens[1024];
    u32 maxLen = 0;
    for (u32 i = 0; i < numUsed; ++i)
        lens[i] = sorted[i].freq;

    if (numUsed)
    {
        LZHAM_ComputeCodeLens(lens, numUsed);

        for (u32 i = 0; i < numUsed; ++i)
        {
            u32 l = lens[i];
            maxLen = (l > maxLen) ? l : maxLen;
            codeLens[sorted[i].sym] = static_cast<u8>(l);
        }
    }

    *outMaxCodeLen = maxLen;
    return true;
}

extern void* g_pMatTexMgr;  // 0x14d40b358
extern void* g_pDisplayMgr; // 0x14d40b3b0
extern __m128 g_FourOnes;   // 0x141312bb0

struct TexObjVT
{
    void*(__fastcall* GetHandle)(void*);
};

struct TexMgrVT
{
    void* pad[12];
    void(__fastcall* GetSize)(void*, void*, s32*, s32*); // +0x60
};

struct DisplayMgrVT
{
    void* pad[54];
    void(__fastcall* GetResolution)(void*, s32*, s32*); // +0x1b0
};

// @decomp va=0x140937e40 symbol=CMatScale_ComputeFrom1080p status=cleaned name=sub_140937E40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatScale_ComputeFrom1080p(u8* out, void* texObj)
{
    void* texMgr = g_pMatTexMgr;
    TexMgrVT* mvt = *reinterpret_cast<TexMgrVT**>(texMgr);
    TexObjVT* tvt = *reinterpret_cast<TexObjVT**>(texObj);
    void* handle = tvt->GetHandle(texObj);
    s32 w, h;
    mvt->GetSize(texMgr, handle, &w, &h);
    if (w <= 0 || h <= 0)
        return;

    s32 dispW, dispH;
    DisplayMgrVT* dvt = *reinterpret_cast<DisplayMgrVT**>(g_pDisplayMgr);
    dvt->GetResolution(g_pDisplayMgr, &dispW, &dispH);

    f32 scale = 1080.0f / static_cast<f32>(dispH);
    f32 sx = static_cast<f32>(w) * scale;
    f32 sy = static_cast<f32>(h) * scale;
    __m128 v = _mm_unpacklo_ps(_mm_set_ss(sx), _mm_set_ss(sy));
    v = _mm_movelh_ps(v, v);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 0x08), _mm_castps_si128(v));
    __m128 inv = _mm_div_ps(g_FourOnes, v);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 0x10), _mm_castps_si128(inv));
}
