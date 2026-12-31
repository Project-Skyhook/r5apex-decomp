#include "tier0/platform.h"
#include <intrin.h>
#include <limits.h>
#include <string.h>

extern "C" void* __cdecl sub_14037a640(size_t size, size_t* pActualSize);
extern "C" void __fastcall sub_14037bc50(void* p);

namespace
{
const u32 cMaxExpectedCodeSize = 16;
const u32 cMaxTableBits = 11;
const u32 cMinAllocAlignment = 16;

static FORCEINLINE u32 MinU32(u32 a, u32 b) { return (a < b) ? a : b; }
static FORCEINLINE u32 MaxU32(u32 a, u32 b) { return (a > b) ? a : b; }
static FORCEINLINE bool IsPowerOf2(u32 x) { return x && ((x & (x - 1u)) == 0u); }

static FORCEINLINE u32 NextPow2(u32 val)
{
    val--;
    val |= val >> 16;
    val |= val >> 8;
    val |= val >> 4;
    val |= val >> 2;
    val |= val >> 1;
    return val + 1;
}

template<typename T>
static FORCEINLINE T* LzhamNewArray(u32 num)
{
    if (!num)
        num = 1;

    u8* q = static_cast<u8*>(sub_14037a640(cMinAllocAlignment + sizeof(T) * num, nullptr));
    if (!q)
        return nullptr;

    T* p = reinterpret_cast<T*>(q + cMinAllocAlignment);
    reinterpret_cast<u32*>(p)[-1] = num;
    reinterpret_cast<u32*>(p)[-2] = ~num;
    return p;
}

struct DecoderTables
{
    u32  m_num_syms;
    u32  m_total_used_syms;
    u32  m_table_bits;
    u32  m_table_shift;
    u32  m_table_max_code;
    u32  m_decode_start_code_size;

    u8   m_min_code_size;
    u8   m_max_code_size;

    u32  m_max_codes[cMaxExpectedCodeSize + 1];
    s32  m_val_ptrs[cMaxExpectedCodeSize + 1];

    u32  m_cur_lookup_size;
    u32* m_lookup;

    u32  m_cur_sorted_symbol_order_size;
    u16* m_sorted_symbol_order;

    FORCEINLINE u32 get_unshifted_max_code(u32 len) const
    {
        u32 k = m_max_codes[len - 1];
        if (!k)
            return UINT_MAX;
        return (k - 1) >> (16 - len);
    }
};
static_assert(offsetof(DecoderTables, m_max_codes) == 0x1c, "m_max_codes");
static_assert(offsetof(DecoderTables, m_val_ptrs) == 0x60, "m_val_ptrs");
static_assert(offsetof(DecoderTables, m_cur_lookup_size) == 0xa4, "m_cur_lookup_size");
static_assert(offsetof(DecoderTables, m_lookup) == 0xa8, "m_lookup");
static_assert(offsetof(DecoderTables, m_cur_sorted_symbol_order_size) == 0xb0, "m_cur_sorted_symbol_order_size");
static_assert(offsetof(DecoderTables, m_sorted_symbol_order) == 0xb8, "m_sorted_symbol_order");
} // namespace

