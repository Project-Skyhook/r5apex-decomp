// Adapted from bzip2 1.0.6 for the engine decompression interface.
/*
This program, "bzip2", the associated library "libbzip2", and all documentation, are copyright (C) 1996-2010 Julian R Seward. All rights reserved.

Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
    2. The origin of this software must not be misrepresented; you must not claim that you wrote the original software. If you use this software in a product, an acknowledgment in the product documentation would be appreciated but is not required.
    3. Altered source versions must be plainly marked as such, and must not be misrepresented as being the original software.
    4. The name of the author may not be used to endorse or promote products derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/
#include "tier0/platform.h"
#include <stdio.h>

namespace Bz2Decompress_141153130 {

typedef char Char;
typedef unsigned char Bool;
typedef unsigned char UChar;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef int Int32;

#define True  ((Bool)1)
#define False ((Bool)0)

#define BZ_OK                0
#define BZ_STREAM_END        4
#define BZ_PARAM_ERROR       (-2)
#define BZ_MEM_ERROR         (-3)
#define BZ_DATA_ERROR        (-4)
#define BZ_DATA_ERROR_MAGIC  (-5)
#define BZ_UNEXPECTED_EOF    (-7)

#define BZ_MAX_ALPHA_SIZE    258
#define BZ_N_GROUPS          6
#define BZ_G_SIZE            50
#define BZ_MAX_SELECTORS     (2 + (900000 / BZ_G_SIZE))
#define MTFA_SIZE            4096
#define MTFL_SIZE            16

#define BZ_X_MAGIC_1         10
#define BZ_X_MAGIC_2         11
#define BZ_X_MAGIC_3         12
#define BZ_X_MAGIC_4         13
#define BZ_X_BLKHDR_1        14
#define BZ_X_BLKHDR_2        15
#define BZ_X_BLKHDR_3        16
#define BZ_X_BLKHDR_4        17
#define BZ_X_BLKHDR_5        18
#define BZ_X_BLKHDR_6        19
#define BZ_X_BCRC_1          20
#define BZ_X_BCRC_2          21
#define BZ_X_BCRC_3          22
#define BZ_X_BCRC_4          23
#define BZ_X_RANDBIT         24
#define BZ_X_ORIGPTR_1       25
#define BZ_X_ORIGPTR_2       26
#define BZ_X_ORIGPTR_3       27
#define BZ_X_MAPPING_1       28
#define BZ_X_MAPPING_2       29
#define BZ_X_SELECTOR_1      30
#define BZ_X_SELECTOR_2      31
#define BZ_X_SELECTOR_3      32
#define BZ_X_CODING_1        33
#define BZ_X_CODING_2        34
#define BZ_X_CODING_3        35
#define BZ_X_MTF_1           36
#define BZ_X_MTF_2           37
#define BZ_X_MTF_3           38
#define BZ_X_MTF_4           39
#define BZ_X_MTF_5           40
#define BZ_X_MTF_6           41
#define BZ_X_ENDHDR_2        42
#define BZ_X_ENDHDR_3        43
#define BZ_X_ENDHDR_4        44
#define BZ_X_ENDHDR_5        45
#define BZ_X_ENDHDR_6        46
#define BZ_X_CCRC_1          47
#define BZ_X_CCRC_2          48
#define BZ_X_CCRC_3          49
#define BZ_X_CCRC_4          50
#define BZ_X_OUTPUT          2

#define BZ_HDR_B 0x42
#define BZ_HDR_Z 0x5a
#define BZ_HDR_h 0x68
#define BZ_HDR_0 0x30

#define BZ_RUNA 0
#define BZ_RUNB 1

struct bz_stream
{
    char* next_in;
    unsigned int avail_in;
    unsigned int total_in_lo32;
    unsigned int total_in_hi32;

    char* next_out;
    unsigned int avail_out;
    unsigned int total_out_lo32;
    unsigned int total_out_hi32;

    void* state;

    void* (*bzalloc)(void*, int, int);
    void (*bzfree)(void*, void*);
    void* opaque;
};

struct DState
{
    bz_stream* strm;
    Int32      state;
    UChar      state_out_ch;
    Int32      state_out_len;
    Bool       blockRandomised;
    Int32      rNToGo;
    Int32      rTPos;

    UInt32     bsBuff;
    Int32      bsLive;

    Int32      blockSize100k;
    Bool       smallDecompress;
    Int32      currBlockNo;
    Int32      verbosity;

    Int32      origPtr;
    UInt32     tPos;
    Int32      k0;
    Int32      unzftab[256];
    Int32      nblock_used;
    Int32      cftab[257];
    Int32      cftabCopy[257];

    UInt32*    tt;
    UInt16*    ll16;
    UChar*     ll4;

    UInt32     storedBlockCRC;
    UInt32     storedCombinedCRC;
    UInt32     calculatedBlockCRC;
    UInt32     calculatedCombinedCRC;

    Int32      nInUse;
    Bool       inUse[256];
    Bool       inUse16[16];
    UChar      seqToUnseq[256];

    UChar      mtfa[MTFA_SIZE];
    Int32      mtfbase[256 / MTFL_SIZE];
    UChar      selector[BZ_MAX_SELECTORS];
    UChar      selectorMtf[BZ_MAX_SELECTORS];
    UChar      len[BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];

    Int32      limit[BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];
    Int32      base[BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];
    Int32      perm[BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];
    Int32      minLens[BZ_N_GROUPS];

    Int32      save_i;
    Int32      save_j;
    Int32      save_t;
    Int32      save_alphaSize;
    Int32      save_nGroups;
    Int32      save_nSelectors;
    Int32      save_EOB;
    Int32      save_groupNo;
    Int32      save_groupPos;
    Int32      save_nextSym;
    Int32      save_nblockMAX;
    Int32      save_nblock;
    Int32      save_es;
    Int32      save_N;
    Int32      save_curr;
    Int32      save_zt;
    Int32      save_zn;
    Int32      save_zvec;
    Int32      save_zj;
    Int32      save_gSel;
    Int32      save_gMinlen;
    Int32*     save_gLimit;
    Int32*     save_gBase;
    Int32*     save_gPerm;
};

static_assert(offsetof(DState, unzftab) == 0x44, "unzftab");
static_assert(offsetof(DState, cftab) == 0x448, "cftab");
static_assert(offsetof(DState, tt) == 0xc50, "tt");
static_assert(offsetof(DState, len) == 0xab70, "len");
static_assert(offsetof(DState, limit) == 0xb17c, "limit");
static_assert(offsetof(DState, base) == 0xc9ac, "base");
static_assert(offsetof(DState, perm) == 0xe1dc, "perm");
static_assert(offsetof(DState, minLens) == 0xfa0c, "minLens");
static_assert(offsetof(DState, save_i) == 0xfa24, "save_i");
static_assert(offsetof(DState, save_gPerm) == 0xfa88, "save_gPerm");

extern "C" Int32 BZ2_rNums_141714FC0[512];
extern "C" void BZ2_bz__AssertH__fail_14114E750(int errcode);
extern "C" Int32 BZ2_indexIntoF_14114E7B0(Int32 indx, Int32* cftab);
extern "C" void BZ2_hbCreateDecodeTables_141157F20(Int32* limit, Int32* base, Int32* perm, UChar* length, Int32 minLen, Int32 maxLen, Int32 alphaSize);
extern "C" FILE* GetStandardStream_1411AC5A8(unsigned index);
extern "C" int fprintf_1401DBCB0(FILE* stream, const char* fmt, ...);

#define AssertH(cond, errcode) { if (!(cond)) BZ2_bz__AssertH__fail_14114E750(errcode); }
#define VPrintf0(zf) fprintf_1401DBCB0(GetStandardStream_1411AC5A8(2), zf)
#define VPrintf1(zf,za1) fprintf_1401DBCB0(GetStandardStream_1411AC5A8(2), zf, za1)
#define BZALLOC(nnn) (strm->bzalloc)(strm->opaque, (nnn), 1)

#define BZ_RAND_INIT_MASK                                        \
   s->rNToGo = 0;                                                \
   s->rTPos  = 0;

#define BZ_RAND_MASK ((s->rNToGo == 1) ? 1 : 0)

#define BZ_RAND_UPD_MASK                                         \
   if (s->rNToGo == 0) {                                         \
      s->rNToGo = BZ2_rNums_141714FC0[s->rTPos];                 \
      s->rTPos++;                                                \
      if (s->rTPos == 512) s->rTPos = 0;                         \
   }                                                             \
   s->rNToGo--;

#define BZ_GET_SMALL(cccc)                                       \
   cccc = BZ2_indexIntoF_14114E7B0(s->tPos, s->cftab);           \
   s->tPos = GET_LL(s->tPos);

#define BZ_GET_FAST_C(cccc)                                      \
   c_tPos = s->tt[c_tPos];                                       \
   cccc = (UChar)(c_tPos & 0xff);                                \
   c_tPos >>= 8;

#define SET_LL4(i, n)                                            \
   { if (((i) & 0x1) == 0)                                       \
        s->ll4[(i) >> 1] = (s->ll4[(i) >> 1] & 0xf0) | (n); else \
        s->ll4[(i) >> 1] = (s->ll4[(i) >> 1] & 0x0f) | ((n) << 4); \
   }

#define SET_LL(i, n)                                             \
   { s->ll16[i] = (UInt16)(n & 0x0000ffff);                      \
     SET_LL4(i, n >> 16);                                        \
   }

#define GET_LL4(i)                                               \
   ((((UInt32)(s->ll4[(i) >> 1])) >> (((i) << 2) & 0x4)) & 0xF)

#define GET_LL(i)                                                \
   (((UInt32)s->ll16[i]) | (GET_LL4(i) << 16))

#define RETURN(rrr)                                              \
   { retVal = rrr; goto save_state_and_return; }

#define GET_BITS(lll, vvv, nnn)                                  \
   case lll: s->state = lll;                                     \
   while (True) {                                                \
      if (s->bsLive >= nnn) {                                    \
         UInt32 v;                                               \
         v = (s->bsBuff >> (s->bsLive - nnn)) & ((1 << nnn) - 1);\
         s->bsLive -= nnn;                                       \
         vvv = v;                                                \
         break;                                                  \
      }                                                          \
      if (s->strm->avail_in == 0) RETURN(BZ_OK);                 \
      s->bsBuff = (s->bsBuff << 8) | ((UInt32)(*((UChar*)(s->strm->next_in)))); \
      s->bsLive += 8;                                            \
      s->strm->next_in++;                                        \
      s->strm->avail_in--;                                       \
      s->strm->total_in_lo32++;                                  \
      if (s->strm->total_in_lo32 == 0)                           \
         s->strm->total_in_hi32++;                               \
   }

#define GET_UCHAR(lll, uuu) GET_BITS(lll, uuu, 8)
#define GET_BIT(lll, uuu)   GET_BITS(lll, uuu, 1)

#define GET_MTF_VAL(label1, label2, lval)                        \
{                                                                \
   if (groupPos == 0) {                                          \
      groupNo++;                                                 \
      if (groupNo >= nSelectors) RETURN(BZ_DATA_ERROR);          \
      groupPos = BZ_G_SIZE;                                      \
      gSel = s->selector[groupNo];                               \
      gMinlen = s->minLens[gSel];                                \
      gLimit = &(s->limit[gSel][0]);                             \
      gPerm = &(s->perm[gSel][0]);                               \
      gBase = &(s->base[gSel][0]);                               \
   }                                                             \
   groupPos--;                                                   \
   zn = gMinlen;                                                 \
   GET_BITS(label1, zvec, zn);                                   \
   while (1) {                                                   \
      if (zn > 20) RETURN(BZ_DATA_ERROR);                        \
      if (zvec <= gLimit[zn]) break;                             \
      zn++;                                                      \
      GET_BIT(label2, zj);                                       \
      zvec = (zvec << 1) | zj;                                   \
   };                                                            \
   if (zvec - gBase[zn] < 0 || zvec - gBase[zn] >= BZ_MAX_ALPHA_SIZE) \
      RETURN(BZ_DATA_ERROR);                                     \
   lval = gPerm[zvec - gBase[zn]];                               \
}

static FORCEINLINE void makeMaps_d(DState* s)
{
    Int32 i;
    s->nInUse = 0;
    for (i = 0; i < 256; i++)
        if (s->inUse[i]) {
            s->seqToUnseq[s->nInUse] = (UChar)i;
            s->nInUse++;
        }
}

} // namespace Bz2Decompress_141153130

// @decomp va=0x141153130 symbol=BZ2_decompress_141153130 status=cleaned name=BZ2_decompress subsys=thirdparty_libs
extern "C" DECOMP_NOINLINE int BZ2_decompress_141153130(Bz2Decompress_141153130::DState* s)
{
    using namespace Bz2Decompress_141153130;
    UChar  uc;
    Int32  retVal;
    Int32  minLen, maxLen;
    bz_stream* strm = s->strm;

    Int32  i;
    Int32  j;
    Int32  t;
    Int32  alphaSize;
    Int32  nGroups;
    Int32  nSelectors;
    Int32  EOB;
    Int32  groupNo;
    Int32  groupPos;
    Int32  nextSym;
    Int32  nblockMAX;
    Int32  nblock;
    Int32  es;
    Int32  N;
    Int32  curr;
    Int32  zt;
    Int32  zn;
    Int32  zvec;
    Int32  zj;
    Int32  gSel;
    Int32  gMinlen;
    Int32* gLimit;
    Int32* gBase;
    Int32* gPerm;

    if (s->state == BZ_X_MAGIC_1) {
        s->save_i           = 0;
        s->save_j           = 0;
        s->save_t           = 0;
        s->save_alphaSize   = 0;
        s->save_nGroups     = 0;
        s->save_nSelectors  = 0;
        s->save_EOB         = 0;
        s->save_groupNo     = 0;
        s->save_groupPos    = 0;
        s->save_nextSym     = 0;
        s->save_nblockMAX   = 0;
        s->save_nblock      = 0;
        s->save_es          = 0;
        s->save_N           = 0;
        s->save_curr        = 0;
        s->save_zt          = 0;
        s->save_zn          = 0;
        s->save_zvec        = 0;
        s->save_zj          = 0;
        s->save_gSel        = 0;
        s->save_gMinlen     = 0;
        s->save_gLimit      = NULL;
        s->save_gBase       = NULL;
        s->save_gPerm       = NULL;
    }

    i           = s->save_i;
    j           = s->save_j;
    t           = s->save_t;
    alphaSize   = s->save_alphaSize;
    nGroups     = s->save_nGroups;
    nSelectors  = s->save_nSelectors;
    EOB         = s->save_EOB;
    groupNo     = s->save_groupNo;
    groupPos    = s->save_groupPos;
    nextSym     = s->save_nextSym;
    nblockMAX   = s->save_nblockMAX;
    nblock      = s->save_nblock;
    es          = s->save_es;
    N           = s->save_N;
    curr        = s->save_curr;
    zt          = s->save_zt;
    zn          = s->save_zn;
    zvec        = s->save_zvec;
    zj          = s->save_zj;
    gSel        = s->save_gSel;
    gMinlen     = s->save_gMinlen;
    gLimit      = s->save_gLimit;
    gBase       = s->save_gBase;
    gPerm       = s->save_gPerm;

    retVal = BZ_OK;

    switch (s->state) {
        GET_UCHAR(BZ_X_MAGIC_1, uc);
        if (uc != BZ_HDR_B) RETURN(BZ_DATA_ERROR_MAGIC);

        GET_UCHAR(BZ_X_MAGIC_2, uc);
        if (uc != BZ_HDR_Z) RETURN(BZ_DATA_ERROR_MAGIC);

        GET_UCHAR(BZ_X_MAGIC_3, uc);
        if (uc != BZ_HDR_h) RETURN(BZ_DATA_ERROR_MAGIC);

        GET_BITS(BZ_X_MAGIC_4, s->blockSize100k, 8);
        if (s->blockSize100k < (BZ_HDR_0 + 1) || s->blockSize100k > (BZ_HDR_0 + 9))
            RETURN(BZ_DATA_ERROR_MAGIC);
        s->blockSize100k -= BZ_HDR_0;

        if (s->smallDecompress) {
            s->ll16 = (UInt16*)BZALLOC(s->blockSize100k * 100000 * sizeof(UInt16));
            s->ll4  = (UChar*)BZALLOC(((1 + s->blockSize100k * 100000) >> 1) * sizeof(UChar));
            if (s->ll16 == NULL || s->ll4 == NULL) RETURN(BZ_MEM_ERROR);
        } else {
            s->tt = (UInt32*)BZALLOC(s->blockSize100k * 100000 * sizeof(Int32));
            if (s->tt == NULL) RETURN(BZ_MEM_ERROR);
        }

        GET_UCHAR(BZ_X_BLKHDR_1, uc);

        if (uc == 0x17) goto endhdr_2;
        if (uc != 0x31) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_BLKHDR_2, uc);
        if (uc != 0x41) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_BLKHDR_3, uc);
        if (uc != 0x59) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_BLKHDR_4, uc);
        if (uc != 0x26) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_BLKHDR_5, uc);
        if (uc != 0x53) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_BLKHDR_6, uc);
        if (uc != 0x59) RETURN(BZ_DATA_ERROR);

        s->currBlockNo++;
        if (s->verbosity >= 2)
            VPrintf1("\n    [%d: huff+mtf ", s->currBlockNo);

        s->storedBlockCRC = 0;
        GET_UCHAR(BZ_X_BCRC_1, uc);
        s->storedBlockCRC = (s->storedBlockCRC << 8) | ((UInt32)uc);
        GET_UCHAR(BZ_X_BCRC_2, uc);
        s->storedBlockCRC = (s->storedBlockCRC << 8) | ((UInt32)uc);
        GET_UCHAR(BZ_X_BCRC_3, uc);
        s->storedBlockCRC = (s->storedBlockCRC << 8) | ((UInt32)uc);
        GET_UCHAR(BZ_X_BCRC_4, uc);
        s->storedBlockCRC = (s->storedBlockCRC << 8) | ((UInt32)uc);

        GET_BITS(BZ_X_RANDBIT, s->blockRandomised, 1);

        s->origPtr = 0;
        GET_UCHAR(BZ_X_ORIGPTR_1, uc);
        s->origPtr = (s->origPtr << 8) | ((Int32)uc);
        GET_UCHAR(BZ_X_ORIGPTR_2, uc);
        s->origPtr = (s->origPtr << 8) | ((Int32)uc);
        GET_UCHAR(BZ_X_ORIGPTR_3, uc);
        s->origPtr = (s->origPtr << 8) | ((Int32)uc);

        if (s->origPtr < 0)
            RETURN(BZ_DATA_ERROR);
        if (s->origPtr > 10 + 100000 * s->blockSize100k)
            RETURN(BZ_DATA_ERROR);

        for (i = 0; i < 16; i++) {
            GET_BIT(BZ_X_MAPPING_1, uc);
            if (uc == 1)
                s->inUse16[i] = True;
            else
                s->inUse16[i] = False;
        }

        for (i = 0; i < 256; i++) s->inUse[i] = False;

        for (i = 0; i < 16; i++)
            if (s->inUse16[i])
                for (j = 0; j < 16; j++) {
                    GET_BIT(BZ_X_MAPPING_2, uc);
                    if (uc == 1) s->inUse[i * 16 + j] = True;
                }
        makeMaps_d(s);
        if (s->nInUse == 0) RETURN(BZ_DATA_ERROR);
        alphaSize = s->nInUse + 2;

        GET_BITS(BZ_X_SELECTOR_1, nGroups, 3);
        if (nGroups < 2 || nGroups > 6) RETURN(BZ_DATA_ERROR);
        GET_BITS(BZ_X_SELECTOR_2, nSelectors, 15);
        if (nSelectors < 1) RETURN(BZ_DATA_ERROR);
        for (i = 0; i < nSelectors; i++) {
            j = 0;
            while (True) {
                GET_BIT(BZ_X_SELECTOR_3, uc);
                if (uc == 0) break;
                j++;
                if (j >= nGroups) RETURN(BZ_DATA_ERROR);
            }
            s->selectorMtf[i] = (UChar)j;
        }

        {
            UChar pos[BZ_N_GROUPS], tmp, v;
            for (v = 0; v < nGroups; v++) pos[v] = v;

            for (i = 0; i < nSelectors; i++) {
                v = s->selectorMtf[i];
                tmp = pos[v];
                while (v > 0) { pos[v] = pos[v - 1]; v--; }
                pos[0] = tmp;
                s->selector[i] = tmp;
            }
        }

        for (t = 0; t < nGroups; t++) {
            GET_BITS(BZ_X_CODING_1, curr, 5);
            for (i = 0; i < alphaSize; i++) {
                while (True) {
                    if (curr < 1 || curr > 20) RETURN(BZ_DATA_ERROR);
                    GET_BIT(BZ_X_CODING_2, uc);
                    if (uc == 0) break;
                    GET_BIT(BZ_X_CODING_3, uc);
                    if (uc == 0) curr++; else curr--;
                }
                s->len[t][i] = (UChar)curr;
            }
        }

        for (t = 0; t < nGroups; t++) {
            minLen = 32;
            maxLen = 0;
            for (i = 0; i < alphaSize; i++) {
                if (s->len[t][i] > maxLen) maxLen = s->len[t][i];
                if (s->len[t][i] < minLen) minLen = s->len[t][i];
            }
            BZ2_hbCreateDecodeTables_141157F20(
                &(s->limit[t][0]),
                &(s->base[t][0]),
                &(s->perm[t][0]),
                &(s->len[t][0]),
                minLen, maxLen, alphaSize);
            s->minLens[t] = minLen;
        }

        EOB      = s->nInUse + 1;
        nblockMAX = 100000 * s->blockSize100k;
        groupNo  = -1;
        groupPos = 0;

        for (i = 0; i <= 255; i++) s->unzftab[i] = 0;

        {
            Int32 ii, jj, kk;
            kk = MTFA_SIZE - 1;
            for (ii = 256 / MTFL_SIZE - 1; ii >= 0; ii--) {
                for (jj = MTFL_SIZE - 1; jj >= 0; jj--) {
                    s->mtfa[kk] = (UChar)(ii * MTFL_SIZE + jj);
                    kk--;
                }
                s->mtfbase[ii] = kk + 1;
            }
        }

        nblock = 0;
        GET_MTF_VAL(BZ_X_MTF_1, BZ_X_MTF_2, nextSym);

        while (True) {
            if (nextSym == EOB) break;

            if (nextSym == BZ_RUNA || nextSym == BZ_RUNB) {
                es = -1;
                N = 1;
                do {
                    if (nextSym == BZ_RUNA) es = es + (0 + 1) * N; else
                    if (nextSym == BZ_RUNB) es = es + (1 + 1) * N;
                    N = N * 2;
                    GET_MTF_VAL(BZ_X_MTF_3, BZ_X_MTF_4, nextSym);
                } while (nextSym == BZ_RUNA || nextSym == BZ_RUNB);

                es++;
                uc = s->seqToUnseq[s->mtfa[s->mtfbase[0]]];
                s->unzftab[uc] += es;

                if (s->smallDecompress)
                    while (es > 0) {
                        if (nblock >= nblockMAX) RETURN(BZ_DATA_ERROR);
                        s->ll16[nblock] = (UInt16)uc;
                        nblock++;
                        es--;
                    }
                else
                    while (es > 0) {
                        if (nblock >= nblockMAX) RETURN(BZ_DATA_ERROR);
                        s->tt[nblock] = (UInt32)uc;
                        nblock++;
                        es--;
                    };

                continue;
            } else {
                if (nblock >= nblockMAX) RETURN(BZ_DATA_ERROR);

                {
                    Int32 ii, lno, off;
                    UInt32 nn;
                    nn = (UInt32)(nextSym - 1);

                    if (nn < MTFL_SIZE) {
                        Int32 pp = s->mtfbase[0];
                        uc = s->mtfa[pp + nn];
                        while (nn > 3) {
                            Int32 z = pp + nn;
                            UChar* end = z + s->mtfa;
                            s->mtfa[(z)]   = s->mtfa[(z) - 1];
                            s->mtfa[(z)-1] = s->mtfa[(z) - 2];
                            s->mtfa[(z)-2] = s->mtfa[(z) - 3];
                            end[-3] = end[-4];
                            nn -= 4;
                        }
                        while (nn > 0) {
                            s->mtfa[(pp + nn)] = s->mtfa[(pp + nn) - 1];
                            nn--;
                        }
                        s->mtfa[pp] = uc;
                    } else {
                        lno = nn / MTFL_SIZE;
                        off = nn % MTFL_SIZE;
                        Int32 pp = s->mtfbase[lno] + off;
                        uc = s->mtfa[pp];
                        while (pp > s->mtfbase[lno]) {
                            s->mtfa[pp] = s->mtfa[pp - 1]; pp--;
                        }
                        s->mtfbase[lno]++;
                        while (lno > 0) {
                            s->mtfbase[lno]--;
                            s->mtfa[s->mtfbase[lno]] = s->mtfa[s->mtfbase[lno - 1] + MTFL_SIZE - 1];
                            lno--;
                        }
                        s->mtfbase[0]--;
                        s->mtfa[s->mtfbase[0]] = uc;
                        if (s->mtfbase[0] == 0) {
                            Int32 kk = MTFA_SIZE - 1;
                            for (ii = 256 / MTFL_SIZE - 1; ii >= 0; ii--) {
                                Int32 jj;
                                for (jj = MTFL_SIZE - 1; jj >= 0; jj--) {
                                    s->mtfa[kk] = s->mtfa[s->mtfbase[ii] + jj];
                                    kk--;
                                }
                                s->mtfbase[ii] = kk + 1;
                            }
                        }
                    }
                }

                s->unzftab[s->seqToUnseq[uc]]++;
                if (s->smallDecompress)
                    s->ll16[nblock] = (UInt16)(s->seqToUnseq[uc]); else
                    s->tt[nblock]   = (UInt32)(s->seqToUnseq[uc]);
                nblock++;

                GET_MTF_VAL(BZ_X_MTF_5, BZ_X_MTF_6, nextSym);
                continue;
            }
        }

        if (s->origPtr < 0 || s->origPtr >= nblock)
            RETURN(BZ_DATA_ERROR);

        s->state_out_len = 0;
        s->state_out_ch  = 0;
        s->calculatedBlockCRC = 0xffffffffL;
        s->state = BZ_X_OUTPUT;
        if (s->verbosity >= 2) VPrintf0("rt+rld");

        s->cftab[0] = 0;
        for (i = 1; i <= 256; i++) s->cftab[i] = s->unzftab[i - 1];
        for (i = 1; i <= 256; i++) s->cftab[i] += s->cftab[i - 1];

        if (s->smallDecompress) {
            for (i = 0; i <= 256; i++) s->cftabCopy[i] = s->cftab[i];

            for (i = 0; i < nblock; i++) {
                uc = (UChar)(s->ll16[i]);
                SET_LL(i, s->cftabCopy[uc]);
                s->cftabCopy[uc]++;
            }

            i = s->origPtr;
            j = GET_LL(i);
            do {
                Int32 tmp = GET_LL(j);
                SET_LL(j, i);
                i = j;
                j = tmp;
            } while (i != s->origPtr);

            s->tPos = s->origPtr;
            s->nblock_used = 0;
            if (s->blockRandomised) {
                BZ_RAND_INIT_MASK;
                BZ_GET_SMALL(s->k0); s->nblock_used++;
                BZ_RAND_UPD_MASK; s->k0 ^= BZ_RAND_MASK;
            } else {
                BZ_GET_SMALL(s->k0); s->nblock_used++;
            }
        } else {
            for (i = 0; i < nblock; i++) {
                uc = (UChar)(s->tt[i] & 0xff);
                s->tt[s->cftab[uc]] |= (i << 8);
                s->cftab[uc]++;
            }

            s->tPos = s->tt[s->origPtr] >> 8;
            s->nblock_used = 0;
            if (s->blockRandomised) {
                BZ_RAND_INIT_MASK;
                {
                    UInt32 c_tPos = s->tPos;
                    BZ_GET_FAST_C(s->k0); s->nblock_used++;
                    s->tPos = c_tPos;
                }
                BZ_RAND_UPD_MASK; s->k0 ^= BZ_RAND_MASK;
            } else {
                UInt32 c_tPos = s->tPos;
                BZ_GET_FAST_C(s->k0); s->nblock_used++;
                s->tPos = c_tPos;
            }
        }
        RETURN(BZ_OK);

    endhdr_2:
        GET_UCHAR(BZ_X_ENDHDR_2, uc);
        if (uc != 0x72) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_ENDHDR_3, uc);
        if (uc != 0x45) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_ENDHDR_4, uc);
        if (uc != 0x38) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_ENDHDR_5, uc);
        if (uc != 0x50) RETURN(BZ_DATA_ERROR);
        GET_UCHAR(BZ_X_ENDHDR_6, uc);
        if (uc != 0x90) RETURN(BZ_DATA_ERROR);

        s->storedCombinedCRC = 0;
        GET_UCHAR(BZ_X_CCRC_1, uc);
        s->storedCombinedCRC = (s->storedCombinedCRC << 8) | ((UInt32)uc);
        GET_UCHAR(BZ_X_CCRC_2, uc);
        s->storedCombinedCRC = (s->storedCombinedCRC << 8) | ((UInt32)uc);
        GET_UCHAR(BZ_X_CCRC_3, uc);
        s->storedCombinedCRC = (s->storedCombinedCRC << 8) | ((UInt32)uc);
        GET_UCHAR(BZ_X_CCRC_4, uc);
        s->storedCombinedCRC = (s->storedCombinedCRC << 8) | ((UInt32)uc);

        s->state = 1;
        RETURN(BZ_STREAM_END);

        default: AssertH(False, 4001);
    }

    AssertH(False, 4002);

save_state_and_return:
    s->save_i           = i;
    s->save_j           = j;
    s->save_t           = t;
    s->save_alphaSize   = alphaSize;
    s->save_nGroups     = nGroups;
    s->save_nSelectors  = nSelectors;
    s->save_EOB         = EOB;
    s->save_groupNo     = groupNo;
    s->save_groupPos    = groupPos;
    s->save_nextSym     = nextSym;
    s->save_nblockMAX   = nblockMAX;
    s->save_nblock      = nblock;
    s->save_es          = es;
    s->save_N           = N;
    s->save_curr        = curr;
    s->save_zt          = zt;
    s->save_zn          = zn;
    s->save_zvec        = zvec;
    s->save_zj          = zj;
    s->save_gSel        = gSel;
    s->save_gMinlen     = gMinlen;
    s->save_gLimit      = gLimit;
    s->save_gBase       = gBase;
    s->save_gPerm       = gPerm;
    return retVal;
}
