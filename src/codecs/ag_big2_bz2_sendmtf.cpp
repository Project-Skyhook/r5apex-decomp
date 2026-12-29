// bzip2 1.0.6 sendMTFValues (compress.c).
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <stdio.h>

namespace Bz2Compress_14114FF20 {

typedef unsigned char Bool;
typedef unsigned char UChar;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef int Int32;

#define BZ_MAX_ALPHA_SIZE 258
#define BZ_MAX_CODE_LEN   23
#define BZ_N_GROUPS       6
#define BZ_G_SIZE         50
#define BZ_N_ITERS        4
#define BZ_MAX_SELECTORS  (2 + (900000 / BZ_G_SIZE))
#define BZ_LESSER_ICOST   0
#define BZ_GREATER_ICOST  15

#define True  ((Bool)1)
#define False ((Bool)0)

struct EState
{
    u8 pad00[0x48];
    UInt16* mtfv;                                   // +0x48
    UChar* zbits;                                   // +0x50
    u8 pad58[0x14];
    Int32 nblock;                                   // +0x6c
    Int32 pad70;
    Int32 numZ;                                     // +0x74
    Int32 pad78;
    Int32 nInUse;                                   // +0x7c
    Bool inUse[256];                                // +0x80
    u8 pad180[0x100];
    UInt32 bsBuff;                                  // +0x280
    Int32 bsLive;                                   // +0x284
    u8 pad288[0x08];
    Int32 verbosity;                                // +0x290
    u8 pad294[0x08];
    Int32 nMTF;                                     // +0x29c
    Int32 mtfFreq[BZ_MAX_ALPHA_SIZE];               // +0x2a0
    UChar selector[BZ_MAX_SELECTORS];               // +0x6a8
    UChar selectorMtf[BZ_MAX_SELECTORS];            // +0x4cfa
    UChar len[BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];      // +0x934c
    Int32 code[BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];     // +0x9958
    Int32 rfreq[BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];    // +0xb188
    UInt32 len_pack[BZ_MAX_ALPHA_SIZE][4];          // +0xc9b8
};

static_assert(offsetof(EState, len) == 0x934c, "len");
static_assert(offsetof(EState, rfreq) == 0xb188, "rfreq");
static_assert(offsetof(EState, len_pack) == 0xc9b8, "len_pack");

extern "C" void BZ2_bz__AssertH__fail_14114E750(int errcode);
extern "C" void BZ2_hbAssignCodes_141157ED0(Int32* code, UChar* length, Int32 minLen, Int32 maxLen, Int32 alphaSize);
extern "C" void BZ2_hbMakeCodeLengths_141158200(UChar* len, Int32* freq, Int32 alphaSize, Int32 maxLen);
extern "C" int fprintf_1401DBCB0(FILE* stream, const char* fmt, ...);

#define AssertH(cond, errcode) { if (!(cond)) BZ2_bz__AssertH__fail_14114E750(errcode); }
#define VPrintf0(zf) fprintf_1401DBCB0(::__acrt_iob_func(2), zf)
#define VPrintf1(zf,za1) fprintf_1401DBCB0(::__acrt_iob_func(2), zf, za1)
#define VPrintf2(zf,za1,za2) fprintf_1401DBCB0(::__acrt_iob_func(2), zf, za1, za2)
#define VPrintf3(zf,za1,za2,za3) fprintf_1401DBCB0(::__acrt_iob_func(2), zf, za1, za2, za3)
#define VPrintf5(zf,za1,za2,za3,za4,za5) fprintf_1401DBCB0(::__acrt_iob_func(2), zf, za1, za2, za3, za4, za5)

static FORCEINLINE void bsW(EState* s, Int32 n, UInt32 v)
{
    while (s->bsLive >= 8) {
        s->zbits[s->numZ] = (UChar)(s->bsBuff >> 24);
        s->numZ++;
        s->bsBuff <<= 8;
        s->bsLive -= 8;
    }
    s->bsBuff |= (v << (32 - s->bsLive - n));
    s->bsLive += n;
}

} // namespace Bz2Compress_14114FF20

