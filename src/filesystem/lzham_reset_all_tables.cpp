#include "filesystem/lzham_decompressor.h"

namespace lzham_decode
{
extern "C" bool HuffmanModel_Reset_14037C620(raw_quasi_adaptive_huffman_data_model* self);
extern "C" bool HuffModel_Assign_14037C060(raw_quasi_adaptive_huffman_data_model* self, const raw_quasi_adaptive_huffman_data_model* rhs);

bool raw_quasi_adaptive_huffman_data_model::reset()
{
    return HuffmanModel_Reset_14037C620(this);
}

raw_quasi_adaptive_huffman_data_model& raw_quasi_adaptive_huffman_data_model::operator=(const raw_quasi_adaptive_huffman_data_model& rhs)
{
    if (this != &rhs)
        HuffModel_Assign_14037C060(this, &rhs);
    return *this;
}

FORCEINLINE void lzham_decompressor::reset_huff_tables()
{
    m_lit_table[0].reset();
    for (uint i = 1; i < 64; i++)
        m_lit_table[i] = m_lit_table[0];

    m_delta_lit_table[0].reset();
    for (uint i = 1; i < 64; i++)
        m_delta_lit_table[i] = m_delta_lit_table[0];

    m_main_table.reset();

    for (uint i = 0; i < 2; i++)
        m_rep_len_table[i].reset();

    for (uint i = 0; i < 2; i++)
        m_large_len_table[i].reset();

    m_dist_lsb_table.reset();
}

FORCEINLINE void lzham_decompressor::reset_arith_tables()
{
    for (uint i = 0; i < cNumStates * 64; i++)
        m_is_match_model[i].clear();

    for (uint i = 0; i < cNumStates; i++)
    {
        m_is_rep_model[i].clear();
        m_is_rep0_model[i].clear();
        m_is_rep0_single_byte_model[i].clear();
        m_is_rep1_model[i].clear();
        m_is_rep2_model[i].clear();
    }
}

void lzham_decompressor::reset_all_tables()
{
    reset_huff_tables();
    reset_arith_tables();
}
} // namespace lzham_decode

// @decomp va=0x140369660 symbol=lzham_reset_all_tables_140369660 status=cleaned name=lzham_decompressor_reset_all_tables subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void lzham_reset_all_tables_140369660(lzham_decode::lzham_decompressor* self)
{
    self->reset_all_tables();
}
