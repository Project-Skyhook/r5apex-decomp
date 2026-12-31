#include "filesystem/lzham_decompressor.h"

namespace lzham_decode
{
FORCEINLINE void lzham_decompressor::reset_huffman_table_update_rates()
{
    for (uint i = 0; i < 64; i++)
        m_lit_table[i].reset_update_rate();

    for (uint i = 0; i < 64; i++)
        m_delta_lit_table[i].reset_update_rate();

    m_main_table.reset_update_rate();

    for (uint i = 0; i < 2; i++)
        m_rep_len_table[i].reset_update_rate();

    for (uint i = 0; i < 2; i++)
        m_large_len_table[i].reset_update_rate();

    m_dist_lsb_table.reset_update_rate();
}
} // namespace lzham_decode

// @decomp va=0x140369a70 symbol=lzham_reset_update_rate_140369A70 status=cleaned name=lzham_decompressor_reset_huffman_table_update_rates subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void lzham_reset_update_rate_140369A70(lzham_decode::lzham_decompressor* self)
{
    self->reset_huffman_table_update_rates();
}
