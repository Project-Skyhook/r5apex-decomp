#pragma once

#include <cstddef>
#include <cstdint>
#include <new>
#include "tier0/platform.h"

namespace lzham_decode
{
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef unsigned int uint;

template<typename T>
struct vector
{
    T* m_p;
    uint m_size;
    uint m_capacity;

    inline T& operator[](uint i) { return m_p[i]; }
    inline vector() : m_p(nullptr), m_size(0), m_capacity(0) {}
};

namespace prefix_coding
{
    struct decoder_tables;
}

class symbol_codec
{
public:
    uint8 m_pad0[0x48];
    vector<uint8> m_output_buf;
    vector<uint8> m_arith_output_buf;
    vector<uint8> m_output_syms;
    uint8 m_pad1[0x30];

    FORCEINLINE symbol_codec() { clear(); }
    void clear();
};

static_assert(offsetof(symbol_codec, m_output_buf) == 0x48, "m_output_buf");
static_assert(offsetof(symbol_codec, m_arith_output_buf) == 0x58, "m_arith_output_buf");
static_assert(offsetof(symbol_codec, m_output_syms) == 0x68, "m_output_syms");
static_assert(sizeof(symbol_codec) == 0xA8, "symbol_codec size");

extern "C" void SymbolCodec_Clear_14037C990(symbol_codec* self);

inline void symbol_codec::clear()
{
    SymbolCodec_Clear_14037C990(this);
}

class raw_quasi_adaptive_huffman_data_model
{
public:
    vector<uint16> m_initial_sym_freq;
    vector<uint16> m_sym_freq;
    vector<uint16> m_codes;
    vector<uint8> m_code_sizes;
    prefix_coding::decoder_tables* m_pDecode_tables;
    uint m_total_syms;
    uint m_max_cycle;
    uint m_update_cycle;
    uint m_symbols_until_update;
    uint m_total_count;
    uint8 m_decoder_table_bits;
    bool m_encoding;
    bool m_use_slow_update;
    bool m_adapt_fast;

    FORCEINLINE raw_quasi_adaptive_huffman_data_model(bool encoding = true) :
        m_pDecode_tables(nullptr),
        m_total_syms(0),
        m_max_cycle(0),
        m_update_cycle(0),
        m_symbols_until_update(0),
        m_total_count(0),
        m_decoder_table_bits(0),
        m_encoding(encoding),
        m_use_slow_update(false),
        m_adapt_fast(false)
    {
    }

    bool reset();
    raw_quasi_adaptive_huffman_data_model& operator=(const raw_quasi_adaptive_huffman_data_model& rhs);

    inline void rescale()
    {
        uint total_freq = 0;

        for (uint i = 0; i < m_total_syms; i++)
        {
            uint freq = (m_sym_freq[i] + 1) >> 1;
            total_freq += freq;
            m_sym_freq[i] = static_cast<uint16>(freq);
        }

        m_total_count = total_freq;
    }

    FORCEINLINE void reset_update_rate()
    {
        m_total_count += (m_update_cycle - m_symbols_until_update);

        if (m_total_count > m_total_syms)
            rescale();

        m_symbols_until_update = m_update_cycle = (8U < m_update_cycle) ? 8U : m_update_cycle;
    }
};

static_assert(sizeof(raw_quasi_adaptive_huffman_data_model) == 0x60, "raw model size");

struct quasi_adaptive_huffman_data_model : public raw_quasi_adaptive_huffman_data_model
{
    char m_unused_alignment[128 - sizeof(raw_quasi_adaptive_huffman_data_model)];
};

static_assert(sizeof(quasi_adaptive_huffman_data_model) == 0x80, "aligned model size");

class adaptive_bit_model
{
public:
    inline adaptive_bit_model() { clear(); }
    inline void clear() { m_bit_0_prob = 1U << (11 - 1); }
    uint16 m_bit_0_prob;
};

struct lzham_decompressor
{
    static const uint cNumStates = 12;

    uint8 m_pad0[0x490];
    symbol_codec m_codec;
    uint8 m_pad1[0x78];

    quasi_adaptive_huffman_data_model m_lit_table[64];
    quasi_adaptive_huffman_data_model m_delta_lit_table[64];
    quasi_adaptive_huffman_data_model m_main_table;
    quasi_adaptive_huffman_data_model m_rep_len_table[2];
    quasi_adaptive_huffman_data_model m_large_len_table[2];
    quasi_adaptive_huffman_data_model m_dist_lsb_table;

    adaptive_bit_model m_is_match_model[cNumStates * 64];
    adaptive_bit_model m_is_rep_model[cNumStates];
    adaptive_bit_model m_is_rep0_model[cNumStates];
    adaptive_bit_model m_is_rep0_single_byte_model[cNumStates];
    adaptive_bit_model m_is_rep1_model[cNumStates];
    adaptive_bit_model m_is_rep2_model[cNumStates];

    FORCEINLINE lzham_decompressor() {}
    FORCEINLINE void reset_huff_tables();
    FORCEINLINE void reset_arith_tables();
    FORCEINLINE void reset_huffman_table_update_rates();
    void reset_all_tables();
};

static_assert(offsetof(lzham_decompressor, m_codec) == 0x490, "m_codec");
static_assert(offsetof(lzham_decompressor, m_lit_table) == 0x5B0, "lit_table");
static_assert(offsetof(lzham_decompressor, m_delta_lit_table) == 0x25B0, "delta_lit_table");
static_assert(offsetof(lzham_decompressor, m_main_table) == 0x45B0, "main_table");
static_assert(offsetof(lzham_decompressor, m_rep_len_table) == 0x4630, "rep_len_table");
static_assert(offsetof(lzham_decompressor, m_large_len_table) == 0x4730, "large_len_table");
static_assert(offsetof(lzham_decompressor, m_dist_lsb_table) == 0x4830, "dist_lsb_table");
static_assert(offsetof(lzham_decompressor, m_is_match_model) == 0x48B0, "is_match_model");
static_assert(offsetof(lzham_decompressor, m_is_rep_model) == 0x4EB0, "is_rep_model");
static_assert(offsetof(lzham_decompressor, m_is_rep2_model) == 0x4F10, "is_rep2_model");
} // namespace lzham_decode