// @decomp va=0x14114ff20 symbol=BZ2_sendMTFValues_14114FF20 status=cleaned name=sub_14114ff20 subsys=thirdparty_libs
extern "C" DECOMP_NOINLINE void BZ2_sendMTFValues_14114FF20(Bz2Compress_14114FF20::EState* s)
{
    using namespace Bz2Compress_14114FF20;
    Int32 v, t, i, j, gs, ge, totc, bt, bc, iter;
    Int32 nSelectors, alphaSize, minLen, maxLen, selCtr;
    Int32 nGroups, nBytes;

    UInt16 cost[BZ_N_GROUPS];
    Int32 fave[BZ_N_GROUPS];
    UInt16* mtfv = s->mtfv;

    if (s->verbosity >= 3)
        VPrintf3("      %d in block, %d after MTF & 1-2 coding, %d+2 syms in use\n",
                 s->nblock, s->nMTF, s->nInUse);

    alphaSize = s->nInUse + 2;
    for (t = 0; t < BZ_N_GROUPS; t++)
        for (v = 0; v < alphaSize; v++)
            s->len[t][v] = BZ_GREATER_ICOST;

    AssertH(s->nMTF > 0, 3001);
    if (s->nMTF < 200)       nGroups = 2;
    else if (s->nMTF < 600)  nGroups = 3;
    else if (s->nMTF < 1200) nGroups = 4;
    else if (s->nMTF < 2400) nGroups = 5;
    else                     nGroups = 6;

    {
        Int32 nPart, remF, tFreq, aFreq;

        nPart = nGroups;
        remF  = s->nMTF;
        gs = 0;
        while (nPart > 0) {
            tFreq = remF / nPart;
            ge = gs - 1;
            aFreq = 0;
            while (aFreq < tFreq && ge < alphaSize - 1) {
                ge++;
                aFreq += s->mtfFreq[ge];
            }

            if (ge > gs
                && nPart != nGroups && nPart != 1
                && ((nGroups - nPart) % 2 == 1)) {
                aFreq -= s->mtfFreq[ge];
                ge--;
            }

            if (s->verbosity >= 3)
                VPrintf5("      initial group %d, [%d .. %d], has %d syms (%4.1f%%)\n",
                         nPart, gs, ge, aFreq,
                         (100.0 * (float)aFreq) / (float)(s->nMTF));

            for (v = 0; v < alphaSize; v++)
                if (v >= gs && v <= ge)
                    s->len[nPart - 1][v] = BZ_LESSER_ICOST;
                else
                    s->len[nPart - 1][v] = BZ_GREATER_ICOST;

            nPart--;
            gs = ge + 1;
            remF -= aFreq;
        }
    }

    for (iter = 0; iter < BZ_N_ITERS; iter++) {
        for (t = 0; t < nGroups; t++) fave[t] = 0;

        for (t = 0; t < nGroups; t++)
            for (v = 0; v < alphaSize; v++)
                s->rfreq[t][v] = 0;

        if (nGroups == 6) {
            for (v = 0; v < alphaSize; v++) {
                s->len_pack[v][0] = (s->len[1][v] << 16) | s->len[0][v];
                s->len_pack[v][1] = (s->len[3][v] << 16) | s->len[2][v];
                s->len_pack[v][2] = (s->len[5][v] << 16) | s->len[4][v];
            }
        }

        nSelectors = 0;
        totc = 0;
        gs = 0;
        while (True) {
            if (gs >= s->nMTF) break;
            ge = gs + BZ_G_SIZE - 1;
            if (ge >= s->nMTF) ge = s->nMTF - 1;

            for (t = 0; t < nGroups; t++) cost[t] = 0;

            if (nGroups == 6 && 50 == ge - gs + 1) {
                register UInt32 cost01, cost23, cost45;
                register UInt16 icv;
                cost01 = cost23 = cost45 = 0;

#define BZ_ITER(nn)                     \
                icv = mtfv[gs + (nn)];  \
                cost01 += s->len_pack[icv][0]; \
                cost23 += s->len_pack[icv][1]; \
                cost45 += s->len_pack[icv][2];

                BZ_ITER(0);  BZ_ITER(1);  BZ_ITER(2);  BZ_ITER(3);  BZ_ITER(4);
                BZ_ITER(5);  BZ_ITER(6);  BZ_ITER(7);  BZ_ITER(8);  BZ_ITER(9);
                BZ_ITER(10); BZ_ITER(11); BZ_ITER(12); BZ_ITER(13); BZ_ITER(14);
                BZ_ITER(15); BZ_ITER(16); BZ_ITER(17); BZ_ITER(18); BZ_ITER(19);
                BZ_ITER(20); BZ_ITER(21); BZ_ITER(22); BZ_ITER(23); BZ_ITER(24);
                BZ_ITER(25); BZ_ITER(26); BZ_ITER(27); BZ_ITER(28); BZ_ITER(29);
                BZ_ITER(30); BZ_ITER(31); BZ_ITER(32); BZ_ITER(33); BZ_ITER(34);
                BZ_ITER(35); BZ_ITER(36); BZ_ITER(37); BZ_ITER(38); BZ_ITER(39);
                BZ_ITER(40); BZ_ITER(41); BZ_ITER(42); BZ_ITER(43); BZ_ITER(44);
                BZ_ITER(45); BZ_ITER(46); BZ_ITER(47); BZ_ITER(48); BZ_ITER(49);
#undef BZ_ITER

                cost[0] = cost01 & 0xffff; cost[1] = cost01 >> 16;
                cost[2] = cost23 & 0xffff; cost[3] = cost23 >> 16;
                cost[4] = cost45 & 0xffff; cost[5] = cost45 >> 16;
            } else {
                for (i = gs; i <= ge; i++) {
                    UInt16 icv = mtfv[i];
                    for (t = 0; t < nGroups; t++) cost[t] += s->len[t][icv];
                }
            }

            bc = 999999999; bt = -1;
            for (t = 0; t < nGroups; t++)
                if (cost[t] < bc) { bc = cost[t]; bt = t; }
            totc += bc;
            fave[bt]++;
            s->selector[nSelectors] = (UChar)bt;
            nSelectors++;

            if (nGroups == 6 && 50 == ge - gs + 1) {
#define BZ_ITUR(nn) s->rfreq[bt][mtfv[gs + (nn)]]++
                BZ_ITUR(0);  BZ_ITUR(1);  BZ_ITUR(2);  BZ_ITUR(3);  BZ_ITUR(4);
                BZ_ITUR(5);  BZ_ITUR(6);  BZ_ITUR(7);  BZ_ITUR(8);  BZ_ITUR(9);
                BZ_ITUR(10); BZ_ITUR(11); BZ_ITUR(12); BZ_ITUR(13); BZ_ITUR(14);
                BZ_ITUR(15); BZ_ITUR(16); BZ_ITUR(17); BZ_ITUR(18); BZ_ITUR(19);
                BZ_ITUR(20); BZ_ITUR(21); BZ_ITUR(22); BZ_ITUR(23); BZ_ITUR(24);
                BZ_ITUR(25); BZ_ITUR(26); BZ_ITUR(27); BZ_ITUR(28); BZ_ITUR(29);
                BZ_ITUR(30); BZ_ITUR(31); BZ_ITUR(32); BZ_ITUR(33); BZ_ITUR(34);
                BZ_ITUR(35); BZ_ITUR(36); BZ_ITUR(37); BZ_ITUR(38); BZ_ITUR(39);
                BZ_ITUR(40); BZ_ITUR(41); BZ_ITUR(42); BZ_ITUR(43); BZ_ITUR(44);
                BZ_ITUR(45); BZ_ITUR(46); BZ_ITUR(47); BZ_ITUR(48); BZ_ITUR(49);
#undef BZ_ITUR
            } else {
                for (i = gs; i <= ge; i++)
                    s->rfreq[bt][mtfv[i]]++;
            }

            gs = ge + 1;
        }

        if (s->verbosity >= 3) {
            VPrintf2("      pass %d: size is %d, grp uses are ", iter + 1, totc / 8);
            for (t = 0; t < nGroups; t++)
                VPrintf1("%d ", fave[t]);
            VPrintf0("\n");
        }

        for (t = 0; t < nGroups; t++)
            BZ2_hbMakeCodeLengths_141158200(&s->len[t][0], &s->rfreq[t][0], alphaSize, 20);
    }

    AssertH(nGroups < 8, 3002);
    AssertH(nSelectors < 32768 && nSelectors <= BZ_MAX_SELECTORS, 3003);

    {
        UChar pos[BZ_N_GROUPS], ll_i, tmp2, tmp;
        for (i = 0; i < nGroups; i++) pos[i] = (UChar)i;
        for (i = 0; i < nSelectors; i++) {
            ll_i = s->selector[i];
            j = 0;
            tmp = pos[j];
            while (ll_i != tmp) {
                j++;
                tmp2 = tmp;
                tmp = pos[j];
                pos[j] = tmp2;
            }
            pos[0] = tmp;
            s->selectorMtf[i] = (UChar)j;
        }
    }

    for (t = 0; t < nGroups; t++) {
        minLen = 32;
        maxLen = 0;
        for (i = 0; i < alphaSize; i++) {
            if (s->len[t][i] > maxLen) maxLen = s->len[t][i];
            if (s->len[t][i] < minLen) minLen = s->len[t][i];
        }
        AssertH(!(maxLen > 20), 3004);
        AssertH(!(minLen < 1),  3005);
        BZ2_hbAssignCodes_141157ED0(&s->code[t][0], &s->len[t][0], minLen, maxLen, alphaSize);
    }

    {
        Bool inUse16[16];
        for (i = 0; i < 16; i++) {
            inUse16[i] = False;
            for (j = 0; j < 16; j++)
                if (s->inUse[i * 16 + j]) inUse16[i] = True;
        }

        nBytes = s->numZ;
        for (i = 0; i < 16; i++) {
            if (inUse16[i]) { bsW(s, 1, 1); } else { bsW(s, 1, 0); }
        }

        for (i = 0; i < 16; i++)
            if (inUse16[i])
                for (j = 0; j < 16; j++) {
                    if (s->inUse[i * 16 + j]) { bsW(s, 1, 1); } else { bsW(s, 1, 0); }
                }

        if (s->verbosity >= 3)
            VPrintf1("      bytes: mapping %d, ", s->numZ - nBytes);
    }

    nBytes = s->numZ;
    bsW(s, 3, nGroups);
    bsW(s, 15, nSelectors);
    for (i = 0; i < nSelectors; i++) {
        for (j = 0; j < s->selectorMtf[i]; j++) bsW(s, 1, 1);
        bsW(s, 1, 0);
    }
    if (s->verbosity >= 3)
        VPrintf1("selectors %d, ", s->numZ - nBytes);

    nBytes = s->numZ;
    for (t = 0; t < nGroups; t++) {
        Int32 curr = s->len[t][0];
        bsW(s, 5, curr);
        for (i = 0; i < alphaSize; i++) {
            while (curr < s->len[t][i]) { bsW(s, 2, 2); curr++; }
            while (curr > s->len[t][i]) { bsW(s, 2, 3); curr--; }
            bsW(s, 1, 0);
        }
    }
    if (s->verbosity >= 3)
        VPrintf1("code lengths %d, ", s->numZ - nBytes);

    nBytes = s->numZ;
    selCtr = 0;
    gs = 0;
    while (True) {
        if (gs >= s->nMTF) break;
        ge = gs + BZ_G_SIZE - 1;
        if (ge >= s->nMTF) ge = s->nMTF - 1;
        AssertH(s->selector[selCtr] < nGroups, 3006);

        if (nGroups == 6 && 50 == ge - gs + 1) {
            UInt16 mtfv_i;
            UChar* s_len_sel_selCtr = &(s->len[s->selector[selCtr]][0]);
            Int32* s_code_sel_selCtr = &(s->code[s->selector[selCtr]][0]);

#define BZ_ITAH(nn)                      \
            mtfv_i = mtfv[gs + (nn)];    \
            bsW(s, s_len_sel_selCtr[mtfv_i], s_code_sel_selCtr[mtfv_i]);

            BZ_ITAH(0);  BZ_ITAH(1);  BZ_ITAH(2);  BZ_ITAH(3);  BZ_ITAH(4);
            BZ_ITAH(5);  BZ_ITAH(6);  BZ_ITAH(7);  BZ_ITAH(8);  BZ_ITAH(9);
            BZ_ITAH(10); BZ_ITAH(11); BZ_ITAH(12); BZ_ITAH(13); BZ_ITAH(14);
            BZ_ITAH(15); BZ_ITAH(16); BZ_ITAH(17); BZ_ITAH(18); BZ_ITAH(19);
            BZ_ITAH(20); BZ_ITAH(21); BZ_ITAH(22); BZ_ITAH(23); BZ_ITAH(24);
            BZ_ITAH(25); BZ_ITAH(26); BZ_ITAH(27); BZ_ITAH(28); BZ_ITAH(29);
            BZ_ITAH(30); BZ_ITAH(31); BZ_ITAH(32); BZ_ITAH(33); BZ_ITAH(34);
            BZ_ITAH(35); BZ_ITAH(36); BZ_ITAH(37); BZ_ITAH(38); BZ_ITAH(39);
            BZ_ITAH(40); BZ_ITAH(41); BZ_ITAH(42); BZ_ITAH(43); BZ_ITAH(44);
            BZ_ITAH(45); BZ_ITAH(46); BZ_ITAH(47); BZ_ITAH(48); BZ_ITAH(49);
#undef BZ_ITAH
        } else {
            for (i = gs; i <= ge; i++) {
                bsW(s, s->len[s->selector[selCtr]][mtfv[i]],
                    s->code[s->selector[selCtr]][mtfv[i]]);
            }
        }

        gs = ge + 1;
        selCtr++;
    }
    AssertH(selCtr == nSelectors, 3007);

    if (s->verbosity >= 3)
        VPrintf1("codes %d\n", s->numZ - nBytes);
}
