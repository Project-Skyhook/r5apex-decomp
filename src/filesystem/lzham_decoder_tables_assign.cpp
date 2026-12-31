// Source Engine LZHAM decompression: prefix_coding::decoder_tables::assign.
#include "tier0/platform.h"

#include <string.h>

extern "C" {
void* __cdecl MemAlloc_AllocAlign4_ag(size_t size, size_t* pActualSize);   // 0x14037a640
void __fastcall ReleaseTable_14037BC50(void* pTable);                      // 0x14037bc50
u16* __fastcall FS_AllocWideBufWithHeader(u32 count);                      // 0x14037bcb0
}

namespace lzham {
namespace prefix_coding {

static const u32 cMaxExpectedCodeSize = 16;

struct decoder_tables
{
    u32 m_num_syms;
    u32 m_total_used_syms;
    u32 m_table_bits;
    u32 m_table_shift;
    u32 m_table_max_code;
    u32 m_decode_start_code_size;

    u8  m_min_code_size;
    u8  m_max_code_size;

    u32 m_max_codes[cMaxExpectedCodeSize + 1];
    s32 m_val_ptrs[cMaxExpectedCodeSize + 1];

    u32  m_cur_lookup_size;
    u32* m_lookup;

    u32  m_cur_sorted_symbol_order_size;
    u16* m_sorted_symbol_order;
};

static inline u32* lzham_new_uint32_array(u32 num)
{
    if (!num)
        num = 1;

    u8* q = static_cast<u8*>(MemAlloc_AllocAlign4_ag(16 + sizeof(u32) * static_cast<size_t>(num), nullptr));
    if (!q)
        return nullptr;

    u32* p = reinterpret_cast<u32*>(q + 16);
    p[-1] = num;
    p[-2] = ~num;
    return p;
}

} // namespace prefix_coding
} // namespace lzham

// @decomp va=0x14037bd30 symbol=DecoderTables_Assign_14037BD30 status=cleaned name=prefix_coding::decoder_tables::assign subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool DecoderTables_Assign_14037BD30(
    lzham::prefix_coding::decoder_tables* self,
    const lzham::prefix_coding::decoder_tables* rhs)
{
    if (self == rhs)
        return true;

    u32* pCur_lookup = self->m_lookup;
    u16* pCur_sorted_symbol_order = self->m_sorted_symbol_order;

    memcpy(self, rhs, sizeof(*self));

    if (pCur_lookup && pCur_sorted_symbol_order &&
        rhs->m_cur_lookup_size == self->m_cur_lookup_size &&
        rhs->m_cur_sorted_symbol_order_size == self->m_cur_sorted_symbol_order_size)
    {
        self->m_lookup = pCur_lookup;
        self->m_sorted_symbol_order = pCur_sorted_symbol_order;

        memcpy(self->m_lookup, rhs->m_lookup, sizeof(self->m_lookup[0]) * static_cast<size_t>(self->m_cur_lookup_size));
        memcpy(self->m_sorted_symbol_order, rhs->m_sorted_symbol_order, sizeof(self->m_sorted_symbol_order[0]) * static_cast<size_t>(self->m_cur_sorted_symbol_order_size));
    }
    else
    {
        ReleaseTable_14037BC50(pCur_lookup);
        self->m_lookup = nullptr;

        if (rhs->m_lookup)
        {
            self->m_lookup = lzham::prefix_coding::lzham_new_uint32_array(self->m_cur_lookup_size);
            if (!self->m_lookup)
                return false;
            memcpy(self->m_lookup, rhs->m_lookup, sizeof(self->m_lookup[0]) * static_cast<size_t>(self->m_cur_lookup_size));
        }

        ReleaseTable_14037BC50(pCur_sorted_symbol_order);
        self->m_sorted_symbol_order = nullptr;

        if (rhs->m_sorted_symbol_order)
        {
            self->m_sorted_symbol_order = FS_AllocWideBufWithHeader(self->m_cur_sorted_symbol_order_size);
            if (!self->m_sorted_symbol_order)
                return false;
            memcpy(self->m_sorted_symbol_order, rhs->m_sorted_symbol_order, sizeof(self->m_sorted_symbol_order[0]) * static_cast<size_t>(self->m_cur_sorted_symbol_order_size));
        }
    }

    return true;
}