// @decomp va=0x14037b480 symbol=GenerateDecoderTables_14037B480 size=1990 status=cleaned name=prefix_coding::generate_decoder_tables subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool GenerateDecoderTables_14037B480(u32 num_syms, const u8* pCodesizes, DecoderTables* pTables, u32 table_bits)
{
    u32 min_codes[cMaxExpectedCodeSize];

    if ((!num_syms) || (table_bits > cMaxTableBits))
        return false;

    pTables->m_num_syms = num_syms;

    u32 num_codes[cMaxExpectedCodeSize + 1];
    memset(num_codes, 0, sizeof(num_codes));

    for (u32 i = 0; i < num_syms; i++)
    {
        u32 c = pCodesizes[i];
        num_codes[c]++;
    }

    u32 sorted_positions[cMaxExpectedCodeSize + 1];

    u32 next_code = 0;

    u32 total_used_syms = 0;
    u32 max_code_size = 0;
    u32 min_code_size = UINT_MAX;
    for (u32 i = 1; i <= cMaxExpectedCodeSize; i++)
    {
        const u32 n = num_codes[i];

        if (!n)
            pTables->m_max_codes[i - 1] = 0;
        else
        {
            min_code_size = MinU32(min_code_size, i);
            max_code_size = MaxU32(max_code_size, i);

            min_codes[i - 1] = next_code;

            pTables->m_max_codes[i - 1] = next_code + n - 1;
            pTables->m_max_codes[i - 1] = 1 + ((pTables->m_max_codes[i - 1] << (16 - i)) | ((1 << (16 - i)) - 1));

            pTables->m_val_ptrs[i - 1] = total_used_syms;

            sorted_positions[i] = total_used_syms;

            next_code += n;
            total_used_syms += n;
        }

        next_code <<= 1;
    }

    pTables->m_total_used_syms = total_used_syms;

    if (total_used_syms > pTables->m_cur_sorted_symbol_order_size)
    {
        pTables->m_cur_sorted_symbol_order_size = total_used_syms;

        if (!IsPowerOf2(total_used_syms))
            pTables->m_cur_sorted_symbol_order_size = MinU32(num_syms, NextPow2(total_used_syms));

        if (pTables->m_sorted_symbol_order)
        {
            sub_14037bc50(pTables->m_sorted_symbol_order);
            pTables->m_sorted_symbol_order = nullptr;
        }

        pTables->m_sorted_symbol_order = LzhamNewArray<u16>(pTables->m_cur_sorted_symbol_order_size);
        if (!pTables->m_sorted_symbol_order)
            return false;
    }

    pTables->m_min_code_size = static_cast<u8>(min_code_size);
    pTables->m_max_code_size = static_cast<u8>(max_code_size);

    for (u32 i = 0; i < num_syms; i++)
    {
        u32 c = pCodesizes[i];
        if (c)
        {
            u32 sorted_pos = sorted_positions[c]++;
            pTables->m_sorted_symbol_order[sorted_pos] = static_cast<u16>(i);
        }
    }

    if (table_bits <= pTables->m_min_code_size)
        table_bits = 0;
    pTables->m_table_bits = table_bits;

    if (table_bits)
    {
        u32 table_size = 1 << table_bits;
        if (table_size > pTables->m_cur_lookup_size)
        {
            pTables->m_cur_lookup_size = table_size;

            if (pTables->m_lookup)
            {
                sub_14037bc50(pTables->m_lookup);
                pTables->m_lookup = nullptr;
            }

            pTables->m_lookup = LzhamNewArray<u32>(table_size);
            if (!pTables->m_lookup)
                return false;
        }

        memset(pTables->m_lookup, 0xFF, static_cast<u32>(sizeof(pTables->m_lookup[0])) * (1UL << table_bits));

        for (u32 codesize = 1; codesize <= table_bits; codesize++)
        {
            if (!num_codes[codesize])
                continue;

            const u32 fillsize = table_bits - codesize;
            const u32 fillnum = 1 << fillsize;

            const u32 min_code = min_codes[codesize - 1];
            const u32 max_code = pTables->get_unshifted_max_code(codesize);
            const u32 val_ptr = pTables->m_val_ptrs[codesize - 1];

            for (u32 code = min_code; code <= max_code; code++)
            {
                const u32 sym_index = pTables->m_sorted_symbol_order[val_ptr + code - min_code];

                for (u32 j = 0; j < fillnum; j++)
                {
                    const u32 t = j + (code << fillsize);
                    pTables->m_lookup[t] = sym_index | (codesize << 16U);
                }
            }
        }
    }

    for (u32 i = 0; i < cMaxExpectedCodeSize; i++)
        pTables->m_val_ptrs[i] -= min_codes[i];

    pTables->m_table_max_code = 0;
    pTables->m_decode_start_code_size = pTables->m_min_code_size;

    if (table_bits)
    {
        u32 i;
        for (i = table_bits; i >= 1; i--)
        {
            if (num_codes[i])
            {
                pTables->m_table_max_code = pTables->m_max_codes[i - 1];
                break;
            }
        }
        if (i >= 1)
        {
            pTables->m_decode_start_code_size = table_bits + 1;
            for (i = table_bits + 1; i <= max_code_size; i++)
            {
                if (num_codes[i])
                {
                    pTables->m_decode_start_code_size = i;
                    break;
                }
            }
        }
    }

    // sentinels
    pTables->m_max_codes[cMaxExpectedCodeSize] = UINT_MAX;
    pTables->m_val_ptrs[cMaxExpectedCodeSize] = 0xFFFFF;

    pTables->m_table_shift = 32 - pTables->m_table_bits;

    return true;
}
