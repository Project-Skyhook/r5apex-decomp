// Source Engine LZHAM decompression: quasi_adaptive_huffman_data_model::update_tables.
#include "tier0/platform.h"

#include <malloc.h>

extern "C" {
bool __fastcall lzham_generate_huffman_codes(
    void* pTables, u32 numSyms, const u16* pSymFreq, u8* pCodeSizes,
    u32* pMaxCodeSize, u32* pTotalFreq);                                   // 0x140369420
void* __fastcall SortPairs_14037A750(u32 numSyms, void* pPairs0, void* pPairs1); // 0x14037a750
void __fastcall sub_14037aca0(
    u32 totalSyms, void* pSortedPairs, u8* pCodeSizes, u32* pMaxCodeSize); // 0x14037aca0
bool __fastcall LimitCodeLengths_14037AE10(u32 numSyms, u8* pCodeSizes); // 0x14037ae10
bool __fastcall BuildCanonicalCodes_14037B300(u32 numSyms, const u8* pCodeSizes, u16* pCodes); // 0x14037b300
bool __fastcall sub_14037b480(
    u32 numSyms, const u8* pCodeSizes, void* pTables, u32 tableBits);      // 0x14037b480
}

namespace lzham_update {

struct vec_u16
{
    u16* m_p;
    u32  m_size;
    u32  m_capacity;
};

struct vec_u8
{
    u8* m_p;
    u32 m_size;
    u32 m_capacity;
};

struct sym_freq
{
    u16 m_freq;
    u16 m_sym_index;
};

struct quasi_adaptive_huffman_data_model
{
    vec_u16 m_initial_sym_freq;
    vec_u16 m_sym_freq;
    vec_u16 m_codes;
    vec_u8  m_code_sizes;
    void*   m_pDecode_tables;
    u32     m_total_syms;
    u32     m_max_cycle;
    u32     m_update_cycle;
    u32     m_symbols_until_update;
    u32     m_total_count;
    u8      m_decoder_table_bits;
    bool    m_encoding;
    bool    m_fast_updating;
    bool    m_use_polar_codes;
};

} // namespace lzham_update

// @decomp va=0x14037c6e0 symbol=HuffModel_UpdateTables_14037C6E0 status=cleaned name=quasi_adaptive_huffman_data_model::update_tables subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool HuffModel_UpdateTables_14037C6E0(
    lzham_update::quasi_adaptive_huffman_data_model* self)
{
    self->m_total_count += self->m_update_cycle;

    while (self->m_total_count >= 32768)
    {
        u32 total_freq = 0;
        for (u32 i = 0; i < self->m_total_syms; i++)
        {
            u32 freq = (self->m_sym_freq.m_p[i] + 1) >> 1;
            total_freq += freq;
            self->m_sym_freq.m_p[i] = static_cast<u16>(freq);
        }
        self->m_total_count = total_freq;
    }

    u32 table_size = !self->m_use_polar_codes ? 0x8810 : 0x2000;
    void* pTables = _alloca(table_size);

    u8* pCode_sizes = self->m_code_sizes.m_p;
    u16* pSym_freq = self->m_sym_freq.m_p;
    u32 total_syms = self->m_total_syms;

    u32 max_code_size;
    u32 total_freq;
    bool status;

    if (self->m_use_polar_codes)
    {
        if (!total_syms || total_syms > 1024)
            goto fail;

        lzham_update::sym_freq* pSyms0 = static_cast<lzham_update::sym_freq*>(pTables);

        u32 polar_total_freq = 0;
        u32 num_used_syms = 0;
        for (u32 i = 0; i < total_syms; i++)
        {
            u32 freq = pSym_freq[i];
            if (!freq)
            {
                pCode_sizes[i] = 0;
            }
            else
            {
                polar_total_freq += freq;
                lzham_update::sym_freq* p = &pSyms0[num_used_syms++];
                p->m_sym_index = static_cast<u16>(i);
                p->m_freq = static_cast<u16>(freq);
            }
        }
        total_freq = polar_total_freq;

        if (num_used_syms == 1)
        {
            pCode_sizes[pSyms0[0].m_sym_index] = 1;
        }
        else
        {
            void* pSorted = SortPairs_14037A750(num_used_syms, pSyms0, pSyms0 + 1024);
            sub_14037aca0(total_syms, pSorted, pCode_sizes, &max_code_size);
        }
    }
    else
    {
        if (!total_syms)
            goto fail;

        u32 huff_total_freq;
        status = lzham_generate_huffman_codes(
            pTables,
            total_syms,
            pSym_freq,
            pCode_sizes,
            &max_code_size,
            &huff_total_freq);
        if (!status)
            goto fail;
        total_freq = huff_total_freq;
    }

    if (total_freq != self->m_total_count)
        goto fail;

    if (max_code_size > 16)
    {
        status = LimitCodeLengths_14037AE10(self->m_total_syms, self->m_code_sizes.m_p);
        if (!status)
            goto fail;
    }

    if (self->m_encoding)
        status = BuildCanonicalCodes_14037B300(self->m_total_syms, self->m_code_sizes.m_p, self->m_codes.m_p);
    else
        status = sub_14037b480(self->m_total_syms, self->m_code_sizes.m_p, self->m_pDecode_tables, self->m_decoder_table_bits);

    if (!status)
    {
    fail:
        return false;
    }

    if (self->m_fast_updating)
        self->m_update_cycle = self->m_update_cycle * 2;
    else
        self->m_update_cycle = (self->m_update_cycle * 5) >> 2;

    u32 max_cycle = self->m_max_cycle;
    if (self->m_update_cycle > max_cycle)
        self->m_update_cycle = max_cycle;
    else
        max_cycle = self->m_update_cycle;

    self->m_symbols_until_update = max_cycle;
    return true;
}
