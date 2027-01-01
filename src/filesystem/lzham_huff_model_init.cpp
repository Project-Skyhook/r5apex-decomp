// Source Engine LZHAM decompression: quasi_adaptive_huffman_data_model::init.
#include "tier0/platform.h"

#include <new>

extern "C" {
struct IMemAllocObj
{
    void** vtbl;
};

extern IMemAllocObj* g_pMemAlloc_14D40B538;
IMemAllocObj* __cdecl CreateGlobalMemAlloc();                              // 0x140462930

void* __cdecl MemAlloc_AllocAlign4_ag(size_t size, size_t* pActualSize);   // 0x14037a640
void __fastcall ReleaseTable_14037BC50(void* pTable);                      // 0x14037bc50
bool __fastcall LzhamVec16_Resize(void* self, u32 newSize);                // 0x14037cb90
bool __fastcall LzhamVec8_Resize(void* self, u32 newSize);                 // 0x140368ae0
void __fastcall ResetStream_14037C2D0(void* self);                         // 0x14037c2d0
bool __fastcall InitializeFrequencyWeights_37C620(void* self);             // 0x14037c620
}

namespace lzham_init {

static FORCEINLINE void lzham_free_mem(void* p)
{
    if (p && (reinterpret_cast<uintptr_t>(p) & 0xf) == 0)
    {
        IMemAllocObj* a = g_pMemAlloc_14D40B538;
        if (!a)
        {
            a = CreateGlobalMemAlloc();
            g_pMemAlloc_14D40B538 = a;
        }
        typedef void (__fastcall *FreeFn)(IMemAllocObj*, void*);
        reinterpret_cast<FreeFn>(a->vtbl[5])(a, p);
    }
}

namespace math {

static inline u32 floor_log2i(u32 v)
{
    u32 l = 0;
    while (v > 1U)
    {
        v >>= 1;
        l++;
    }
    return l;
}

static inline u32 ceil_log2i(u32 v)
{
    u32 l = floor_log2i(v);
    if (l != 32 && v > (1U << l))
        l++;
    return l;
}

} // namespace math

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
    u32 m_max_codes[17];
    s32 m_val_ptrs[17];
    u32 m_cur_lookup_size;
    u32* m_lookup;
    u32 m_cur_sorted_symbol_order_size;
    u16* m_sorted_symbol_order;

    decoder_tables()
        : m_table_shift(0)
        , m_table_max_code(0)
        , m_decode_start_code_size(0)
        , m_cur_lookup_size(0)
        , m_lookup(nullptr)
        , m_cur_sorted_symbol_order_size(0)
        , m_sorted_symbol_order(nullptr)
    {
    }

    ~decoder_tables()
    {
        if (m_lookup)
            ReleaseTable_14037BC50(m_lookup);
        if (m_sorted_symbol_order)
            ReleaseTable_14037BC50(m_sorted_symbol_order);
    }
};

struct quasi_adaptive_huffman_data_model
{
    vec_u16         m_initial_sym_freq;
    vec_u16         m_sym_freq;
    vec_u16         m_codes;
    vec_u8          m_code_sizes;
    decoder_tables* m_pDecode_tables;
    u32             m_total_syms;
    u32             m_max_cycle;
    u32             m_update_cycle;
    u32             m_symbols_until_update;
    u32             m_total_count;
    u8              m_decoder_table_bits;
    bool            m_encoding;
    u8              m_fast_updating;
    u8              m_use_polar_codes;
};

} // namespace lzham_init

// @decomp va=0x14037c450 symbol=HuffModel_Init_14037C450 status=cleaned name=quasi_adaptive_huffman_data_model::init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool HuffModel_Init_14037C450(
    lzham_init::quasi_adaptive_huffman_data_model* self,
    bool encoding,
    u32 total_syms,
    u8 fast_updating,
    u8 use_polar_codes,
    const u16* /*initialFrequencies*/)
{
    self->m_encoding = encoding;
    self->m_use_polar_codes = use_polar_codes;
    self->m_symbols_until_update = 0;
    self->m_fast_updating = fast_updating;

    if (!LzhamVec16_Resize(&self->m_sym_freq, total_syms))
    {
        ResetStream_14037C2D0(self);
        return false;
    }

    if (!LzhamVec8_Resize(&self->m_code_sizes, total_syms))
    {
        ResetStream_14037C2D0(self);
        return false;
    }

    self->m_total_syms = total_syms;

    if (total_syms <= 16)
        self->m_decoder_table_bits = 0;
    else
    {
        u32 bits = 1 + lzham_init::math::ceil_log2i(total_syms);
        self->m_decoder_table_bits = static_cast<u8>((bits < 11) ? bits : 11);
    }

    if (self->m_encoding)
    {
        lzham_init::decoder_tables* p = self->m_pDecode_tables;
        if (p)
        {
            p->~decoder_tables();
            lzham_init::lzham_free_mem(p);
        }
        self->m_pDecode_tables = nullptr;

        if (!LzhamVec16_Resize(&self->m_codes, total_syms))
        {
            ResetStream_14037C2D0(self);
            return false;
        }
    }
    else if (!self->m_pDecode_tables)
    {
        lzham_init::decoder_tables* pNew = static_cast<lzham_init::decoder_tables*>(MemAlloc_AllocAlign4_ag(sizeof(lzham_init::decoder_tables), nullptr));
        if (!pNew)
            self->m_pDecode_tables = nullptr;
        else
            self->m_pDecode_tables = new (pNew) lzham_init::decoder_tables();
        if (!self->m_pDecode_tables)
        {
            ResetStream_14037C2D0(self);
            return false;
        }
    }

    u32 max_cycle;
    if (self->m_fast_updating)
        max_cycle = (((self->m_total_syms > 64) ? self->m_total_syms : 64) + 6) * 32;
    else
        max_cycle = (((self->m_total_syms > 24) ? self->m_total_syms : 24) + 6) * 12;

    self->m_max_cycle = (max_cycle < 32767) ? max_cycle : 32767;

    InitializeFrequencyWeights_37C620(self);
    return true;
}
